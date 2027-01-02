/**
 * @file MeanElementTarget.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Mean-element goals and their tolerance-scaled residuals
 * @date 2026-12-31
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
#include <string>
#include <vector>

#include <astro/astro.hpp>
#include <units/units.hpp>

namespace astrea {
namespace hermes {
namespace mean_elements {

/**
 * @brief Mean-element goals at the end of a transfer
 *
 * Every goal is optional; only the set ones are targeted. Elements are DSST mean equinoctial: h = e sin(omega + Omega)
 * and k = e cos(omega + Omega) express the eccentricity vector without the circular-orbit singularity. The mean
 * longitude goal is a phase: it is met modulo a full turn.
 */
struct MeanElementTarget {
    std::optional<Distance> semimajorAxis; //!< Target mean semimajor axis
    std::optional<Unitless> h;             //!< Target e sin(omega + Omega)
    std::optional<Unitless> k;             //!< Target e cos(omega + Omega)
    std::optional<Angle> inclination;      //!< Target mean inclination
    std::optional<Angle> rightAscension;   //!< Target mean right ascension of the ascending node
    std::optional<Angle> meanLongitude;    //!< Target mean longitude at the end of the transfer (modulo a turn)

    Distance semimajorAxisTolerance = 10.0 * mp_units::si::unit_symbols::m;     //!< Met when within this
    Unitless eccentricityTolerance  = 1.0e-5 * mp_units::one;                   //!< Met when h and k are within this
    Angle inclinationTolerance      = 1.0e-3 * mp_units::si::unit_symbols::deg; //!< Met when within this
    Angle rightAscensionTolerance   = 1.0e-3 * mp_units::si::unit_symbols::deg; //!< Met when within this
    Angle meanLongitudeTolerance    = 1.0e-3 * mp_units::si::unit_symbols::deg; //!< Met when within this

    /**
     * @brief Set the eccentricity goal from an eccentricity, argument of perigee and right ascension
     *
     * @param eccentricity The mean eccentricity
     * @param argumentOfPerigee The mean argument of perigee
     * @param rightAscension The mean right ascension the perigee is measured from
     */
    void set_eccentricity(const Unitless& eccentricity, const Angle& argumentOfPerigee, const Angle& rightAscension);
};

/**
 * @brief Get the inclination of DSST mean elements
 *
 * @param elements The elements
 * @return Angle The inclination, 2 atan(sqrt(p^2 + q^2))
 */
Angle compute_inclination(const astro::AveragedElements& elements);

/**
 * @brief Get the right ascension of DSST mean elements
 *
 * @param elements The elements
 * @return Angle The right ascension, atan2(p, q), in [0, 2 pi)
 */
Angle compute_right_ascension(const astro::AveragedElements& elements);

/**
 * @brief Count the goals a target sets
 *
 * @param target The target
 * @return std::size_t The number of residuals compute_goal_residuals returns
 */
std::size_t count_goals(const MeanElementTarget& target);

/**
 * @brief Compute each set goal's residual, scaled by its tolerance
 *
 * Angles are wrapped to +/- half a turn. A goal is met when its residual is within +/- 1.
 *
 * @param target The target
 * @param elements The mean elements reached
 * @return std::vector<Unitless> One residual per set goal (error / tolerance), in the order a, h, k, i, Omega, lambda
 */
std::vector<Unitless> compute_goal_residuals(const MeanElementTarget& target, const astro::AveragedElements& elements);

/**
 * @brief Describe the set goals' residuals
 *
 * @param target The target
 * @param elements The mean elements reached
 * @return std::string The unscaled error of each set goal
 */
std::string describe_goal_errors(const MeanElementTarget& target, const astro::AveragedElements& elements);

} // namespace mean_elements
} // namespace hermes
} // namespace astrea
