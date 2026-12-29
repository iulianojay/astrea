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

#include <hermes/qlaw/element_models.hpp>
#include <hermes/trajectory/Trajectory.hpp>

namespace astrea {
namespace hermes {
namespace qlaw {

/**
 * @brief One control update: a constant thrust direction (or a coast) held for one control step
 */
struct QLawControlStep {
    astro::Date start;                                       //!< When the step starts
    Time duration;                                           //!< How long the step lasts
    astro::Direction<astro::frames::dynamic::ric> direction; //!< The Q-minimizing thrust direction in the local RIC frame
    bool isThrusting;            //!< Whether thrust was on (off when effectivity was too low)
    LyapunovValue lyapunovValue; //!< Q at the start of the step
    Unitless effectivity; //!< Relative thrust effectivity at the start of the step, in [0, 1] (1 when coasting is disabled)
};

/**
 * @brief The control a Q-Law solve flew, from the initial state to the final state
 */
class QLawTransfer {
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
     * @brief Get the description of the solve
     * @return const std::string& The element set and targeted elements
     */
    const std::string& get_name() const { return _name; }

    /**
     * @brief Get the state the solve started from
     * @return const astro::State& The initial state
     */
    const astro::State& get_initial_state() const { return _initialState; }

    /**
     * @brief Get the state the solve ended at
     * @return const astro::State& The final state
     */
    const astro::State& get_final_state() const { return _finalState; }

    /**
     * @brief Get the thrust acceleration used whenever thrust was on
     * @return const Acceleration& The thrust acceleration
     */
    const Acceleration& get_thrust_acceleration() const { return _thrustAcceleration; }

    /**
     * @brief Get the control steps the solve flew
     * @return const std::vector<QLawControlStep>& The control steps, in time order
     */
    const std::vector<QLawControlStep>& get_steps() const { return _steps; }

    /**
     * @brief Check whether the solve reached the target
     * @return bool True if every targeted element reached its tolerance before the maximum duration
     */
    bool is_converged() const { return _converged; }

    /**
     * @brief Compute the time from the initial state to the final state
     *
     * @return Time The transfer duration, including coasts
     */
    Time get_duration() const;

    /**
     * @brief Compute the total time spent thrusting
     *
     * @return Time The summed duration of every step with thrust on
     */
    Time get_thrusting_time() const;

    /**
     * @brief Compute the delta-v delivered
     *
     * @return Velocity The total delta-v, thrust acceleration times thrusting time (constant mass)
     */
    Velocity get_total_delta_v() const;

    /**
     * @brief Inverse transform: one forward arc carrying the flown control as a piecewise-constant thrust profile
     *
     * The arc is ballistic when thrust was never on. Re-flying it with the integrator and spacecraft used for the solve
     * reproduces the final state.
     *
     * @return hermes::Trajectory A single-arc trajectory in the shared format, with source "qlaw"
     */
    hermes::Trajectory convert_to_trajectory() const;

  private:
    std::string _name;                   //!< A description of the solve
    astro::State _initialState;          //!< The state the solve started from
    astro::State _finalState;            //!< The state the solve ended at
    Acceleration _thrustAcceleration;    //!< The thrust acceleration used whenever thrust was on
    std::vector<QLawControlStep> _steps; //!< The control steps, in time order
    bool _converged;                     //!< Whether every targeted element reached its tolerance
};

} // namespace qlaw
} // namespace hermes
} // namespace astrea
