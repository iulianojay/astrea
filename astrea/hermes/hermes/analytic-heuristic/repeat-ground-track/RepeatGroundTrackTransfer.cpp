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

#include <hermes/analytic-heuristic/repeat-ground-track/RepeatGroundTrackTransfer.hpp>

#include <utility>

namespace astrea {
namespace hermes {
namespace repeat_ground_track {

RepeatGroundTrackTransfer::RepeatGroundTrackTransfer(
    std::string name,
    const astro::State& initialState,
    const astro::State& finalState,
    const Acceleration& thrustAcceleration,
    std::vector<RepeatGroundTrackControlStep> steps,
    RepeatGroundTrackPlan plan,
    RepeatGroundTrackOutcome outcome,
    bool converged
) :
    SteeringHistory(std::move(name), "repeat-ground-track", initialState, finalState, thrustAcceleration, std::move(steps)),
    _plan(std::move(plan)),
    _outcome(std::move(outcome)),
    _converged(converged)
{
}

} // namespace repeat_ground_track
} // namespace hermes
} // namespace astrea
