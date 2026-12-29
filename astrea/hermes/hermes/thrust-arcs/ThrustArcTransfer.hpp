/**
 * @file ThrustArcTransfer.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief The native result of a rule-based thrust-arc transfer and its conversion to the shared trajectory format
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

#include <hermes/trajectory/Trajectory.hpp>

namespace astrea {
namespace hermes {
namespace thrust_arcs {

/**
 * @brief One control step: thrust held at a constant direction in the local RIC frame, or a coast
 *
 * The flags record which rule-based arcs were active during the step; several can be active at once when an apse lies
 * near a node, in which case their directions are blended.
 */
struct ThrustArcControlStep {
    astro::Date start;                                       //!< When the step starts
    Time duration;                                           //!< How long the step lasts
    astro::Direction<astro::frames::dynamic::ric> direction; //!< The thrust direction in the local RIC frame (meaningless when coasting)
    bool isThrusting;                                        //!< Whether thrust was on
    bool changesApogee;  //!< Whether an arc centred on perigee was steering the apogee radius
    bool changesPerigee; //!< Whether an arc centred on apogee was steering the perigee radius
    bool changesPlane;   //!< Whether an arc centred on a node was turning the orbit plane
};

/**
 * @brief The control a thrust-arc solve flew, from the initial state to the final state
 */
class ThrustArcTransfer {
  public:
    /**
     * @brief Construct a new ThrustArcTransfer
     *
     * @param name A description of the solve
     * @param initialState The state the solve started from
     * @param finalState The state the solve ended at
     * @param thrustAcceleration The thrust acceleration used whenever thrust was on
     * @param steps The control steps, in time order
     * @param converged Whether every targeted element reached its tolerance
     */
    ThrustArcTransfer(
        std::string name,
        const astro::State& initialState,
        const astro::State& finalState,
        const Acceleration& thrustAcceleration,
        std::vector<ThrustArcControlStep> steps,
        bool converged
    );

    /**
     * @brief Get the description of the solve
     *
     * @return const std::string& The description
     */
    const std::string& get_name() const { return _name; }

    /**
     * @brief Get the state the solve started from
     *
     * @return const astro::State& The initial state
     */
    const astro::State& get_initial_state() const { return _initialState; }

    /**
     * @brief Get the state the solve ended at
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
     * @return const std::vector<ThrustArcControlStep>& The control steps, in time order
     */
    const std::vector<ThrustArcControlStep>& get_steps() const { return _steps; }

    /**
     * @brief Get whether the solve converged
     *
     * @return bool True if every targeted element reached its tolerance before the maximum duration
     */
    bool is_converged() const { return _converged; }

    /**
     * @brief Get the time from the initial state to the final state
     *
     * @return Time The duration of the transfer
     */
    Time get_duration() const;

    /**
     * @brief Get the total time spent thrusting
     *
     * @return Time The summed duration of the thrusting steps
     */
    Time get_thrusting_time() const;

    /**
     * @brief Get the delta-v delivered
     *
     * @return Velocity The thrust acceleration times the thrusting time
     */
    Velocity get_total_delta_v() const;

    /**
     * @brief Inverse transform: one forward arc carrying the flown control as a piecewise-constant thrust profile
     *
     * Coast steps leave gaps in the profile. The arc is ballistic when thrust was never on. Re-flying it with the
     * integrator and spacecraft used for the solve reproduces the final state.
     *
     * @return hermes::Trajectory The transfer in the shared trajectory format
     * @throws std::invalid_argument If the transfer has zero duration (the shared format needs a non-empty arc)
     */
    hermes::Trajectory convert_to_trajectory() const;

  private:
    std::string _name;                        //!< A description of the solve
    astro::State _initialState;               //!< The state the solve started from
    astro::State _finalState;                 //!< The state the solve ended at
    Acceleration _thrustAcceleration;         //!< The thrust acceleration used whenever thrust was on
    std::vector<ThrustArcControlStep> _steps; //!< The control steps, in time order
    bool _converged;                          //!< Whether every targeted element reached its tolerance
};

} // namespace thrust_arcs
} // namespace hermes
} // namespace astrea
