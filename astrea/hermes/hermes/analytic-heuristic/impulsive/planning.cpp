/*
 * The GNU Lesser General Public License (LGPL)
 *
 * Copyright (c) 2026 Jay Iuliano
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 */

#include <hermes/analytic-heuristic/impulsive/planning.hpp>

#include <algorithm>
#include <cmath>
#include <format>
#include <functional>
#include <limits>
#include <numbers>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include <mp-units/math.h>

namespace astrea {
namespace hermes {
namespace impulsive {

using mp_units::one;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;

namespace {

const Angle PLANE_TOLERANCE     = 1.0e-9 * rad;    //!< Planes closer than this are treated as coplanar
const Velocity NEGLIGIBLE_BURN  = 1.0e-9 * km / s; //!< Burns smaller than this are dropped
const Velocity SAME_SPEED       = 1.0e-9 * km / s; //!< Speeds closer than this are considered unchanged
const Distance RADIUS_TOLERANCE = 1.0e-6 * km;     //!< Allowed mismatch of the two orbits' radii at a burn point
const Time PHASE_TOLERANCE      = 1.0e-3 * s;      //!< Arrival timing errors below this need no phasing

/**
 * @brief A candidate burn sequence: coast on orbits[0], burn at burnPoints[0] onto orbits[1], ..., coast on orbits[n]
 *
 * A plan is purely geometric: it says where each burn happens, not when. Timing is resolved by walking the plan forward
 * from an initial state (see build_transfer_from_plan).
 */
struct Plan {
    std::string name;                                                 //!< A description of the transfer strategy
    std::vector<Conic> orbits;                                        //!< One more than burn points
    std::vector<astro::Direction<astro::frames::primary>> burnPoints; //!< The in-plane directions of the burns
    std::vector<std::size_t> extraRevolutions;        //!< Extra whole revolutions to coast on each orbit
    std::vector<std::optional<BurnPurpose>> purposes; //!< Burn purposes that are not inferred from the geometry
    std::vector<bool> limitedBurns;                   //!< Whether each burn was clipped to the per-burn delta-v limit

    /**
     * @brief Construct a plan with no extra revolutions, inferred burn purposes and no limited burns
     *
     * @param planName A description of the transfer strategy
     * @param planOrbits The orbits, in order (one more than points)
     * @param points The in-plane directions of the burns between consecutive orbits
     */
    Plan(std::string planName, std::vector<Conic> planOrbits, std::vector<astro::Direction<astro::frames::primary>> points) :
        name(std::move(planName)),
        orbits(std::move(planOrbits)),
        burnPoints(std::move(points)),
        extraRevolutions(orbits.size(), 0),
        purposes(burnPoints.size()),
        limitedBurns(burnPoints.size(), false)
    {
    }

    /**
     * @brief Compute the sum of the burn magnitudes
     *
     * @return Velocity The total delta-v of the plan
     */
    Velocity compute_total_delta_v() const
    {
        Velocity total = 0.0 * km / s;
        for (std::size_t ii = 0; ii < burnPoints.size(); ++ii) {
            total += (orbits[ii + 1].compute_velocity_along_direction(burnPoints[ii]) -
                      orbits[ii].compute_velocity_along_direction(burnPoints[ii]))
                         .norm();
        }
        return total;
    }

    /**
     * @brief Append another plan that starts on this plan's last orbit
     *
     * Only the orbits and burn points are combined; extra revolutions, burn purposes and limited-burn flags are reset
     * to their defaults.
     *
     * @param next The plan to follow this one (its first orbit must be this plan's last orbit)
     * @param combinedName A description of the combined strategy
     * @return Plan The combined plan
     */
    Plan append_plan(const Plan& next, const std::string& combinedName) const
    {
        // The first orbit of next duplicates this plan's last orbit, so it is skipped
        std::vector<Conic> combinedOrbits(orbits);
        combinedOrbits.insert(combinedOrbits.end(), next.orbits.begin() + 1, next.orbits.end());
        std::vector<astro::Direction<astro::frames::primary>> combinedPoints(burnPoints);
        combinedPoints.insert(combinedPoints.end(), next.burnPoints.begin(), next.burnPoints.end());
        return Plan(combinedName, std::move(combinedOrbits), std::move(combinedPoints));
    }
};

/**
 * @brief Format an angle in degrees with two decimals, for plan names
 *
 * @param angle The angle to format
 * @return std::string The formatted angle, e.g. "28.50 deg"
 */
std::string format_angle_in_degrees(const Angle& angle)
{
    return std::format("{:.2f} deg", angle.numerical_value_in(deg));
}

/**
 * @brief Select the plan with the lowest total delta-v
 *
 * @param plans The candidate plans
 * @return const Plan& The cheapest plan (the first one on ties)
 * @throws std::invalid_argument If there are no plans
 */
const Plan& select_cheapest_plan(const std::vector<Plan>& plans)
{
    if (plans.empty()) {
        throw std::invalid_argument("No feasible impulsive transfer was found for the given options.");
    }
    return *std::min_element(plans.begin(), plans.end(), [](const Plan& lhs, const Plan& rhs) {
        return lhs.compute_total_delta_v() < rhs.compute_total_delta_v();
    });
}

/**
 * @brief Minimize a cost over a fraction in [0, 1]
 *
 * A coarse grid finds the best cell, then golden-section search refines within the cells either side of it. The cost
 * is assumed to be unimodal within that bracket.
 *
 * @param cost The cost to minimize, as a function of the fraction
 * @return double The minimizing fraction, in [0, 1]
 */
double find_minimizing_fraction(const std::function<Velocity(double)>& cost)
{
    // Coarse grid
    constexpr std::size_t nGrid = 40;
    std::size_t best            = 0;
    Velocity bestCost           = cost(0.0);
    for (std::size_t ii = 1; ii <= nGrid; ++ii) {
        const Velocity c = cost(static_cast<double>(ii) / nGrid);
        if (c < bestCost) {
            bestCost = c;
            best     = ii;
        }
    }

    // Golden-section refinement over the grid cells either side of the best grid point
    const double ratio = (std::sqrt(5.0) - 1.0) / 2.0;
    double lo          = std::max(0.0, (static_cast<double>(best) - 1.0) / nGrid);
    double hi          = std::min(1.0, (static_cast<double>(best) + 1.0) / nGrid);
    for (std::size_t iter = 0; iter < 60; ++iter) {
        const double left  = hi - ratio * (hi - lo);
        const double right = lo + ratio * (hi - lo);
        if (cost(left) < cost(right)) { hi = right; }
        else {
            lo = left;
        }
    }
    return 0.5 * (lo + hi);
}

/**
 * @brief Minimize a cost over a split (f1, f2) with f1, f2 >= 0 and f1 + f2 <= 1
 *
 * A coarse grid over the triangle is followed by successively smaller grids centred on the best point so far. Grid
 * points outside the triangle are skipped.
 *
 * @param cost The cost to minimize, as a function of (f1, f2)
 * @return std::pair<double, double> The minimizing (f1, f2)
 */
std::pair<double, double> find_minimizing_split(const std::function<Velocity(double, double)>& cost)
{
    double bestF1     = 0.0;
    double bestF2     = 0.0;
    Velocity bestCost = cost(0.0, 0.0);
    double centreF1   = 0.5;
    double centreF2   = 0.5;
    double halfWidth  = 0.5;
    for (std::size_t round = 0; round < 6; ++round) {
        constexpr int nGrid = 10;
        for (int ii = -nGrid; ii <= nGrid; ++ii) {
            for (int jj = -nGrid; jj <= nGrid; ++jj) {
                const double f1 = centreF1 + halfWidth * ii / nGrid;
                const double f2 = centreF2 + halfWidth * jj / nGrid;
                if (f1 < 0.0 || f2 < 0.0 || f1 + f2 > 1.0) { continue; }
                const Velocity c = cost(f1, f2);
                if (c < bestCost) {
                    bestCost = c;
                    bestF1   = f1;
                    bestF2   = f2;
                }
            }
        }

        // Zoom in on the best point found so far
        centreF1 = bestF1;
        centreF2 = bestF2;
        halfWidth /= 4.0;
    }
    return { bestF1, bestF2 };
}

/**
 * @brief Build a Hohmann-type plan: half a transfer orbit from the departure point to the point opposite it
 *
 * The transfer orbit's apsides are at the departure point (at the initial orbit's radius there) and at the arrival
 * point opposite it (at the target orbit's radius there).
 *
 * @param from The initial orbit
 * @param to The target orbit
 * @param departure The in-plane direction of the departure burn
 * @param transferNormal The orbit normal of the transfer orbit
 * @param name A description of the plan
 * @return Plan The two-burn plan [from, transfer, to]
 */
Plan build_hohmann_plan(
    const Conic& from,
    const Conic& to,
    const astro::Direction<astro::frames::primary>& departure,
    const astro::Direction<astro::frames::primary>& transferNormal,
    const std::string& name
)
{
    const astro::Direction<astro::frames::primary> arrival(-departure);
    const Conic transfer = Conic::build_from_apsides(
        from.compute_radius_along_direction(departure), departure, to.compute_radius_along_direction(arrival), transferNormal, from.mu
    );
    return Plan(name, { from, transfer, to }, { departure, arrival });
}

/**
 * @brief Build a bielliptic plan: out to the intermediate apoapsis opposite the departure point, then back to it
 *
 * The first transfer orbit runs from the departure point (at the initial orbit's radius there) to the intermediate
 * apoapsis opposite it; the second runs back from there to the departure direction, arriving at the target orbit's
 * radius in that direction.
 *
 * @param from The initial orbit
 * @param to The target orbit
 * @param departure The in-plane direction of the departure (and arrival) burn
 * @param intermediateRadius The apoapsis radius shared by the two transfer orbits
 * @param firstNormal The orbit normal of the first transfer orbit
 * @param secondNormal The orbit normal of the second transfer orbit
 * @param name A description of the plan
 * @return std::optional<Plan> The three-burn plan [from, first, second, to], or std::nullopt if intermediateRadius is
 * below the departure or arrival radius
 */
std::optional<Plan> build_bielliptic_plan(
    const Conic& from,
    const Conic& to,
    const astro::Direction<astro::frames::primary>& departure,
    const Distance& intermediateRadius,
    const astro::Direction<astro::frames::primary>& firstNormal,
    const astro::Direction<astro::frames::primary>& secondNormal,
    const std::string& name
)
{
    const astro::Direction<astro::frames::primary> opposite(-departure);
    const Distance rDeparture = from.compute_radius_along_direction(departure);
    const Distance rArrival   = to.compute_radius_along_direction(departure);
    if (intermediateRadius < std::max(rDeparture, rArrival)) { return std::nullopt; }

    const Conic first  = Conic::build_from_apsides(rDeparture, departure, intermediateRadius, firstNormal, from.mu);
    const Conic second = Conic::build_from_apsides(intermediateRadius, opposite, rArrival, secondNormal, from.mu);
    return Plan(name, { from, first, second, to }, { departure, opposite, departure });
}

/**
 * @brief Build every in-plane candidate transfer between two coplanar orbits allowed by the options
 *
 * Each candidate departs from an apsis of the initial orbit or from the point opposite an apsis of the target orbit,
 * so that a Hohmann arrival is at a target apsis.
 *
 * @param from The initial orbit
 * @param to The target orbit (in the same plane as from)
 * @param options The planning options (transfer type and bielliptic radius are used)
 * @return std::vector<Plan> The candidate plans, unsorted (empty if no candidate is feasible)
 */
std::vector<Plan> build_coplanar_plans(const Conic& from, const Conic& to, const TransferOptions& options)
{
    const std::vector<astro::Direction<astro::frames::primary>> departures = { from.pHat, -from.pHat, to.pHat, -to.pHat };

    std::vector<Plan> plans;
    for (const auto& departure : departures) {
        if (options.type != TransferType::BIELLIPTIC) {
            plans.push_back(build_hohmann_plan(from, to, departure, from.wHat, "Hohmann"));
        }
        if (options.type != TransferType::HOHMANN && options.biellipticRadius) {
            auto plan = build_bielliptic_plan(from, to, departure, *options.biellipticRadius, from.wHat, from.wHat, "Bielliptic");
            if (plan) { plans.push_back(std::move(*plan)); }
        }
    }
    return plans;
}

/**
 * @brief Build a pure plane-change burn from one orbit onto the same orbit rotated about the node line
 *
 * @param from The orbit before the plane change
 * @param nodeLine The unit direction of the line of nodes (the rotation axis)
 * @param angle The plane-change angle (right-handed about nodeLine)
 * @return Plan The one-burn plan at whichever node is cheaper (+nodeLine on ties)
 */
Plan build_plane_change_plan(const Conic& from, const astro::Direction<astro::frames::primary>& nodeLine, const Angle& angle)
{
    const Conic rotated = from.build_rotated_about_axis(nodeLine, angle);
    Plan ascending("Plane change", { from, rotated }, { nodeLine });
    Plan descending("Plane change", { from, rotated }, { -nodeLine });
    return ascending.compute_total_delta_v() <= descending.compute_total_delta_v() ? ascending : descending;
}

/**
 * @brief Build transfers that fold the plane change into the transfer burns, placed on the nodes
 *
 * The plane change is split between the transfer burns. Each transfer orbit's normal is the initial normal rotated
 * about the node line by a fraction of the plane angle, and the split is optimized for the lowest total delta-v.
 *
 * @param from The initial orbit
 * @param to The target orbit
 * @param nodeLine The unit direction of the line of nodes; rotating from's normal about it by planeAngle gives to's
 * @param planeAngle The angle between the two orbit planes
 * @param options The planning options (transfer type and bielliptic radius are used)
 * @return std::vector<Plan> The candidate plans, departing from either node, unsorted
 */
std::vector<Plan> build_combined_plane_change_plans(
    const Conic& from,
    const Conic& to,
    const astro::Direction<astro::frames::primary>& nodeLine,
    const Angle& planeAngle,
    const TransferOptions& options
)
{
    std::vector<Plan> plans;
    for (const auto& departure : { nodeLine, -nodeLine }) {
        // The normal after rotating the initial plane by the given fraction of the full plane change
        const auto compute_transfer_normal = [&](double fraction) {
            return rotate_about_axis(from.wHat, nodeLine, planeAngle * fraction);
        };

        if (options.type != TransferType::BIELLIPTIC) {
            const auto cost = [&](double f) {
                return build_hohmann_plan(from, to, departure, compute_transfer_normal(f), "").compute_total_delta_v();
            };
            const double f   = find_minimizing_fraction(cost);
            const auto split = std::format(
                " ({} at departure, {} at arrival)",
                format_angle_in_degrees(planeAngle * f),
                format_angle_in_degrees(planeAngle * (1.0 - f))
            );
            plans.push_back(build_hohmann_plan(from, to, departure, compute_transfer_normal(f), "Hohmann with combined plane change" + split));
        }
        if (options.type != TransferType::HOHMANN && options.biellipticRadius) {
            // f1 of the plane change at departure, f2 at the intermediate apoapsis and the rest at arrival
            const auto build_bielliptic_plan_for_split = [&](double f1, double f2, const std::string& name) {
                return build_bielliptic_plan(
                    from, to, departure, *options.biellipticRadius, compute_transfer_normal(f1), compute_transfer_normal(f1 + f2), name
                );
            };

            // Feasibility depends only on the radii, not the split, so one check covers every split
            if (!build_bielliptic_plan_for_split(0.0, 0.0, "")) { continue; }
            const auto cost = [&](double f1, double f2) {
                return build_bielliptic_plan_for_split(f1, f2, "")->compute_total_delta_v();
            };
            const auto [f1, f2] = find_minimizing_split(cost);
            const auto split    = std::format(
                " ({} at departure, {} at the intermediate apoapsis, {} at arrival)",
                format_angle_in_degrees(planeAngle * f1),
                format_angle_in_degrees(planeAngle * f2),
                format_angle_in_degrees(planeAngle * (1.0 - f1 - f2))
            );
            plans.push_back(*build_bielliptic_plan_for_split(f1, f2, "Bielliptic with combined plane change" + split));
        }
    }
    return plans;
}

/**
 * @brief Build every candidate transfer allowed by the options
 *
 * Coplanar orbits get in-plane transfers only. Otherwise the plane change is done on the initial orbit, on the target
 * orbit and/or combined with the transfer burns, as allowed by TransferOptions::planeChange.
 *
 * @param from The initial orbit
 * @param to The target orbit
 * @param options The planning options
 * @return std::vector<Plan> The candidate plans, cheapest first (may be empty for coplanar orbits)
 * @throws std::invalid_argument If the planes differ by 180 degrees, or a separate plane change is requested and no
 * in-plane transfer is feasible
 */
std::vector<Plan> build_candidate_plans(const Conic& from, const Conic& to, const TransferOptions& options)
{
    const auto sort_by_delta_v = [](std::vector<Plan> plans) {
        std::stable_sort(plans.begin(), plans.end(), [](const Plan& lhs, const Plan& rhs) {
            return lhs.compute_total_delta_v() < rhs.compute_total_delta_v();
        });
        return plans;
    };

    const Angle planeAngle = from.wHat.offset_angle(to.wHat);
    if (planeAngle < PLANE_TOLERANCE) { return sort_by_delta_v(build_coplanar_plans(from, to, options)); }
    if (std::numbers::pi * rad - planeAngle < PLANE_TOLERANCE) {
        throw std::invalid_argument("Reversing the direction of motion (a 180 degree plane change) is not supported.");
    }

    // Rotating the initial normal about this line by +planeAngle gives the target normal
    const auto nodeLine = from.wHat.cross(to.wHat).direction();
    const auto strategy = options.planeChange;

    std::vector<Plan> plans;
    if (strategy == PlaneChangeStrategy::AUTO || strategy == PlaneChangeStrategy::AT_INITIAL_ORBIT) {
        const Plan planeChange = build_plane_change_plan(from, nodeLine, planeAngle);
        const Plan transfer    = select_cheapest_plan(build_coplanar_plans(planeChange.orbits.back(), to, options));
        plans.push_back(
            planeChange.append_plan(transfer, transfer.name + " after a " + format_angle_in_degrees(planeAngle) + " plane change on the initial orbit")
        );
    }
    if (strategy == PlaneChangeStrategy::AUTO || strategy == PlaneChangeStrategy::AT_TARGET_ORBIT) {
        const Conic targetInInitialPlane = to.build_rotated_about_axis(nodeLine, -planeAngle);
        const Plan transfer    = select_cheapest_plan(build_coplanar_plans(from, targetInInitialPlane, options));
        const Plan planeChange = build_plane_change_plan(targetInInitialPlane, nodeLine, planeAngle);
        plans.push_back(transfer.append_plan(planeChange, transfer.name + " then a " + format_angle_in_degrees(planeAngle) + " plane change on the target orbit"));
    }
    if (strategy == PlaneChangeStrategy::AUTO || strategy == PlaneChangeStrategy::COMBINED) {
        auto combined = build_combined_plane_change_plans(from, to, nodeLine, planeAngle, options);
        plans.insert(plans.end(), std::make_move_iterator(combined.begin()), std::make_move_iterator(combined.end()));
    }
    return sort_by_delta_v(std::move(plans));
}

/**
 * @brief Build a plan in which no burn exceeds the limit, by re-planning from the current orbit after every burn
 *
 * Each step applies the impulsive rules to the current orbit and walks the candidates cheapest first. If every
 * remaining burn of a candidate fits within the limit, the rest of that candidate is taken and the plan is complete.
 * Otherwise only its first non-negligible burn is taken, clipped to the limit along its direction, and the next step
 * re-plans from the resulting orbit, so every arc is planned from its own elements. Candidates whose clipped burn would
 * leave an open orbit or a periapsis below TransferOptions::minPeriapsisRadius are skipped. A burn that would land on
 * the same point as the previous one waits one revolution of the current orbit.
 *
 * @param from The initial orbit
 * @param to The target orbit
 * @param limit The largest allowed magnitude of any single burn
 * @param options The planning options
 * @return Plan The plan, named after the first step's cheapest strategy (noting the limit if any burn was clipped)
 * @throws std::invalid_argument If no candidate can take a step within the limit and periapsis constraint, or
 * candidate generation fails (see build_candidate_plans)
 * @throws std::runtime_error If the remaining delta-v stops decreasing or the target is not reached within the step cap
 */
Plan build_limited_plan(const Conic& from, const Conic& to, const Velocity& limit, const TransferOptions& options)
{
    constexpr std::size_t maxSteps   = 10000;
    constexpr std::size_t maxStalled = 50;
    const Angle samePoint            = 1.0e-9 * rad;

    std::vector<Conic> orbits{ from };
    std::vector<astro::Direction<astro::frames::primary>> points;
    std::vector<std::size_t> revolutions{ 0 };
    std::vector<bool> limited;
    std::string strategyName;

    // Delta-v of a burn at point from before onto after
    const auto compute_burn_magnitude =
        [](const Conic& before, const Conic& after, const astro::Direction<astro::frames::primary>& point) {
            return (after.compute_velocity_along_direction(point) - before.compute_velocity_along_direction(point)).norm();
        };
    // Adds a burn and the orbit it leaves the spacecraft on, waiting a revolution if it repeats the previous point
    const auto append_burn = [&](const astro::Direction<astro::frames::primary>& point, const Conic& next, bool wasLimited) {
        if (!points.empty() && points.back().offset_angle(point) < samePoint) { revolutions.back() += 1; }
        points.push_back(point);
        orbits.push_back(next);
        revolutions.push_back(0);
        limited.push_back(wasLimited);
    };
    // Packages the burns taken so far as a plan
    const auto build_result = [&]() {
        const bool anyLimited = std::find(limited.begin(), limited.end(), true) != limited.end();
        const std::string name =
            anyLimited ? std::format("{}, burns limited to {:.3f} km/s", strategyName, limit.numerical_value_in(km / s)) : strategyName;
        Plan plan(name, orbits, points);
        plan.extraRevolutions = revolutions;
        plan.limitedBurns     = limited;
        return plan;
    };

    Velocity previousRemaining = std::numeric_limits<Velocity>::max();
    std::size_t stalledSteps   = 0;
    for (std::size_t step = 0; step < maxSteps; ++step) {
        const Conic current = orbits.back();
        bool advanced       = false;

        for (const Plan& candidate : build_candidate_plans(current, to, options)) {
            if (strategyName.empty()) { strategyName = candidate.name; }

            // Negligible burns are ignored both for the limit check and when choosing the first burn to take
            std::vector<std::size_t> effectiveBurns;
            bool allWithinLimit = true;
            for (std::size_t ii = 0; ii < candidate.burnPoints.size(); ++ii) {
                const Velocity magnitude =
                    compute_burn_magnitude(candidate.orbits[ii], candidate.orbits[ii + 1], candidate.burnPoints[ii]);
                if (magnitude < NEGLIGIBLE_BURN) { continue; }
                effectiveBurns.push_back(ii);
                allWithinLimit = allWithinLimit && magnitude <= limit + NEGLIGIBLE_BURN;
            }

            // Already on the target orbit, or the rest of the transfer fits within the limit
            if (allWithinLimit) {
                for (const std::size_t ii : effectiveBurns) {
                    append_burn(candidate.burnPoints[ii], candidate.orbits[ii + 1], false);
                }
                return build_result();
            }

            // Take only the first burn, clipped to the limit
            const std::size_t first                               = effectiveBurns.front();
            const astro::Direction<astro::frames::primary>& point = candidate.burnPoints[first];
            const auto velocityBefore                             = current.compute_velocity_along_direction(point);
            const auto deltaV = candidate.orbits[first + 1].compute_velocity_along_direction(point) - velocityBefore;

            std::optional<Conic> next;
            const bool wasLimited = deltaV.norm() > limit;
            if (!wasLimited) { next = candidate.orbits[first + 1]; }
            else {
                // Apply the clipped burn and take whatever orbit results; an open orbit rules this candidate out
                const auto position = current.compute_position_at_true_anomaly(current.compute_true_anomaly_of_direction(point));
                try {
                    next = Conic::build_from_state(
                        astro::Cartesian<astro::frames::primary>(position, velocityBefore + deltaV.direction() * limit),
                        current.mu
                    );
                }
                catch (const std::invalid_argument&) {
                    continue;
                }
            }

            if (next->get_periapsis_radius() < options.minPeriapsisRadius) { continue; }

            append_burn(point, *next, wasLimited);
            advanced = true;

            // The remaining cost must keep shrinking, or the re-planning is going round in circles
            const Velocity remaining = candidate.compute_total_delta_v();
            stalledSteps             = (remaining < previousRemaining - NEGLIGIBLE_BURN) ? 0 : stalledSteps + 1;
            previousRemaining        = remaining;
            break;
        }

        if (!advanced) {
            throw std::invalid_argument("No transfer keeps every burn within maxDeltaVPerBurn without an intermediate orbit dropping below minPeriapsisRadius.");
        }
        if (stalledSteps > maxStalled) {
            throw std::runtime_error("Re-planning under maxDeltaVPerBurn stopped reducing the remaining delta-v.");
        }
    }
    throw std::runtime_error("Re-planning under maxDeltaVPerBurn did not reach the target orbit.");
}

/**
 * @brief Infer what a burn does from its geometry
 *
 * A change in speed or radial velocity changes the orbit's shape; a change in orbit normal changes its plane.
 *
 * @param before The orbit before the burn
 * @param after The orbit after the burn
 * @param stateBefore The state immediately before the burn
 * @param stateAfter The state immediately after the burn
 * @return BurnPurpose The inferred purpose (SHAPE_CHANGE if neither changes noticeably)
 */
BurnPurpose infer_burn_purpose(
    const Conic& before,
    const Conic& after,
    const astro::Cartesian<astro::frames::primary>& stateBefore,
    const astro::Cartesian<astro::frames::primary>& stateAfter
)
{
    const auto rHat = stateBefore.get_position().direction();
    const bool speedChanged = mp_units::abs(stateAfter.get_velocity().norm() - stateBefore.get_velocity().norm()) > SAME_SPEED;
    const bool radialChanged = mp_units::abs(stateAfter.get_velocity().dot(rHat) - stateBefore.get_velocity().dot(rHat)) > SAME_SPEED;
    const bool shapeChanged = speedChanged || radialChanged;
    const bool planeChanged = before.wHat.offset_angle(after.wHat) > PLANE_TOLERANCE;
    if (shapeChanged && planeChanged) { return BurnPurpose::SHAPE_AND_PLANE_CHANGE; }
    return planeChanged ? BurnPurpose::PLANE_CHANGE : BurnPurpose::SHAPE_CHANGE;
}

/**
 * @brief Walk a plan forward in time from the initial state to build the transfer
 *
 * Each burn happens at the first time its point is reached on the current orbit, plus any extra revolutions. Burns
 * with negligible delta-v are dropped (their coast is merged into the next one) unless the plan gives them an explicit
 * purpose.
 *
 * @param plan The plan to follow
 * @param initial The initial state, on the plan's first orbit
 * @param epoch The epoch of the initial state
 * @param finalCoast How long to coast on the last orbit after the last burn (on top of its extra revolutions)
 * @return ImpulsiveTransfer The transfer
 * @throws std::logic_error If the plan has a burn between orbits that do not intersect at the burn point
 */
ImpulsiveTransfer
    build_transfer_from_plan(const Plan& plan, const astro::Cartesian<astro::frames::primary>& initial, const astro::Date& epoch, const Time& finalCoast)
{
    const GravParam& mu = plan.orbits.front().mu;
    std::vector<CoastArc> coasts;
    std::vector<ImpulsiveBurn> burns;

    CoastArc current{ .start = epoch, .duration = Time::zero(), .initialState = initial, .elements = {} };
    Angle anomaly        = plan.orbits.front().compute_true_anomaly_of_direction(initial.get_position().direction());
    astro::Date burnTime = epoch;

    for (std::size_t ii = 0; ii < plan.burnPoints.size(); ++ii) {
        const Conic& from                                     = plan.orbits[ii];
        const Conic& to                                       = plan.orbits[ii + 1];
        const astro::Direction<astro::frames::primary>& point = plan.burnPoints[ii];

        // Coast on the current orbit to the burn point
        const Angle burnAnomaly = from.compute_true_anomaly_of_direction(point);
        const Time coast        = from.compute_time_between_true_anomalies(anomaly, burnAnomaly) +
                           from.get_period() * static_cast<double>(plan.extraRevolutions[ii]);
        current.duration += coast;
        burnTime = burnTime + coast;


        // An impulsive burn cannot move the spacecraft, so both orbits must pass through the burn point
        if (mp_units::abs(from.compute_radius_at_true_anomaly(burnAnomaly) - to.compute_radius_along_direction(point)) > RADIUS_TOLERANCE) {
            throw std::logic_error("Impulsive transfer plan has a burn between orbits that do not intersect.");
        }
        const astro::Cartesian<astro::frames::primary> before = from.compute_state_at_true_anomaly(burnAnomaly);
        const astro::Cartesian<astro::frames::primary> after(before.get_position(), to.compute_velocity_along_direction(point));
        const astro::VelocityVector<astro::frames::primary> deltaV(after.get_velocity() - before.get_velocity());
        anomaly = to.compute_true_anomaly_of_direction(point);

        // Skipping the burn keeps accumulating time on the current coast
        if (deltaV.norm() < NEGLIGIBLE_BURN && !plan.purposes[ii]) { continue; }

        // Close the current coast at the burn and start a new one from the state after it

        current.elements = astro::Keplerian<astro::frames::primary>(current.initialState, mu);
        coasts.push_back(current);
        burns.push_back(
            ImpulsiveBurn{ .epoch       = burnTime,
                           .stateBefore = before,
                           .stateAfter  = after,
                           .deltaV      = deltaV,
                           .purpose     = plan.purposes[ii].value_or(infer_burn_purpose(from, to, before, after)),
                           .planeChange = from.wHat.offset_angle(to.wHat),
                           .limitedByMaxDeltaV = plan.limitedBurns[ii] }
        );
        current = CoastArc{ .start = burnTime, .duration = Time::zero(), .initialState = after, .elements = {} };
    }


    current.duration += finalCoast + plan.orbits.back().get_period() * static_cast<double>(plan.extraRevolutions.back());
    current.elements = astro::Keplerian<astro::frames::primary>(current.initialState, mu);
    coasts.push_back(current);
    return ImpulsiveTransfer(plan.name, mu, std::move(coasts), std::move(burns));
}

/**
 * @brief Compute the epoch of the last burn of a plan, without building the full transfer
 *
 * Uses the same timing rules as build_transfer_from_plan.
 *
 * @param plan The plan to follow
 * @param initial The initial state, on the plan's first orbit
 * @param epoch The epoch of the initial state
 * @return astro::Date The epoch of the last burn (the initial epoch if there are no burns)
 */
astro::Date compute_arrival_epoch(const Plan& plan, const astro::Cartesian<astro::frames::primary>& initial, const astro::Date& epoch)
{
    Angle anomaly    = plan.orbits.front().compute_true_anomaly_of_direction(initial.get_position().direction());
    astro::Date time = epoch;
    for (std::size_t ii = 0; ii < plan.burnPoints.size(); ++ii) {
        const Conic& from       = plan.orbits[ii];
        const Angle burnAnomaly = from.compute_true_anomaly_of_direction(plan.burnPoints[ii]);
        time                    = time + from.compute_time_between_true_anomalies(anomaly, burnAnomaly) +
               from.get_period() * static_cast<double>(plan.extraRevolutions[ii]);
        anomaly = plan.orbits[ii + 1].compute_true_anomaly_of_direction(plan.burnPoints[ii]);
    }
    return time;
}

/**
 * @brief Add initial-orbit waits and/or a phasing orbit at the arrival point so the transfer arrives with the target
 *
 * For every number of waiting revolutions on the initial orbit, the timing error at arrival is computed. If it is
 * negligible no phasing is needed; otherwise phasing orbits through the arrival point with 1 to maxPhasingRevolutions
 * revolutions are tried, either longer (letting the target catch up) or shorter (catching the target a revolution
 * early). Phasing entry can be folded into the arrival burn, or be a separate burn one target-orbit revolution after
 * arrival; each variant is only considered when its entry burn stays within the limit. Phasing orbits whose exit burn
 * exceeds the limit or whose periapsis is below minPeriapsisRadius are rejected. The candidate with the lowest extra
 * delta-v is chosen, with ties going to the earliest arrival.
 *
 * @param plan The transfer to the target orbit, without phasing
 * @param initial The initial state, on the plan's first orbit
 * @param epoch The epoch of the initial state
 * @param targetState The target's state at phasing.targetEpoch
 * @param phasing The phasing options
 * @param maxDeltaVPerBurn The largest allowed magnitude of any single burn
 * @param minPeriapsisRadius The lowest periapsis allowed for a phasing orbit
 * @return Plan The plan with the cheapest phasing
 * @throws std::invalid_argument If the plan has no burn points, or no feasible phasing orbit is found
 */
Plan add_phasing_to_plan(
    const Plan& plan,
    const astro::Cartesian<astro::frames::primary>& initial,
    const astro::Date& epoch,
    const astro::Cartesian<astro::frames::primary>& targetState,
    const PhasingOptions& phasing,
    const Velocity& maxDeltaVPerBurn,
    const Distance& minPeriapsisRadius
)
{
    if (plan.burnPoints.empty()) {
        throw std::invalid_argument("Phasing needs a transfer with at least one burn point.");
    }

    const Conic& target                                     = plan.orbits.back();
    const Conic& beforeArrival                              = plan.orbits[plan.orbits.size() - 2];
    const astro::Direction<astro::frames::primary>& arrival = plan.burnPoints.back();
    const Angle arrivalAnomaly                              = target.compute_true_anomaly_of_direction(arrival);
    const Angle targetAnomaly0 = target.compute_true_anomaly_of_direction(targetState.get_position().direction());
    const Distance rArrival    = target.compute_radius_at_true_anomaly(arrivalAnomaly);
    const astro::VelocityVector<astro::frames::primary> vTarget = target.compute_velocity_at_true_anomaly(arrivalAnomaly);
    const astro::VelocityVector<astro::frames::primary> vIncoming = beforeArrival.compute_velocity_along_direction(arrival);
    const Velocity directCost = (vTarget - vIncoming).norm();
    const Time targetPeriod   = target.get_period();

    // Keeps the candidate with the lowest extra delta-v, breaking ties by the earlier arrival
    std::optional<Plan> best;
    Velocity bestCost             = std::numeric_limits<Velocity>::max();
    Time bestTime                 = std::numeric_limits<Time>::max();
    const auto consider_candidate = [&](Plan candidate, const Velocity& extraCost) {
        const Time time = compute_arrival_epoch(candidate, initial, epoch) - epoch;
        if (extraCost < bestCost - NEGLIGIBLE_BURN || (mp_units::abs(extraCost - bestCost) <= NEGLIGIBLE_BURN && time < bestTime)) {
            bestCost = extraCost;
            bestTime = time;
            best     = std::move(candidate);
        }
    };

    for (std::size_t wait = 0; wait <= phasing.maxWaitRevolutions; ++wait) {
        Plan waited                = plan;
        waited.extraRevolutions[0] = wait;

        // How long after the chaser arrives the target reaches the arrival point
        const astro::Date arrivalTime = compute_arrival_epoch(waited, initial, epoch);
        const Angle targetAnomaly = target.compute_true_anomaly_after_time(targetAnomaly0, arrivalTime - phasing.targetEpoch);
        const Time lag = target.compute_time_between_true_anomalies(targetAnomaly, arrivalAnomaly);

        if (lag < PHASE_TOLERANCE || targetPeriod - lag < PHASE_TOLERANCE) {
            consider_candidate(std::move(waited), 0.0 * km / s);
            continue;
        }

        for (std::size_t nRevs = 1; nRevs <= phasing.maxPhasingRevolutions; ++nRevs) {
            // Either fall behind the target by the lag (longer period) or let it catch up a revolution early (shorter)
            for (const std::size_t targetRevs : { nRevs - 1, nRevs }) {
                const Time phasingPeriod = (lag + targetPeriod * static_cast<double>(targetRevs)) / static_cast<double>(nRevs);
                if (phasingPeriod <= Time::zero()) { continue; }

                // Phasing orbit through the arrival point, tangent to the target velocity, with the required period
                const Distance a = mp_units::cbrt(target.mu * pow<2>(phasingPeriod / (2.0 * std::numbers::pi)));
                if (a <= rArrival / 2.0) { continue; }
                const Velocity speed     = mp_units::sqrt(target.mu * (2.0 / rArrival - 1.0 / a));
                const Conic phasingOrbit = Conic::build_from_state(
                    astro::Cartesian<astro::frames::primary>(
                        target.compute_position_at_true_anomaly(arrivalAnomaly),
                        astro::VelocityVector<astro::frames::primary>(vTarget.direction() * speed)
                    ),
                    target.mu
                );
                if (phasingOrbit.get_periapsis_radius() < minPeriapsisRadius) { continue; }

                const astro::VelocityVector<astro::frames::primary> vPhasing =
                    phasingOrbit.compute_velocity_along_direction(arrival);
                const Velocity combinedEntry = (vPhasing - vIncoming).norm();
                const Velocity separateEntry = (vPhasing - vTarget).norm();
                const Velocity exitBurn      = (vTarget - vPhasing).norm();
                // Burns within the limit, allowing for round-off
                const auto within_limit = [&](const Velocity& burn) {
                    return burn <= maxDeltaVPerBurn + NEGLIGIBLE_BURN;
                };
                if (!within_limit(exitBurn)) { continue; }

                const std::string name = std::format("{} with {} phasing revolution(s)", plan.name, nRevs) +
                                         (wait > 0 ? std::format(", after waiting {} revolution(s)", wait) : "");

                // Entry folded into the arrival burn: [..., before arrival, phasing, target]
                if (within_limit(combinedEntry)) {
                    std::vector<Conic> orbits(waited.orbits.begin(), waited.orbits.end() - 1);
                    orbits.push_back(phasingOrbit);
                    orbits.push_back(target);
                    std::vector<astro::Direction<astro::frames::primary>> points(waited.burnPoints);
                    points.push_back(arrival);

                    Plan phased(name, std::move(orbits), std::move(points));
                    std::copy(
                        waited.extraRevolutions.begin(), waited.extraRevolutions.end() - 1, phased.extraRevolutions.begin()
                    );
                    std::copy(waited.purposes.begin(), waited.purposes.end() - 1, phased.purposes.begin());
                    std::copy(waited.limitedBurns.begin(), waited.limitedBurns.end() - 1, phased.limitedBurns.begin());
                    phased.extraRevolutions[phased.orbits.size() - 2]   = nRevs;
                    phased.purposes[phased.purposes.size() - 2]         = BurnPurpose::PHASING_ENTRY;
                    phased.purposes.back()                              = BurnPurpose::PHASING_EXIT;
                    phased.limitedBurns[phased.limitedBurns.size() - 2] = false;
                    consider_candidate(std::move(phased), combinedEntry + exitBurn - directCost);
                }

                // Separate entry one target revolution after arrival: [..., target, phasing, target]
                if (within_limit(separateEntry)) {
                    std::vector<Conic> orbits(waited.orbits);
                    orbits.push_back(phasingOrbit);
                    orbits.push_back(target);
                    std::vector<astro::Direction<astro::frames::primary>> points(waited.burnPoints);
                    points.push_back(arrival);
                    points.push_back(arrival);

                    Plan phased(name, std::move(orbits), std::move(points));
                    std::copy(waited.extraRevolutions.begin(), waited.extraRevolutions.end(), phased.extraRevolutions.begin());
                    std::copy(waited.purposes.begin(), waited.purposes.end(), phased.purposes.begin());
                    std::copy(waited.limitedBurns.begin(), waited.limitedBurns.end(), phased.limitedBurns.begin());
                    phased.extraRevolutions[waited.orbits.size() - 1] = 1;
                    phased.extraRevolutions[phased.orbits.size() - 2] = nRevs;
                    phased.purposes[phased.purposes.size() - 2]       = BurnPurpose::PHASING_ENTRY;
                    phased.purposes.back()                            = BurnPurpose::PHASING_EXIT;
                    consider_candidate(std::move(phased), separateEntry + exitBurn);
                }
            }
        }
    }

    if (!best) {
        throw std::invalid_argument("No feasible phasing orbit was found; try more phasing revolutions, a higher burn limit, or a lower minimum periapsis.");
    }
    return *best;
}

} // namespace

ImpulsiveTransfer plan_transfer(
    const astro::State& initial,
    const astro::Keplerian<astro::frames::primary>& target,
    const Velocity& maxDeltaVPerBurn,
    const TransferOptions& options,
    const GravParam& mu
)
{
    if (options.type == TransferType::BIELLIPTIC && !options.biellipticRadius) {
        throw std::invalid_argument("Bielliptic transfers need TransferOptions::biellipticRadius.");
    }
    if (maxDeltaVPerBurn <= Velocity::zero()) { throw std::invalid_argument("maxDeltaVPerBurn must be positive."); }


    const astro::Cartesian<astro::frames::primary> initialState =
        initial.in_element_set<astro::Cartesian<astro::frames::primary>>();
    const astro::Cartesian<astro::frames::primary> targetState(target, mu);
    const Conic from = Conic::build_from_state(initialState, mu);
    const Conic to   = Conic::build_from_state(targetState, mu);

    Plan plan = build_limited_plan(from, to, maxDeltaVPerBurn, options);
    if (options.phasing) {
        plan = add_phasing_to_plan(
            plan, initialState, initial.get_epoch(), targetState, *options.phasing, maxDeltaVPerBurn, options.minPeriapsisRadius
        );
    }
    return build_transfer_from_plan(plan, initialState, initial.get_epoch(), options.finalCoast);
}

ImpulsiveTransfer plan_hohmann_transfer(
    const astro::State& initial,
    const astro::Keplerian<astro::frames::primary>& target,
    const Velocity& maxDeltaVPerBurn,
    TransferOptions options,
    const GravParam& mu
)
{
    options.type = TransferType::HOHMANN;
    return plan_transfer(initial, target, maxDeltaVPerBurn, options, mu);
}

ImpulsiveTransfer plan_bielliptic_transfer(
    const astro::State& initial,
    const astro::Keplerian<astro::frames::primary>& target,
    const Distance& intermediateRadius,
    const Velocity& maxDeltaVPerBurn,
    TransferOptions options,
    const GravParam& mu
)
{
    options.type             = TransferType::BIELLIPTIC;
    options.biellipticRadius = intermediateRadius;
    return plan_transfer(initial, target, maxDeltaVPerBurn, options, mu);
}

} // namespace impulsive
} // namespace hermes
} // namespace astrea
