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

#include <hermes/edelbaum/solver.hpp>

#include <algorithm>
#include <format>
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
namespace edelbaum {

using mp_units::one;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::ms;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;

namespace {

// A step this close to an antinode is merged into the next half revolution instead of being flown on its own
const Time MIN_STEP_TO_ANTINODE = 1.0 * s;

// Remaining time below this is round-off in the epoch arithmetic, not thrusting left to do
const Time END_TOLERANCE = 1.0 * ms;

/**
 * @brief Compute the time until the next antinode (argument of latitude 90 or 270 deg), assuming a circular orbit
 *
 * Antinodes closer than MIN_STEP_TO_ANTINODE are skipped so a step that lands just short of one does not produce a
 * near-zero step.
 *
 * @param argumentOfLatitude The current argument of latitude, in [0, 2 pi)
 * @param angularRate The current orbital angular rate
 * @return Time The time to the next antinode at the current angular rate
 */
Time compute_time_to_next_antinode(const Angle& argumentOfLatitude, const AngularVelocity& angularRate)
{
    const Angle halfTurn = std::numbers::pi * rad;
    Angle antinode       = halfTurn / 2.0;
    while (antinode <= argumentOfLatitude || (antinode - argumentOfLatitude) / angularRate < MIN_STEP_TO_ANTINODE) {
        antinode += halfTurn;
    }
    return (antinode - argumentOfLatitude) / angularRate;
}

/**
 * @brief Describe a transfer for its name
 *
 * @param initialElements The initial osculating elements
 * @param target The targeted circular orbit
 * @return std::string A description such as "Edelbaum 7000 km, 28.5 deg to 9000 km, 30.0 deg"
 */
std::string describe_transfer(const astro::Keplerian<astro::frames::primary>& initialElements, const EdelbaumTarget& target)
{
    return std::format(
        "Edelbaum {:.0f} km, {:.1f} deg to {:.0f} km, {:.1f} deg",
        initialElements.get_semimajor().numerical_value_in(km),
        initialElements.get_inclination().numerical_value_in(deg),
        target.radius.numerical_value_in(km),
        target.inclination.numerical_value_in(deg)
    );
}

} // namespace

EdelbaumTransfer solve_edelbaum_transfer(
    const astro::State& initial,
    const EdelbaumTarget& target,
    const Acceleration& thrustAcceleration,
    astro::Integrator& integrator,
    const astro::Spacecraft& spacecraft,
    const EdelbaumSettings& settings,
    const GravParam& mu
)
{
    using RicDirection = astro::Direction<astro::frames::dynamic::ric>;

    if (settings.controlStepOrbitFraction <= 0.0 * one) {
        throw std::invalid_argument("The Edelbaum control step fraction must be positive.");
    }

    const astro::Keplerian<astro::frames::primary> initialElements(initial.in_element_set<astro::Cartesian<astro::frames::primary>>(), mu);
    if (initialElements.get_eccentricity() > settings.maxInitialEccentricity) {
        throw std::invalid_argument(
            std::format(
                "Edelbaum transfers start from circular orbits; the initial eccentricity {} exceeds the limit {}.",
                initialElements.get_eccentricity().numerical_value_in(one),
                settings.maxInitialEccentricity.numerical_value_in(one)
            )
        );
    }

    // The semimajor axis stands in for the radius of the near-circular initial orbit
    const Angle inclinationChange = target.inclination - initialElements.get_inclination();
    const EdelbaumSolution solution(initialElements.get_semimajor(), target.radius, mp_units::abs(inclinationChange), thrustAcceleration, mu);
    const double turnSign = inclinationChange >= Angle::zero() ? 1.0 : -1.0;

    std::vector<EdelbaumControlStep> steps;
    astro::State state = initial;
    while (true) {
        const Time elapsed   = state.get_epoch() - initial.get_epoch();
        const Time remaining = solution.get_duration() - elapsed;
        if (remaining <= END_TOLERANCE) { break; }

        // Where the spacecraft is in its orbit, and how fast it is moving around it
        const auto cartesian = state.in_element_set<astro::Cartesian<astro::frames::primary>>();
        const astro::Keplerian<astro::frames::primary> elements(cartesian, mu);
        const Angle argumentOfLatitude = astro::wrap_angle(elements.get_argument_of_perigee() + elements.get_true_anomaly());
        const Distance radius = cartesian.get_position().norm();
        const AngularVelocity angularRate =
            cartesian.get_position().cross(cartesian.get_velocity()).norm() / (radius * radius) * rad;
        const Time period = 2.0 * std::numbers::pi * rad / angularRate;

        // Steps end at the next antinode so the cross-track sign is constant within each step
        const Time step = snap_duration_to_date_resolution(
            state.get_epoch(),
            std::min({ settings.controlStepOrbitFraction * period, compute_time_to_next_antinode(argumentOfLatitude, angularRate), remaining })
        );

        // Thrust cross-track toward the target plane: d(inclination)/dt has the sign of cos(argument of latitude)
        const Angle midpointLatitude = argumentOfLatitude + angularRate * (step / 2.0);
        const double crossTrackSign  = turnSign * (mp_units::si::cos(midpointLatitude) >= 0.0 * one ? 1.0 : -1.0);
        const Angle yaw              = crossTrackSign * solution.compute_yaw(elapsed + step / 2.0);
        const RicDirection direction{ 0.0 * one, mp_units::si::cos(yaw), mp_units::si::sin(yaw) };

        const astro::Vehicle vehicle(
            astro::ProfiledThrustVehicle(
                spacecraft,
                astro::ThrustProfile(
                    { astro::ThrustInterval{
                        .start = state.get_epoch(), .end = state.get_epoch() + step, .acceleration = thrustAcceleration, .direction = direction } }
                )
            )
        );
        steps.push_back(EdelbaumControlStep{ .start = state.get_epoch(), .duration = step, .yaw = yaw, .direction = direction });
        state = integrator.propagate_no_storage(state, step, vehicle);
    }

    return EdelbaumTransfer(describe_transfer(initialElements, target), initial, state, solution, std::move(steps));
}

} // namespace edelbaum
} // namespace hermes
} // namespace astrea
