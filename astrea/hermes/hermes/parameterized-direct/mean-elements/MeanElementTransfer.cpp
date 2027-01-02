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

#include <hermes/parameterized-direct/mean-elements/MeanElementTransfer.hpp>

#include <utility>

namespace astrea {
namespace hermes {
namespace mean_elements {

MeanElementTransfer::MeanElementTransfer(
    std::string name,
    const astro::State& initialState,
    const astro::State& finalState,
    const Acceleration& thrustAcceleration,
    std::vector<MeanElementControlStep> steps,
    PlanResult plan,
    astro::MeanElementSet startMean,
    astro::MeanElementSet finalMean,
    std::vector<std::size_t> plannerIterations,
    bool isSeeded,
    bool converged
) :
    SteeringHistory(std::move(name), "mean-elements", initialState, finalState, thrustAcceleration, std::move(steps)),
    _plan(std::move(plan)),
    _startMean(std::move(startMean)),
    _finalMean(std::move(finalMean)),
    _plannerIterations(std::move(plannerIterations)),
    _isSeeded(isSeeded),
    _converged(converged)
{
}

} // namespace mean_elements
} // namespace hermes
} // namespace astrea
