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

#include <hermes/thrust-arcs/solver.hpp>

#include <algorithm>
#include <format>
#include <limits>
#include <numbers>
#include <stdexcept>
#include <string>
#include <vector>

#include <mp-units/math.h>
#include <mp-units/systems/si/math.h>

#include <astro/utilities/conversions.hpp>

#include <hermes/trajectory/propagation.hpp>

namespace astrea {
namespace hermes {
namespace thrust_arcs {

using mp_units::one;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;

namespace {

using Elements         = astro::Keplerian<astro::frames::primary>;
using PrimaryDirection = astro::Direction<astro::frames::primary>;
using RicDirection     = astro::Direction<astro::frames::dynamic::ric>;

// Thrust steps are never shorter than this, so the final shrinking arcs do not stall on tiny steps
const Time MIN_THRUST_STEP = 1.0 * s;

// Steps aimed at an arc edge land within this of it; see is_inside_arc
const Angle ARC_EDGE_TOLERANCE = 0.01 * deg;

/**
 * @brief The target resolved against the current orbit: untargeted elements take their current values
 */
struct ResolvedTarget {
    Distance apogeeRadius;   //!< The apogee radius implied by the target semimajor axis and eccentricity
    Distance perigeeRadius;  //!< The perigee radius implied by the target semimajor axis and eccentricity
    Distance apseTolerance;  //!< Apse radius errors below this need no more thrust
    PrimaryDirection normal; //!< The orbit normal of the target plane
};

/**
 * @brief One active rule-based arc: its unit thrust direction and the delta-v it still needs
 */
struct ArcContribution {
    RicDirection direction; //!< The locally optimal unit thrust direction for this arc's objective
    Velocity deltaVNeeded;  //!< An estimate of the delta-v still needed for this arc's objective
};

/**
 * @brief The radial and in-track change of an apse radius per unit delta-v, from Gauss's equations
 */
struct ApseSensitivity {
    Time radial;  //!< Apse radius change per unit radial delta-v
    Time inTrack; //!< Apse radius change per unit in-track delta-v
};

/**
 * @brief Build the orbit normal of a plane from its inclination and right ascension
 *
 * @param inclination The plane's inclination
 * @param rightAscension The plane's right ascension of the ascending node
 * @return PrimaryDirection The unit orbit normal in the primary frame
 */
PrimaryDirection build_orbit_normal(const Angle& inclination, const Angle& rightAscension)
{
    using mp_units::si::cos;
    using mp_units::si::sin;
    return PrimaryDirection{ sin(rightAscension) * sin(inclination), -cos(rightAscension) * sin(inclination), cos(inclination) };
}

/**
 * @brief Resolve the target against the current orbit
 *
 * @param target The targeted elements and tolerances
 * @param elements The current osculating elements, which stand in for untargeted elements
 * @return ResolvedTarget The target apse radii, apse tolerance and target plane normal
 * @throws std::invalid_argument If the targeted shape has a non-positive perigee radius
 */
ResolvedTarget resolve_target(const ThrustArcTarget& target, const Elements& elements)
{
    const Distance semimajorAxis = target.semimajorAxis.value_or(elements.get_semimajor());
    const Unitless eccentricity  = target.eccentricity.value_or(elements.get_eccentricity());
    const Distance perigeeRadius = semimajorAxis * (1.0 * one - eccentricity);
    if (perigeeRadius <= Distance::zero()) {
        throw std::invalid_argument("The targeted orbit must have a positive perigee radius.");
    }

    // Apse errors within half of the tighter element tolerance keep both the semimajor axis and eccentricity in tolerance
    Distance apseTolerance = std::numeric_limits<Distance>::max();
    if (target.semimajorAxis) { apseTolerance = std::min(apseTolerance, target.semimajorAxisTolerance); }
    if (target.eccentricity) { apseTolerance = std::min(apseTolerance, semimajorAxis * target.eccentricityTolerance); }

    return ResolvedTarget{ .apogeeRadius  = semimajorAxis * (1.0 * one + eccentricity),
                           .perigeeRadius = perigeeRadius,
                           .apseTolerance = 0.5 * apseTolerance,
                           .normal        = build_orbit_normal(
                               target.inclination.value_or(elements.get_inclination()),
                               target.rightAscension.value_or(elements.get_right_ascension())
                           ) };
}

/**
 * @brief Check whether the targeted shape elements are within tolerance
 *
 * @param target The targeted elements and tolerances
 * @param elements The current osculating elements
 * @return bool True if every targeted shape element is within its tolerance
 */
bool is_shape_converged(const ThrustArcTarget& target, const Elements& elements)
{
    return (!target.semimajorAxis || mp_units::abs(elements.get_semimajor() - *target.semimajorAxis) <= target.semimajorAxisTolerance) &&
           (!target.eccentricity || mp_units::abs(elements.get_eccentricity() - *target.eccentricity) <= target.eccentricityTolerance);
}

/**
 * @brief Check whether the targeted plane elements are within tolerance
 *
 * Right ascension is not checked for equatorial targets, where it is undefined.
 *
 * @param target The targeted elements and tolerances
 * @param elements The current osculating elements
 * @return bool True if every targeted plane element is within its tolerance
 */
bool is_plane_converged(const ThrustArcTarget& target, const Elements& elements)
{
    const bool inclinationConverged =
        !target.inclination || mp_units::abs(elements.get_inclination() - *target.inclination) <= target.inclinationTolerance;

    const Angle targetInclination = target.inclination.value_or(elements.get_inclination());
    const bool isEquatorialTarget =
        mp_units::abs(mp_units::si::sin(targetInclination)) < mp_units::si::sin(target.inclinationTolerance);
    const bool rightAscensionConverged =
        !target.rightAscension || isEquatorialTarget ||
        mp_units::abs(astro::wrap_to_pm_pi(elements.get_right_ascension() - *target.rightAscension)) <= target.rightAscensionTolerance;
    return inclinationConverged && rightAscensionConverged;
}

/**
 * @brief Compute how an apse radius changes per unit radial and in-track delta-v at the current point
 *
 * Built from Gauss's equations for the semimajor axis and eccentricity: r_a = a (1 + e) and r_p = a (1 - e).
 *
 * @param elements The current osculating elements
 * @param mu The gravitational parameter of the central body
 * @param isApogee True for the apogee radius, false for the perigee radius
 * @return ApseSensitivity The apse radius change per unit radial and in-track delta-v
 */
ApseSensitivity compute_apse_sensitivity(const Elements& elements, const GravParam& mu, bool isApogee)
{
    using mp_units::si::cos;
    using mp_units::si::sin;

    const Distance& a = elements.get_semimajor();
    const Unitless& e = elements.get_eccentricity();
    const Angle& nu   = elements.get_true_anomaly();

    const Distance p                = a * (1.0 * one - e * e);
    const SpecificAngularMomentum h = mp_units::sqrt(mu * p);
    const Distance r                = p / (1.0 * one + e * cos(nu));

    // Semimajor axis changes per unit delta-v, and eccentricity changes scaled by a so both are lengths per unit delta-v
    const Time semimajorRadial           = 2.0 * a * a * e * sin(nu) / h;
    const Time semimajorInTrack          = 2.0 * a * a * p / (h * r);
    const Time scaledEccentricityRadial  = a * p * sin(nu) / h;
    const Time scaledEccentricityInTrack = a * ((p + r) * cos(nu) + r * e) / h;

    // d(r_a) = (1 + e) da + a de and d(r_p) = (1 - e) da - a de
    const Unitless shapeFactor    = isApogee ? 1.0 * one + e : 1.0 * one - e;
    const double eccentricitySign = isApogee ? 1.0 : -1.0;
    return ApseSensitivity{ .radial  = shapeFactor * semimajorRadial + eccentricitySign * scaledEccentricityRadial,
                            .inTrack = shapeFactor * semimajorInTrack + eccentricitySign * scaledEccentricityInTrack };
}

/**
 * @brief Build the contribution of an apse arc: steer one apse radius toward its target
 *
 * @param elements The current osculating elements
 * @param mu The gravitational parameter of the central body
 * @param isApogee True to steer the apogee radius (arc around perigee), false for the perigee radius (arc around apogee)
 * @param error The current apse radius minus its target
 * @return ArcContribution The gradient direction against the error and the delta-v estimated to remove it
 */
ArcContribution build_apse_contribution(const Elements& elements, const GravParam& mu, bool isApogee, const Distance& error)
{
    const ApseSensitivity sensitivity = compute_apse_sensitivity(elements, mu, isApogee);
    const Time magnitude              = mp_units::hypot(sensitivity.radial, sensitivity.inTrack);
    const double sign                 = error > Distance::zero() ? -1.0 : 1.0;
    return ArcContribution{
        .direction = RicDirection{ sign * sensitivity.radial / magnitude, sign * sensitivity.inTrack / magnitude, 0.0 * one },
        .deltaVNeeded = mp_units::abs(error) / magnitude
    };
}

/**
 * @brief Check whether an angle lies inside an arc, allowing for landing just short of its edges
 *
 * The true anomaly only increases, so the arc runs from just before its entry to just before its exit: a coast that
 * lands a hair short of the entry counts as inside, and a thrust step that lands a hair short of the exit counts as
 * outside. Either way no near-zero step is needed to cross the edge.
 *
 * @param angle The angle to check
 * @param centre The centre of the arc
 * @param halfWidth The half-width of the arc
 * @return bool True if the angle is inside the arc
 */
bool is_inside_arc(const Angle& angle, const Angle& centre, const Angle& halfWidth)
{
    const Angle fromCentre = astro::wrap_to_pm_pi(angle - centre);
    return fromCentre >= -halfWidth - ARC_EDGE_TOLERANCE && fromCentre < halfWidth - ARC_EDGE_TOLERANCE;
}

/**
 * @brief Which objective a rule-based arc serves
 */
enum class ArcKind {
    APOGEE,  //!< Centred on perigee, steering the apogee radius
    PERIGEE, //!< Centred on apogee, steering the perigee radius
    PLANE    //!< Centred on a node of the current and target planes, turning the orbit normal
};

/**
 * @brief An arc whose objective is not yet met: where it is centred and what flying it now would contribute
 */
struct CandidateArc {
    ArcKind kind;                 //!< The objective the arc serves
    Angle centre;                 //!< The centre of the arc, as a true anomaly
    ArcContribution contribution; //!< The direction and remaining delta-v if the arc is flown now
};

/**
 * @brief Compute the coast time from the current true anomaly forward to another, on the osculating orbit
 *
 * @param elements The current osculating elements
 * @param trueAnomaly The true anomaly to reach (any value; it is reached on the current or next revolution)
 * @param period The osculating period
 * @return Time The time to reach the true anomaly, in [0, period)
 */
Time compute_time_to_true_anomaly(const Elements& elements, const Angle& trueAnomaly, const Time& period)
{
    const Unitless& e       = elements.get_eccentricity();
    const Angle& current    = elements.get_true_anomaly();
    const Angle advance     = astro::wrap_angle(trueAnomaly - current);
    const Angle meanAdvance = astro::wrap_angle(
        astro::convert_true_anomaly_to_mean_anomaly(current + advance, e) - astro::convert_true_anomaly_to_mean_anomaly(current, e)
    );
    return meanAdvance / (2.0 * std::numbers::pi * rad) * period;
}

/**
 * @brief Describe a solve for its name
 *
 * @param target The targeted elements
 * @param settings The solver settings
 * @return std::string A description such as "Thrust arcs (+/-30 deg) targeting semimajor axis, inclination"
 */
std::string describe_solve(const ThrustArcTarget& target, const ThrustArcSettings& settings)
{
    std::string targeted;
    const auto add = [&targeted](bool isTargeted, const std::string& name) {
        if (isTargeted) { targeted += (targeted.empty() ? "" : ", ") + name; }
    };
    add(target.semimajorAxis.has_value(), "semimajor axis");
    add(target.eccentricity.has_value(), "eccentricity");
    add(target.inclination.has_value(), "inclination");
    add(target.rightAscension.has_value(), "right ascension");
    return std::format("Thrust arcs (+/-{:.0f} deg) targeting {}", settings.arcHalfWidth.numerical_value_in(deg), targeted);
}

} // namespace

ThrustArcTransfer solve_thrust_arc_transfer(
    const astro::State& initial,
    const ThrustArcTarget& target,
    const Acceleration& thrustAcceleration,
    astro::Integrator& integrator,
    const astro::Spacecraft& spacecraft,
    const ThrustArcSettings& settings,
    const GravParam& mu
)
{
    if (!target.semimajorAxis && !target.eccentricity && !target.inclination && !target.rightAscension) {
        throw std::invalid_argument("Thrust-arc transfers need at least one targeted element.");
    }
    if (thrustAcceleration <= Acceleration::zero()) {
        throw std::invalid_argument("Thrust-arc transfers need a positive thrust acceleration.");
    }
    if (settings.arcHalfWidth <= Angle::zero() || settings.arcHalfWidth > 90.0 * deg) {
        throw std::invalid_argument("The thrust arc half-width must be positive and at most 90 deg.");
    }
    if (settings.controlStepOrbitFraction <= 0.0 * one) {
        throw std::invalid_argument("The control step fraction must be positive.");
    }

    const bool isShapeTargeted = target.semimajorAxis || target.eccentricity;
    const bool isPlaneTargeted = target.inclination || target.rightAscension;

    std::vector<ThrustArcControlStep> steps;
    astro::State state = initial;
    bool converged     = false;
    while (true) {
        const auto cartesian = state.in_element_set<astro::Cartesian<astro::frames::primary>>();
        const Elements elements(cartesian, mu);

        const bool shapeConverged = is_shape_converged(target, elements);
        const bool planeConverged = is_plane_converged(target, elements);
        if (shapeConverged && planeConverged) {
            converged = true;
            break;
        }

        const Time remaining = settings.maxDuration - (state.get_epoch() - initial.get_epoch());
        if (remaining < MIN_THRUST_STEP) { break; }

        const ResolvedTarget resolved = resolve_target(target, elements);
        const Distance& a             = elements.get_semimajor();
        const Time period             = 2.0 * std::numbers::pi * mp_units::sqrt(a * a * a / mu);
        const Angle& trueAnomaly      = elements.get_true_anomaly();

        // Every arc whose objective is not yet met, with its centre in true anomaly and its contribution if flown now
        std::vector<CandidateArc> candidates;
        if (isShapeTargeted && !shapeConverged) {
            const Distance apogeeError  = a * (1.0 * one + elements.get_eccentricity()) - resolved.apogeeRadius;
            const Distance perigeeError = a * (1.0 * one - elements.get_eccentricity()) - resolved.perigeeRadius;

            // Thrust near perigee moves apogee; thrust near apogee moves perigee
            if (mp_units::abs(apogeeError) > resolved.apseTolerance) {
                candidates.push_back({ ArcKind::APOGEE, 0.0 * deg, build_apse_contribution(elements, mu, true, apogeeError) });
            }
            if (mp_units::abs(perigeeError) > resolved.apseTolerance) {
                candidates.push_back({ ArcKind::PERIGEE, 180.0 * deg, build_apse_contribution(elements, mu, false, perigeeError) });
            }
        }

        if (isPlaneTargeted && !planeConverged) {
            const auto& position          = cartesian.get_position();
            const PrimaryDirection normal = position.cross(cartesian.get_velocity()).direction();
            const auto nodeLine           = normal.cross(resolved.normal);

            // The planes only turn about their intersection line, so the plane arcs are centred on its two nodes
            if (nodeLine.norm() > 0.0 * one) {
                const Angle toNode = mp_units::si::atan2(position.cross(nodeLine).dot(normal), position.dot(nodeLine));

                // dh/dt = r x a, so normal thrust turns h toward the target normal when (r x h_hat) . target normal > 0
                const double sign      = position.cross(normal).dot(resolved.normal) >= Distance::zero() ? 1.0 : -1.0;
                const Angle planeError = normal.offset_angle(resolved.normal);
                const SpecificAngularMomentum momentum = position.cross(cartesian.get_velocity()).norm();
                const ArcContribution contribution{ .direction = RicDirection{ 0.0 * one, 0.0 * one, sign * one },
                                                    .deltaVNeeded = planeError / (1.0 * rad) * momentum / position.norm() };
                candidates.push_back({ ArcKind::PLANE, trueAnomaly + toNode, contribution });
                candidates.push_back({ ArcKind::PLANE, trueAnomaly + toNode + 180.0 * deg, contribution });
            }
        }

        // Fly the arcs the spacecraft is inside; note when the first of them ends and when the next one begins
        Velocity radial      = Velocity::zero();
        Velocity inTrack     = Velocity::zero();
        Velocity crossTrack  = Velocity::zero();
        Velocity largestNeed = Velocity::zero();
        Time untilFirstExit  = std::numeric_limits<Time>::max();
        Time untilNextEntry  = std::numeric_limits<Time>::max();
        bool changesApogee   = false;
        bool changesPerigee  = false;
        bool changesPlane    = false;
        for (const CandidateArc& candidate : candidates) {
            if (!is_inside_arc(trueAnomaly, candidate.centre, settings.arcHalfWidth)) {
                untilNextEntry =
                    std::min(untilNextEntry, compute_time_to_true_anomaly(elements, candidate.centre - settings.arcHalfWidth, period));
                continue;
            }

            const ArcContribution& contribution = candidate.contribution;
            radial += contribution.deltaVNeeded * contribution.direction[0];
            inTrack += contribution.deltaVNeeded * contribution.direction[1];
            crossTrack += contribution.deltaVNeeded * contribution.direction[2];
            largestNeed = std::max(largestNeed, contribution.deltaVNeeded);
            untilFirstExit =
                std::min(untilFirstExit, compute_time_to_true_anomaly(elements, candidate.centre + settings.arcHalfWidth, period));

            changesApogee |= candidate.kind == ArcKind::APOGEE;
            changesPerigee |= candidate.kind == ArcKind::PERIGEE;
            changesPlane |= candidate.kind == ArcKind::PLANE;
        }
        const Velocity blendedMagnitude = mp_units::hypot(radial, inTrack, crossTrack);
        const bool isThrusting          = blendedMagnitude > Velocity::zero();

        // Thrust steps end at the first arc exit, or once the largest remaining need is met so the final arcs shrink
        // instead of overshooting. Coasts run straight to the next arc entry in one step (at most a period).
        Time step = isThrusting ?
                        std::min({ settings.controlStepOrbitFraction * period, untilFirstExit, largestNeed / thrustAcceleration }) :
                        std::min(untilNextEntry, period);
        step = snap_duration_to_date_resolution(state.get_epoch(), std::min(std::max(step, MIN_THRUST_STEP), remaining));

        const RicDirection direction =
            isThrusting ? RicDirection{ radial / blendedMagnitude, inTrack / blendedMagnitude, crossTrack / blendedMagnitude } :
                          RicDirection{ 0.0 * one, 1.0 * one, 0.0 * one };

        const astro::Vehicle vehicle =
            isThrusting ?
                astro::Vehicle(
                    astro::ProfiledThrustVehicle(
                        spacecraft,
                        astro::ThrustProfile(
                            { astro::ThrustInterval{
                                .start = state.get_epoch(), .end = state.get_epoch() + step, .acceleration = thrustAcceleration, .direction = direction } }
                        )
                    )
                ) :
                astro::Vehicle(spacecraft);

        steps.push_back(
            ThrustArcControlStep{ .start          = state.get_epoch(),
                                  .duration       = step,
                                  .direction      = direction,
                                  .isThrusting    = isThrusting,
                                  .changesApogee  = changesApogee,
                                  .changesPerigee = changesPerigee,
                                  .changesPlane   = changesPlane }
        );
        state = integrator.propagate_no_storage(state, step, vehicle);
    }

    return ThrustArcTransfer(describe_solve(target, settings), initial, state, thrustAcceleration, std::move(steps), converged);
}

} // namespace thrust_arcs
} // namespace hermes
} // namespace astrea
