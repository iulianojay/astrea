/**
 * @file MeanElementSolver.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Mean-element targeting with duty-cycled thrust channels, as a TransferSolver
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

#include <hermes/parameterized-direct/mean-elements/MeanElementTarget.hpp>
#include <hermes/parameterized-direct/mean-elements/MeanElementTransfer.hpp>
#include <hermes/parameterized-direct/mean-elements/channels.hpp>
#include <hermes/transfer/TransferSolver.hpp>

namespace astrea {
namespace hermes {
namespace mean_elements {

/**
 * @brief Planning, scheduling and correction settings of the mean-element solver
 */
struct MeanElementSettings {
    std::optional<Time> transferDuration; //!< The transfer duration (unset: the problem's maximum duration)
    std::size_t segmentCount = 4;         //!< Equal-duration segments, each with its own channel duties
    std::vector<ThrustChannel> channels{ ALL_CHANNELS.begin(), ALL_CHANNELS.end() }; //!< The channels the plan may use
    Angle arcHalfWidth = 30.0 * mp_units::si::unit_symbols::deg; //!< The half-width of every channel arc
    Unitless maxDuty   = 1.0 * mp_units::one; //!< The largest share of a segment's orbits spent thrusting
    astro::ForceModel forces; //!< The natural forces of the averaged planning model (match the flown dynamics)
    std::size_t quadraturePoints     = 32; //!< Averaging quadrature points per orbit
    std::size_t plannerIterations    = 30; //!< Correction iterations of each plan
    std::size_t correctionPasses     = 3;  //!< Fly-measure-correct passes before giving up
    std::size_t averagingRevolutions = 1;  //!< Revolutions averaged when measuring flown mean elements
};

/**
 * @brief Targets mean elements with duty-cycled thrust channels
 *
 * Plans with averaged dynamics and corrects against the caller's own dynamics:
 *   1. measure the departure's mean elements by averaging its trajectory (astro::compute_mean_element_set);
 *   2. plan channel duties over equal segments that meet the target with the averaged model (MeanElementPlanner);
 *   3. assign orbits to channels, time their arcs, and fly them with the caller's integrator;
 *   4. measure the flown mean elements and, if a goal is missed, shift the planning target by the miss and re-plan from
 *      the last duties, so model errors are removed by shooting on the flown result.
 *
 * A seed (for example a Layer 1 solution) is re-expressed as the first plan's duties (estimate_seed_duties), which
 * usually saves planner iterations. Reads the problem's thrust acceleration and maximum duration.
 */
class MeanElementSolver {
  public:
    using Target = MeanElementTarget; //!< The mean-element goals

    /**
     * @brief Construct a new MeanElementSolver
     *
     * @param target The mean-element goals
     * @param settings Planning, scheduling and correction settings
     */
    explicit MeanElementSolver(const Target& target, const MeanElementSettings& settings = {});

    /**
     * @brief Get the name of the solver
     *
     * @return std::string "Mean-element targeting"
     */
    std::string get_name() const { return "Mean-element targeting"; }

    /**
     * @brief Get what the solver needs and can do
     *
     * @return SolverCapabilities Continuous thrust, layer 2, accepts a seed
     */
    SolverCapabilities get_capabilities() const
    {
        return { .thrustModel = ThrustModel::CONTINUOUS, .layer = FidelityLayer::PARAMETERIZED_DIRECT, .acceptsSeed = true };
    }

    /**
     * @brief Check that the problem and settings can be solved
     *
     * @param problem The transfer problem
     * @return ValidationReport Issues with the problem's thrust and duration, the target and the settings
     */
    ValidationReport validate(const TransferProblem& problem) const;

    /**
     * @brief Plan, fly and correct the transfer
     *
     * @param problem The transfer problem
     * @param dynamics The integrator and spacecraft flown
     * @param seed An optional trajectory whose thrust is re-expressed as the first plan's duties
     * @return TransferSolution The flown transfer
     */
    TransferSolution
        solve(const TransferProblem& problem, const DynamicsContext& dynamics, const std::optional<TransferSeed>& seed) const;

    /**
     * @brief Get the target
     *
     * @return const Target& The mean-element goals
     */
    const Target& get_target() const { return _target; }

    /**
     * @brief Get the settings
     *
     * @return const MeanElementSettings& The planning, scheduling and correction settings
     */
    const MeanElementSettings& get_settings() const { return _settings; }

  private:
    Target _target;                //!< The mean-element goals
    MeanElementSettings _settings; //!< Planning, scheduling and correction settings
};

} // namespace mean_elements
} // namespace hermes
} // namespace astrea
