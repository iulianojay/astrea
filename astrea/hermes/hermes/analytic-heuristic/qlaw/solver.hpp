/**
 * @file solver.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Q-Law Lyapunov feedback control for low-thrust orbit transfers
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

#include <hermes/analytic-heuristic/qlaw/QLawTransfer.hpp>
#include <hermes/analytic-heuristic/qlaw/element_models.hpp>

namespace astrea {
namespace hermes {
namespace qlaw {

/**
 * @brief Settings shared by both Q-Law solvers
 */
struct QLawSettings {
    Unitless controlStepOrbitFraction = 1.0 / 60.0 * mp_units::one; //!< Control update interval, as a fraction of the osculating period
    Unitless effectivityThreshold = 0.0 * mp_units::one; //!< Coast when relative effectivity is below this (0: always thrust)
    Time maxDuration = 365.0 * mp_units::non_si::day;                      //!< Stop (unconverged) after this long
    Distance minPeriapsisRadius = 6578.0 * mp_units::si::unit_symbols::km; //!< Periapsis the penalty term keeps clear of
    Unitless periapsisPenaltyWeight = 1.0 * mp_units::one;                 //!< Weight of the periapsis penalty in Q
    Unitless periapsisPenaltySharpness = 100.0 * mp_units::one; //!< How sharply the periapsis penalty rises below the minimum
    Velocity derivativeVelocityStep = 1.0e-2 * mp_units::si::unit_symbols::m /
                                      mp_units::si::unit_symbols::s; //!< Delta-v step of the central difference for dQ/d(delta-v)
    std::size_t fastAngleSamples = 72; //!< Samples around the orbit for maximum rates and effectivity
};

/**
 * @brief Fly a low-thrust transfer to classical-element targets with Q-Law
 *
 * Q = (1 + W_p P) sum_oe W_oe S_oe ((oe - oe_T) / oe_dot_max)^2, where oe_dot_max is the largest rate of change of the
 * element over every thrust direction and orbit position (found by sampling the orbit), S scales the semimajor-axis
 * term (Petropoulos) and P penalises periapsis below the minimum. Every control step the thrust direction that
 * decreases Q fastest, -B^T grad(Q), is held constant in the local RIC frame for one step; thrust is off when the
 * relative effectivity is below the threshold. The change of Q per unit delta-v in each RIC direction is a central
 * difference that moves only the targeted elements.
 *
 * @param initial The initial state
 * @param target The targeted elements, weights and tolerances
 * @param thrustAcceleration The constant thrust acceleration (constant mass)
 * @param integrator The integrator used to fly each control step
 * @param spacecraft The spacecraft flown (its own perturbation properties apply)
 * @param settings Solver settings
 * @param mu The gravitational parameter of the central body
 * @return QLawTransfer The flown control and whether it converged before maxDuration
 * @throws std::invalid_argument If nothing is targeted or the thrust acceleration is not positive
 * @throws std::runtime_error If the control becomes non-finite during the solve
 */
QLawTransfer solve_classical_qlaw_transfer(
    const astro::State& initial,
    const ClassicalQLawTarget& target,
    const Acceleration& thrustAcceleration,
    astro::Integrator& integrator,
    const astro::Spacecraft& spacecraft,
    const QLawSettings& settings = {},
    const GravParam& mu          = astro::get_mu<astro::frames::primary.origin>()
);

/**
 * @brief Fly a low-thrust transfer to modified-equinoctial targets with Q-Law
 *
 * As solve_classical_qlaw_transfer, built on the singularity-free modified equinoctial elements (p, f, g, h, k) with
 * the true longitude as the fast angle; the scaling term applies to the semi-latus rectum.
 *
 * @param initial The initial state
 * @param target The targeted elements, weights and tolerances; every element with a non-zero weight is targeted
 * @param thrustAcceleration The constant thrust acceleration (constant mass)
 * @param integrator The integrator used to fly each control step
 * @param spacecraft The spacecraft flown (its own perturbation properties apply)
 * @param settings Solver settings
 * @param mu The gravitational parameter of the central body
 * @return QLawTransfer The flown control and whether it converged before maxDuration
 * @throws std::invalid_argument If every weight is zero or the thrust acceleration is not positive
 * @throws std::runtime_error If the control becomes non-finite during the solve
 */
QLawTransfer solve_equinoctial_qlaw_transfer(
    const astro::State& initial,
    const EquinoctialQLawTarget& target,
    const Acceleration& thrustAcceleration,
    astro::Integrator& integrator,
    const astro::Spacecraft& spacecraft,
    const QLawSettings& settings = {},
    const GravParam& mu          = astro::get_mu<astro::frames::primary.origin>()
);

} // namespace qlaw
} // namespace hermes
} // namespace astrea
