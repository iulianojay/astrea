/**
 * @file QLawTransfer.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief The native result of a Q-Law solve: the control it flew and whether it reached the target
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

#include <string>
#include <vector>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/analytic-heuristic/qlaw/element_models.hpp>
#include <hermes/trajectory/SteeringHistory.hpp>

namespace astrea {
namespace hermes {
namespace qlaw {

/**
 * @brief What a Q-Law solve records with each control step
 */
struct QLawStepDetails {
    LyapunovValue lyapunovValue; //!< Q at the start of the step
    Unitless effectivity; //!< Relative thrust effectivity at the start of the step, in [0, 1] (1 when coasting is disabled)
};

/**
 * @brief One control update: the Q-minimizing thrust direction (or a coast when effectivity was too low)
 */
using QLawControlStep = SteeringStep<QLawStepDetails>;

/**
 * @brief The control a Q-Law solve flew, from the initial state to the final state
 */
class QLawTransfer : public SteeringHistory<QLawStepDetails> {
  public:
    /**
     * @brief Construct a new QLawTransfer
     *
     * @param name A description of the solve (element set and targeted elements)
     * @param initialState The state the solve started from
     * @param finalState The state the solve ended at
     * @param thrustAcceleration The thrust acceleration used whenever thrust was on
     * @param steps The control steps, in time order
     * @param converged Whether every targeted element reached its tolerance
     */
    QLawTransfer(
        std::string name,
        const astro::State& initialState,
        const astro::State& finalState,
        const Acceleration& thrustAcceleration,
        std::vector<QLawControlStep> steps,
        bool converged
    );

    /**
     * @brief Get whether the solve converged
     *
     * @return bool True if every targeted element reached its tolerance before the maximum duration
     */
    bool is_converged() const { return _converged; }

  private:
    bool _converged; //!< Whether every targeted element reached its tolerance
};

} // namespace qlaw
} // namespace hermes
} // namespace astrea
