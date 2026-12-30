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

#include <hermes/trajectory/SteeringHistory.hpp>

namespace astrea {
namespace hermes {

hermes::Trajectory build_steering_trajectory(
    const std::string& name,
    const std::string& source,
    const astro::State& initialState,
    const astro::State& finalState,
    std::vector<astro::ThrustInterval> intervals
)
{
    const bool thrusting = !intervals.empty();
    Arc arc{ .initialState  = initialState,
             .finalState    = finalState,
             .control       = thrusting ? ArcControl::PIECEWISE_CONSTANT_THRUST : ArcControl::BALLISTIC,
             .segment       = 0,
             .direction     = PropagationDirection::FORWARD,
             .thrustProfile = astro::ThrustProfile(std::move(intervals)) };
    return hermes::Trajectory({ std::move(arc) }, {}, { .source = source, .description = name });
}

} // namespace hermes
} // namespace astrea
