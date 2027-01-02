/**
 * @file MeanElementPlanner.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Plans channel duties that take mean elements to a target, with averaged dynamics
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
#include <vector>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/parameterized-direct/mean-elements/ChannelDynamics.hpp>
#include <hermes/parameterized-direct/mean-elements/MeanElementTarget.hpp>
#include <hermes/parameterized-direct/mean-elements/channels.hpp>

namespace astrea {
namespace hermes {
namespace mean_elements {

/**
 * @brief Channel duties over a sequence of fixed-duration segments
 */
struct DutyPlan {
    std::vector<Time> segmentDurations; //!< The duration of each segment
    std::vector<ChannelDuties> duties;  //!< The signed channel duties of each segment

    /**
     * @brief Get the total duration
     *
     * @return Time The sum of the segment durations
     */
    Time get_total_duration() const;
};

/**
 * @brief Settings of the mean-element planner
 */
struct PlannerSettings {
    std::vector<Time> segmentDurations; //!< The fixed duration of each segment
    std::vector<ThrustChannel> channels{ ALL_CHANNELS.begin(), ALL_CHANNELS.end() }; //!< The channels the planner may use
    Angle arcHalfWidth = 30.0 * mp_units::si::unit_symbols::deg; //!< The half-width of every channel arc
    Unitless maxDuty   = 1.0 * mp_units::one; //!< The largest share of a segment's orbits spent thrusting
    astro::ForceModel forces;                 //!< The natural forces the averaged dynamics include
    std::size_t quadraturePoints = 32;        //!< Averaging quadrature points per orbit
    std::size_t maxIterations    = 30;        //!< Correction iterations before giving up
    Unitless costWeight = 1.0e-6 * mp_units::one; //!< Weight of the delta-v proxy against the tolerance-scaled goal residuals
    Unitless dutyStep = 1.0e-3 * mp_units::one;          //!< Finite-difference step of the duty sensitivities
    Unitless settledDutyChange = 1.0e-4 * mp_units::one; //!< Stop once the goals are met and no duty moves more than this
};

/**
 * @brief The outcome of planning
 */
struct PlanResult {
    DutyPlan plan;                              //!< The planned duties
    astro::MeanElementHistory predictedHistory; //!< The mean elements the averaged dynamics predict over the transfer
    astro::MeanElementSet predictedFinal;       //!< The mean elements the averaged dynamics predict at the end
    std::vector<Unitless> residuals;            //!< The tolerance-scaled goal residuals at the end
    bool isConverged;                           //!< Whether every residual is within its tolerance
    std::size_t iterations;                     //!< The correction iterations used
    Velocity deltaV;                            //!< The planned delta-v
};

/**
 * @brief Plans channel duties that take mean elements to a target
 *
 * The decisions are the signed duties of the enabled channels in each fixed-duration segment, bounded by the maximum
 * duty and (per segment) by sum |d| <= maxDuty, since channels share one thruster by taking turns over orbits. Each
 * iteration propagates the plan with averaged dynamics, differentiates the tolerance-scaled goal residuals by finite
 * differences, and takes a bounded, damped Gauss-Newton step that also penalises the squared duties weighted by segment
 * duration (a delta-v proxy that prefers spreading thrust out). Damping grows when a step does not reduce the cost.
 * Iteration continues past meeting the goals until the duties settle, so the plan does not depend on the initial duties
 * beyond which local minimum they lead to.
 */
class MeanElementPlanner {
  public:
    /**
     * @brief Construct a new MeanElementPlanner
     *
     * @param start The mean elements at the start of the transfer
     * @param target The goals at the end of the transfer
     * @param spacecraft The spacecraft (its drag and radiation properties)
     * @param thrustAcceleration The thrust acceleration while an arc is on
     * @param settings The segments, channels and solver settings
     * @throws std::invalid_argument If there are no segments, channels or goals, or an arc or duty setting is out of range
     */
    MeanElementPlanner(
        const astro::MeanElementSet& start,
        const MeanElementTarget& target,
        const astro::Spacecraft& spacecraft,
        const Acceleration& thrustAcceleration,
        const PlannerSettings& settings
    );

    /**
     * @brief Propagate a plan with the averaged dynamics
     *
     * @param plan The duties
     * @return astro::MeanElementHistory The mean elements at every step of every segment
     */
    astro::MeanElementHistory propagate(const DutyPlan& plan) const;

    /**
     * @brief Compute a plan's delta-v
     *
     * @param plan The duties
     * @return Velocity thrustAcceleration x thrust fraction x sum over segments of duration x sum |d|
     */
    Velocity compute_delta_v(const DutyPlan& plan) const;

    /**
     * @brief Plan duties that meet the target
     *
     * @param initial The duties to start from (zero duties if unset)
     * @return PlanResult The planned duties and their predicted outcome
     */
    PlanResult plan(const std::optional<DutyPlan>& initial = std::nullopt) const;

    /**
     * @brief Get the starting mean elements
     *
     * @return const astro::MeanElementSet& The start
     */
    const astro::MeanElementSet& get_start() const { return _start; }

    /**
     * @brief Get the target
     *
     * @return const MeanElementTarget& The goals
     */
    const MeanElementTarget& get_target() const { return _target; }

  private:
    astro::MeanElementSet _start;     //!< The mean elements at the start
    MeanElementTarget _target;        //!< The goals
    astro::Spacecraft _spacecraft;    //!< The spacecraft
    Acceleration _thrustAcceleration; //!< The thrust acceleration while an arc is on
    PlannerSettings _settings;        //!< The planner settings
    ChannelDynamics _dynamics;        //!< The averaged channel dynamics (duties set per segment)

    /**
     * @brief Flatten a plan into the decision vector (enabled channels, segment by segment)
     *
     * @param plan The duties
     * @return std::vector<Unitless> The decisions
     */
    std::vector<Unitless> flatten(const DutyPlan& plan) const;

    /**
     * @brief Build a plan from the decision vector
     *
     * @param decisions The decisions
     * @return DutyPlan The duties
     */
    DutyPlan unflatten(const std::vector<Unitless>& decisions) const;

    /**
     * @brief Propagate the decisions to the end and compute the goal residuals
     *
     * @param decisions The decisions
     * @return std::vector<Unitless> The tolerance-scaled residuals
     */
    std::vector<Unitless> compute_residuals(const std::vector<Unitless>& decisions) const;

    /**
     * @brief Scale each segment's duties down so their magnitudes sum to at most the maximum duty
     *
     * @param decisions The decisions to limit
     */
    void limit_segment_budgets(std::vector<Unitless>& decisions) const;
};

} // namespace mean_elements
} // namespace hermes
} // namespace astrea
