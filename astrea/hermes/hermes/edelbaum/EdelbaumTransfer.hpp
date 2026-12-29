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

#include <hermes/edelbaum/analytic.hpp>
#include <hermes/trajectory/Trajectory.hpp>

namespace astrea {
namespace hermes {
namespace edelbaum {

/**
 * @brief One control step: the thrust held at a constant direction in the local RIC frame
 */
struct EdelbaumControlStep {
    astro::Date start; //!< When the step starts
    Time duration;     //!< How long the step lasts
    Angle yaw;         //!< The signed yaw angle out of the orbit plane, from the velocity direction
    astro::Direction<astro::frames::dynamic::ric> direction; //!< The thrust direction in the local RIC frame
};

/**
 * @brief The control an Edelbaum solve flew, from the initial state to the final state, with the analytic prediction
 */
class EdelbaumTransfer {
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
     * @brief Get the description of the transfer
     *
     * @return const std::string& The description
     */
    const std::string& get_name() const { return _name; }

    /**
     * @brief Get the state the transfer started from
     *
     * @return const astro::State& The initial state
     */
    const astro::State& get_initial_state() const { return _initialState; }

    /**
     * @brief Get the state the transfer ended at
     *
     * @return const astro::State& The final state, as flown by the integrator
     */
    const astro::State& get_final_state() const { return _finalState; }

    /**
     * @brief Get the analytic solution whose yaw schedule was flown
     *
     * @return const EdelbaumSolution& The analytic solution
     */
    const EdelbaumSolution& get_solution() const { return _solution; }

    /**
     * @brief Get the control steps
     *
     * @return const std::vector<EdelbaumControlStep>& The control steps, in time order
     */
    const std::vector<EdelbaumControlStep>& get_steps() const { return _steps; }

    /**
     * @brief Get the time from the initial state to the final state
     *
     * @return Time The duration of the transfer
     */
    Time get_duration() const;

    /**
     * @brief Get the delta-v delivered
     *
     * @return Velocity The thrust acceleration times the duration (thrust is on throughout)
     */
    Velocity get_total_delta_v() const;

    /**
     * @brief Inverse transform: one forward arc carrying the flown control as a piecewise-constant thrust profile
     *
     * The arc is ballistic when the transfer has no steps. Re-flying it with the integrator and spacecraft used for the
     * solve reproduces the final state.
     *
     * @return hermes::Trajectory The transfer in the shared trajectory format
     * @throws std::invalid_argument If the transfer has zero duration (the shared format needs a non-empty arc)
     */
    hermes::Trajectory convert_to_trajectory() const;

  private:
    std::string _name;                       //!< A description of the transfer
    astro::State _initialState;              //!< The state the transfer started from
    astro::State _finalState;                //!< The state the transfer ended at
    EdelbaumSolution _solution;              //!< The analytic solution whose yaw schedule was flown
    std::vector<EdelbaumControlStep> _steps; //!< The control steps, in time order
};

} // namespace edelbaum
} // namespace hermes
} // namespace astrea
