/**
 * @file solver.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Fly Edelbaum's low-thrust circle-to-circle transfer with a numerical integrator
 * @date 2026-12-29
 *
 * @copyright Copyright (c) 2026 Jay Iuliano
 *
 * The GNU Lesser General Public License (LGPL)
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 *
 */
#pragma once

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/analytic-heuristic/edelbaum/EdelbaumTransfer.hpp>

namespace astrea {
namespace hermes {
namespace edelbaum {

/**
 * @brief The circular orbit an Edelbaum transfer targets; the node line of the initial orbit is kept
 */
struct EdelbaumTarget {
    Distance radius;   //!< The radius of the final circular orbit
    Angle inclination; //!< The inclination of the final circular orbit
};

/**
 * @brief Settings for flying an Edelbaum transfer
 */
struct EdelbaumSettings {
    Unitless controlStepOrbitFraction = 1.0 / 36.0 * mp_units::one; //!< Longest control step, as a fraction of the osculating period
    Unitless maxInitialEccentricity = 0.01 * mp_units::one; //!< Edelbaum assumes circular orbits; more eccentric starts are rejected
};

/**
 * @brief Fly Edelbaum's yaw schedule from a near-circular orbit to a circular target with a numerical integrator
 *
 * The analytic solution gives the yaw angle out of the orbit plane against time. Each control step holds the thrust at
 * the yaw angle of the step's midpoint, in the local RIC frame: cos(yaw) in-track and sin(yaw) cross-track. The
 * cross-track sign flips at the antinodes (argument of latitude 90 and 270 deg, found from the current state), so every
 * half revolution turns the plane toward the target inclination. Steps never cross an antinode. Thrust is on for the
 * analytic duration, so the delta-v equals Edelbaum's; how closely the final orbit matches the target shows how well
 * Edelbaum's orbit-averaged assumptions hold for the given thrust level.
 *
 * @param initial The initial state, on a near-circular orbit
 * @param target The final circular radius and inclination
 * @param thrustAcceleration The constant thrust acceleration (constant mass)
 * @param integrator The integrator used to fly each control step
 * @param spacecraft The spacecraft flown (its own perturbation properties apply)
 * @param settings Settings for the control steps and the circularity check
 * @param mu The gravitational parameter of the central body
 * @return EdelbaumTransfer The flown control, final state and analytic solution
 * @throws std::invalid_argument If the initial orbit is more eccentric than settings.maxInitialEccentricity, the target
 * radius or thrust acceleration is not positive, or the control step fraction is not positive
 */
EdelbaumTransfer solve_edelbaum_transfer(
    const astro::State& initial,
    const EdelbaumTarget& target,
    const Acceleration& thrustAcceleration,
    astro::Integrator& integrator,
    const astro::Spacecraft& spacecraft,
    const EdelbaumSettings& settings = {},
    const GravParam& mu              = astro::get_mu<astro::frames::primary.origin>()
);

} // namespace edelbaum
} // namespace hermes
} // namespace astrea
