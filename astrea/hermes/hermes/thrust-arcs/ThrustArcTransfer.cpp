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

#include <hermes/thrust-arcs/ThrustArcTransfer.hpp>

#include <utility>

namespace astrea {
namespace hermes {
namespace thrust_arcs {

ThrustArcTransfer::ThrustArcTransfer(
    std::string name,
    const astro::State& initialState,
    const astro::State& finalState,
    const Acceleration& thrustAcceleration,
    std::vector<ThrustArcControlStep> steps,
    bool converged
) :
    _name(std::move(name)),
    _initialState(initialState),
    _finalState(finalState),
    _thrustAcceleration(thrustAcceleration),
    _steps(std::move(steps)),
    _converged(converged)
{
}

Time ThrustArcTransfer::get_duration() const { return _finalState.get_epoch() - _initialState.get_epoch(); }

Time ThrustArcTransfer::get_thrusting_time() const
{
    Time total = Time::zero();
    for (const auto& step : _steps) {
        if (step.isThrusting) { total += step.duration; }
    }
    return total;
}

Velocity ThrustArcTransfer::get_total_delta_v() const { return _thrustAcceleration * get_thrusting_time(); }

hermes::Trajectory ThrustArcTransfer::convert_to_trajectory() const
{
    // Coast steps carry no interval; the profile is simply off between thrust intervals
    std::vector<astro::ThrustInterval> intervals;
    for (const auto& step : _steps) {
        if (!step.isThrusting) { continue; }
        intervals.push_back(
            astro::ThrustInterval{
                .start = step.start, .end = step.start + step.duration, .acceleration = _thrustAcceleration, .direction = step.direction }
        );
    }

    const bool thrusting = !intervals.empty();
    Arc arc{ .initialState  = _initialState,
             .finalState    = _finalState,
             .control       = thrusting ? ArcControl::PIECEWISE_CONSTANT_THRUST : ArcControl::BALLISTIC,
             .segment       = 0,
             .direction     = PropagationDirection::FORWARD,
             .thrustProfile = astro::ThrustProfile(std::move(intervals)) };
    return hermes::Trajectory({ std::move(arc) }, {}, { .source = "thrust-arcs", .description = _name });
}

} // namespace thrust_arcs
} // namespace hermes
} // namespace astrea
