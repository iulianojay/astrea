/**
 * @file SteeringHistory.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief The control history shared by every continuous-thrust solver: constant-direction thrust or coast steps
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

#include <string>
#include <utility>
#include <vector>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/trajectory/Trajectory.hpp>

namespace astrea {
namespace hermes {

/**
 * @brief One control step: thrust held at a constant direction in the local RIC frame, or a coast
 *
 * @tparam StepDetails Solver-specific information recorded with each step (e.g. the Q-Law value or the Edelbaum yaw)
 */
template <class StepDetails>
struct SteeringStep {
    astro::Date start;                                       //!< When the step starts
    Time duration;                                           //!< How long the step lasts
    astro::Direction<astro::frames::dynamic::ric> direction; //!< The thrust direction in the local RIC frame (meaningless when coasting)
    bool isThrusting;                                        //!< Whether thrust was on
    StepDetails details;                                     //!< Solver-specific information about the step
};

/**
 * @brief Build the shared trajectory for a steering history: one forward arc with its thrust intervals
 *
 * @param name A description of the solve, stored in the metadata
 * @param source The solver that produced the history, stored in the metadata
 * @param initialState The state the history starts from
 * @param finalState The state the history ends at
 * @param intervals The thrusting steps as thrust intervals, in time order; empty makes a ballistic arc
 * @return hermes::Trajectory The history in the shared trajectory format
 * @throws std::invalid_argument If the history has zero duration (the shared format needs a non-empty arc)
 */
hermes::Trajectory build_steering_trajectory(
    const std::string& name,
    const std::string& source,
    const astro::State& initialState,
    const astro::State& finalState,
    std::vector<astro::ThrustInterval> intervals
);

/**
 * @brief The control a continuous-thrust solver flew: constant thrust acceleration, steered step by step
 *
 * Shared by every continuous-thrust solver's native result, which adds its own solver-specific results on top.
 *
 * @tparam StepDetails Solver-specific information recorded with each step
 */
template <class StepDetails>
class SteeringHistory {
  public:
    using Step = SteeringStep<StepDetails>; //!< The step type of this history

    /**
     * @brief Construct a new SteeringHistory
     *
     * @param name A description of the solve
     * @param source The solver that produced the history (stored in the shared trajectory's metadata)
     * @param initialState The state the history starts from
     * @param finalState The state the history ends at
     * @param thrustAcceleration The thrust acceleration used whenever thrust was on
     * @param steps The control steps, in time order
     */
    SteeringHistory(
        std::string name,
        std::string source,
        const astro::State& initialState,
        const astro::State& finalState,
        const Acceleration& thrustAcceleration,
        std::vector<Step> steps
    ) :
        _name(std::move(name)),
        _source(std::move(source)),
        _initialState(initialState),
        _finalState(finalState),
        _thrustAcceleration(thrustAcceleration),
        _steps(std::move(steps))
    {
    }

    /**
     * @brief Get the description of the solve
     *
     * @return const std::string& The description
     */
    const std::string& get_name() const { return _name; }

    /**
     * @brief Get the state the history starts from
     *
     * @return const astro::State& The initial state
     */
    const astro::State& get_initial_state() const { return _initialState; }

    /**
     * @brief Get the state the history ends at
     *
     * @return const astro::State& The final state
     */
    const astro::State& get_final_state() const { return _finalState; }

    /**
     * @brief Get the thrust acceleration
     *
     * @return const Acceleration& The thrust acceleration used whenever thrust was on
     */
    const Acceleration& get_thrust_acceleration() const { return _thrustAcceleration; }

    /**
     * @brief Get the control steps
     *
     * @return const std::vector<Step>& The control steps, in time order
     */
    const std::vector<Step>& get_steps() const { return _steps; }

    /**
     * @brief Get the time from the initial state to the final state
     *
     * @return Time The duration of the history
     */
    Time get_duration() const { return _finalState.get_epoch() - _initialState.get_epoch(); }

    /**
     * @brief Get the total time spent thrusting
     *
     * @return Time The summed duration of the thrusting steps
     */
    Time get_thrusting_time() const
    {
        Time total = Time::zero();
        for (const Step& step : _steps) {
            if (step.isThrusting) { total += step.duration; }
        }
        return total;
    }

    /**
     * @brief Get the delta-v delivered
     *
     * @return Velocity The thrust acceleration times the thrusting time
     */
    Velocity get_total_delta_v() const { return _thrustAcceleration * get_thrusting_time(); }

    /**
     * @brief Inverse transform: one forward arc carrying the flown control as a piecewise-constant thrust profile
     *
     * Coast steps leave gaps in the profile. The arc is ballistic when thrust was never on. Re-flying it with the
     * integrator and spacecraft used for the solve reproduces the final state.
     *
     * @return hermes::Trajectory The history in the shared trajectory format
     * @throws std::invalid_argument If the history has zero duration (the shared format needs a non-empty arc)
     */
    hermes::Trajectory convert_to_trajectory() const
    {
        std::vector<astro::ThrustInterval> intervals;
        for (const Step& step : _steps) {
            if (!step.isThrusting) { continue; }
            intervals.push_back(
                astro::ThrustInterval{
                    .start = step.start, .end = step.start + step.duration, .acceleration = _thrustAcceleration, .direction = step.direction }
            );
        }
        return build_steering_trajectory(_name, _source, _initialState, _finalState, std::move(intervals));
    }

  private:
    std::string _name;                //!< A description of the solve
    std::string _source;              //!< The solver that produced the history
    astro::State _initialState;       //!< The state the history starts from
    astro::State _finalState;         //!< The state the history ends at
    Acceleration _thrustAcceleration; //!< The thrust acceleration used whenever thrust was on
    std::vector<Step> _steps;         //!< The control steps, in time order
};

} // namespace hermes
} // namespace astrea
