/**
 * @file EdelbaumTransfer.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief The native result of an Edelbaum low-thrust transfer and its conversion to the shared trajectory format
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

#include <hermes/analytic-heuristic/edelbaum/analytic.hpp>
#include <hermes/trajectory/SteeringHistory.hpp>

namespace astrea {
namespace hermes {
namespace edelbaum {

/**
 * @brief What an Edelbaum solve records with each control step
 */
struct EdelbaumStepDetails {
    Angle yaw; //!< The signed yaw angle out of the orbit plane, from the velocity direction
};

/**
 * @brief One control step: thrust at the analytic yaw angle of the step's midpoint (thrust is always on)
 */
using EdelbaumControlStep = SteeringStep<EdelbaumStepDetails>;

/**
 * @brief The control an Edelbaum solve flew, from the initial state to the final state, with the analytic prediction
 */
class EdelbaumTransfer : public SteeringHistory<EdelbaumStepDetails> {
  public:
    /**
     * @brief Construct a new EdelbaumTransfer
     *
     * @param name A description of the transfer
     * @param initialState The state the transfer started from
     * @param finalState The state the transfer ended at
     * @param solution The analytic solution whose yaw schedule was flown
     * @param steps The control steps, in time order
     */
    EdelbaumTransfer(
        std::string name,
        const astro::State& initialState,
        const astro::State& finalState,
        const EdelbaumSolution& solution,
        std::vector<EdelbaumControlStep> steps
    );

    /**
     * @brief Get the analytic solution whose yaw schedule was flown
     *
     * @return const EdelbaumSolution& The analytic solution
     */
    const EdelbaumSolution& get_solution() const { return _solution; }

  private:
    EdelbaumSolution _solution; //!< The analytic solution whose yaw schedule was flown
};

} // namespace edelbaum
} // namespace hermes
} // namespace astrea
