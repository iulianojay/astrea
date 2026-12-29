/*
 * The GNU Lesser General Public License (LGPL)
 *
 * Copyright (c) 2026 Jay Iuliano
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 */

#include <hermes/edelbaum/EdelbaumTransfer.hpp>

#include <utility>

namespace astrea {
namespace hermes {
namespace edelbaum {

EdelbaumTransfer::EdelbaumTransfer(
    std::string name,
    const astro::State& initialState,
    const astro::State& finalState,
    const EdelbaumSolution& solution,
    std::vector<EdelbaumControlStep> steps
) :
    _name(std::move(name)),
    _initialState(initialState),
    _finalState(finalState),
    _solution(solution),
    _steps(std::move(steps))
{
}

Time EdelbaumTransfer::get_duration() const { return _finalState.get_epoch() - _initialState.get_epoch(); }

Velocity EdelbaumTransfer::get_total_delta_v() const { return _solution.get_thrust_acceleration() * get_duration(); }

hermes::Trajectory EdelbaumTransfer::convert_to_trajectory() const
{
    std::vector<astro::ThrustInterval> intervals;
    intervals.reserve(_steps.size());
    for (const auto& step : _steps) {
        intervals.push_back(
            astro::ThrustInterval{ .start        = step.start,
                                   .end          = step.start + step.duration,
                                   .acceleration = _solution.get_thrust_acceleration(),
                                   .direction    = step.direction }
        );
    }

    const bool thrusting = !intervals.empty();
    Arc arc{ .initialState  = _initialState,
             .finalState    = _finalState,
             .control       = thrusting ? ArcControl::PIECEWISE_CONSTANT_THRUST : ArcControl::BALLISTIC,
             .segment       = 0,
             .direction     = PropagationDirection::FORWARD,
             .thrustProfile = astro::ThrustProfile(std::move(intervals)) };
    return hermes::Trajectory({ std::move(arc) }, {}, { .source = "edelbaum", .description = _name });
}

} // namespace edelbaum
} // namespace hermes
} // namespace astrea
