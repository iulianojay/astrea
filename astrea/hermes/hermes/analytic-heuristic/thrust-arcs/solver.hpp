/**
 * @file solver.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Rule-based low-thrust transfers built from continuous thrust arcs centred on the apses and nodes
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

#include <optional>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/analytic-heuristic/thrust-arcs/ThrustArcTransfer.hpp>

namespace astrea {
namespace hermes {
namespace thrust_arcs {

/**
 * @brief Targeted elements and tolerances. Unset elements are not targeted.
 *
 * The semimajor axis and eccentricity are reached through the apogee and perigee radii they imply, so targeting one of
 * them without the other keeps the other at its current value. Right ascension is ignored for equatorial targets.
 */
struct ThrustArcTarget {
    std::optional<Distance> semimajorAxis; //!< Target semimajor axis
    std::optional<Unitless> eccentricity;  //!< Target eccentricity
    std::optional<Angle> inclination;      //!< Target inclination
    std::optional<Angle> rightAscension;   //!< Target right ascension of the ascending node

    Distance semimajorAxisTolerance = 10.0 * mp_units::si::unit_symbols::km;  //!< Converged when within this
    Unitless eccentricityTolerance  = 1.0e-3 * mp_units::one;                 //!< Converged when within this
    Angle inclinationTolerance      = 0.05 * mp_units::si::unit_symbols::deg; //!< Converged when within this
    Angle rightAscensionTolerance   = 0.05 * mp_units::si::unit_symbols::deg; //!< Converged when within this
};

/**
 * @brief Settings for the thrust-arc solver
 */
struct ThrustArcSettings {
    Angle arcHalfWidth = 30.0 * mp_units::si::unit_symbols::deg; //!< Thrust within this angle either side of an apse or node
    Unitless controlStepOrbitFraction = 1.0 / 72.0 * mp_units::one; //!< Longest thrust step, as a fraction of the osculating period
    Time maxDuration = 365.0 * mp_units::non_si::day;               //!< Stop (unconverged) after this long
};

/**
 * @brief Fly a rule-based low-thrust transfer made of thrust arcs centred on the apses and nodes
 *
 * The continuous-thrust counterpart of the impulsive planner's rules. Every control step re-reads the osculating
 * elements and fires whichever arcs the spacecraft is inside:
 *  - Around perigee, steer the apogee radius toward the target.
 *  - Around apogee, steer the perigee radius toward the target.
 *  - Around either node of the line where the current and target planes intersect, turn the orbit normal toward the
 *    target normal.
 *
 * Within an arc the thrust follows the locally optimal direction from Gauss's equations: the radial/in-track gradient
 * of the apse radius for the shape arcs, and the orbit normal (signed toward the target plane) for the plane arcs. When
 * arcs overlap, their directions are blended, weighted by the delta-v each still needs. Thrust steps are capped by that
 * remaining delta-v so the last arcs shrink instead of overshooting, and end exactly at arc exits. Outside every arc
 * the spacecraft coasts straight to the next arc entry (found from Kepler's equation) in a single step.
 *
 * @param initial The initial state
 * @param target The targeted elements and tolerances
 * @param thrustAcceleration The constant thrust acceleration (constant mass)
 * @param integrator The integrator used to fly each control step
 * @param spacecraft The spacecraft flown (its own perturbation properties apply)
 * @param settings Arc width, control step and duration settings
 * @param mu The gravitational parameter of the central body
 * @return ThrustArcTransfer The flown control and whether it converged before settings.maxDuration
 * @throws std::invalid_argument If nothing is targeted, the thrust acceleration, arc half-width or control step
 * fraction is not positive, the arc half-width exceeds 90 deg, or the targeted shape has a non-positive perigee radius
 */
ThrustArcTransfer solve_thrust_arc_transfer(
    const astro::State& initial,
    const ThrustArcTarget& target,
    const Acceleration& thrustAcceleration,
    astro::Integrator& integrator,
    const astro::Spacecraft& spacecraft,
    const ThrustArcSettings& settings = {},
    const GravParam& mu               = astro::get_mu<astro::frames::primary.origin>()
);

} // namespace thrust_arcs
} // namespace hermes
} // namespace astrea
