/**
 * @file MeanElementTransfer.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief The flown result of a mean-element targeting transfer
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

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/parameterized-direct/mean-elements/MeanElementPlanner.hpp>
#include <hermes/parameterized-direct/mean-elements/channels.hpp>
#include <hermes/trajectory/SteeringHistory.hpp>

namespace astrea {
namespace hermes {
namespace mean_elements {

/**
 * @brief Mean-element information about one flown step
 */
struct MeanElementStepDetails {
    std::optional<ThrustChannel> channel; //!< The channel a thrust arc belongs to (unset for coasts)
    std::optional<std::size_t> segment;   //!< The plan segment a thrust arc belongs to (unset for coasts)
};

using MeanElementControlStep = SteeringStep<MeanElementStepDetails>; //!< A flown step of a mean-element transfer

/**
 * @brief A flown mean-element targeting transfer: duty-cycled channel arcs
 */
class MeanElementTransfer : public SteeringHistory<MeanElementStepDetails> {
  public:
    /**
     * @brief Construct a new MeanElementTransfer
     *
     * @param name A description of the solve
     * @param initialState The departure state
     * @param finalState The state at the end of the transfer
     * @param thrustAcceleration The thrust acceleration while an arc is on
     * @param steps The flown coast and thrust steps, in time order
     * @param plan The last plan flown and its averaged prediction
     * @param startMean The mean elements measured at departure
     * @param finalMean The mean elements measured at the end
     * @param plannerIterations The planner's correction iterations in each pass
     * @param isSeeded Whether the first plan started from a seed trajectory
     * @param converged Whether the flown mean elements meet every goal
     */
    MeanElementTransfer(
        std::string name,
        const astro::State& initialState,
        const astro::State& finalState,
        const Acceleration& thrustAcceleration,
        std::vector<MeanElementControlStep> steps,
        PlanResult plan,
        astro::MeanElementSet startMean,
        astro::MeanElementSet finalMean,
        std::vector<std::size_t> plannerIterations,
        bool isSeeded,
        bool converged
    );

    /**
     * @brief Get the last plan flown
     *
     * @return const PlanResult& The plan and its averaged prediction
     */
    const PlanResult& get_plan() const { return _plan; }

    /**
     * @brief Get the mean elements measured at departure
     *
     * @return const astro::MeanElementSet& The starting mean elements
     */
    const astro::MeanElementSet& get_start_mean() const { return _startMean; }

    /**
     * @brief Get the mean elements measured at the end
     *
     * @return const astro::MeanElementSet& The final mean elements
     */
    const astro::MeanElementSet& get_final_mean() const { return _finalMean; }

    /**
     * @brief Get the number of fly-measure-correct passes used
     *
     * @return std::size_t The passes
     */
    std::size_t get_correction_passes() const { return _plannerIterations.size(); }

    /**
     * @brief Get the planner's correction iterations in each fly-measure-correct pass
     *
     * @return const std::vector<std::size_t>& The iterations, one per pass
     */
    const std::vector<std::size_t>& get_planner_iterations() const { return _plannerIterations; }

    /**
     * @brief Check whether the first plan started from a seed trajectory
     *
     * @return true If it was seeded
     */
    bool is_seeded() const { return _isSeeded; }

    /**
     * @brief Check whether the flown mean elements meet every goal
     *
     * @return true If every goal is within tolerance
     */
    bool is_converged() const { return _converged; }

  private:
    PlanResult _plan;                            //!< The last plan flown
    astro::MeanElementSet _startMean;            //!< The mean elements measured at departure
    astro::MeanElementSet _finalMean;            //!< The mean elements measured at the end
    std::vector<std::size_t> _plannerIterations; //!< The planner's iterations in each pass
    bool _isSeeded;                              //!< Whether the first plan started from a seed
    bool _converged;                             //!< Whether the flown result meets every goal
};

} // namespace mean_elements
} // namespace hermes
} // namespace astrea
