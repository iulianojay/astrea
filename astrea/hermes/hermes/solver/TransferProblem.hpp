/**
 * @file TransferProblem.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief The inputs every transfer solver shares: departure, propulsion, limits and dynamics
 * @date 2026-12-30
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

namespace astrea {
namespace hermes {

/**
 * @brief What the spacecraft can do: continuous thrust, impulses, or both
 *
 * Each solver reads only what its thrust model needs; validation reports a missing value.
 */
struct PropulsionModel {
    std::optional<Acceleration> thrustAcceleration; //!< Constant continuous-thrust acceleration (constant mass)
    std::optional<Velocity> maxImpulseDeltaV;       //!< Largest delta-v any single impulse may deliver
};

/**
 * @brief Limits every solution must respect
 */
struct TransferLimits {
    Time maxDuration            = 365.0 * mp_units::non_si::day;           //!< The longest acceptable transfer
    Distance minPeriapsisRadius = 6578.0 * mp_units::si::unit_symbols::km; //!< The lowest acceptable periapsis radius
};

/**
 * @brief The inputs shared by every transfer solver
 *
 * Where the transfer goes is not part of the problem: each solver defines its own target type (a classical-element
 * target for Q-Law, a circular radius and inclination for Edelbaum, Keplerian elements for the impulsive planner, ...)
 * and is constructed with it.
 */
struct TransferProblem {
    astro::State departure;                                        //!< The state the transfer starts from
    PropulsionModel propulsion;                                    //!< What the spacecraft can do
    TransferLimits limits;                                         //!< Limits every solution must respect
    GravParam mu = astro::get_mu<astro::frames::primary.origin>(); //!< The gravitational parameter of the central body
};

/**
 * @brief The dynamics solutions are flown and checked with
 */
struct DynamicsContext {
    astro::Integrator& integrator; //!< The integrator (and equations of motion) used to fly and re-fly trajectories
    astro::Spacecraft spacecraft;  //!< The spacecraft flown; its own perturbation properties apply
};

} // namespace hermes
} // namespace astrea
