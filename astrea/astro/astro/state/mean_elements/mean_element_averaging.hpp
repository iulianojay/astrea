/**
 * @file mean_element_averaging.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Mean elements of a state, by averaging its trajectory under the caller's own dynamics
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

#include <cstddef>

#include <astro/astro.fwd.hpp>
#include <astro/state/MeanElementSet.hpp>
#include <astro/systems/celestial_body_utilities.hpp>

namespace astrea {
namespace astro {

/**
 * @brief Compute the mean elements of a state by averaging its trajectory over whole revolutions
 *
 * Flies the state with the given integrator (its equations of motion and force model) over a window of whole
 * revolutions centred on the state's epoch, samples it at equal time steps, and averages the osculating DSST
 * equinoctial coordinates: a, h, k, p and q by their mean, and the mean longitude by the intercept of a straight-line
 * fit at the epoch. A first pass sizes the window from the osculating period and a second from the fitted mean motion.
 * The result is consistent with the dynamics actually flown, needing no short-periodic theory.
 *
 * @param state The state, at the epoch the mean elements describe
 * @param integrator The integrator (and equations of motion) to fly the state with
 * @param vehicle The vehicle to fly
 * @param revolutions The number of revolutions to average over (at least one)
 * @param samplesPerRevolution The samples per revolution (at least eight)
 * @param mu The gravitational parameter of the central body
 * @return MeanElementSet The mean elements at the state's epoch, in the primary frame
 * @throws std::invalid_argument If fewer than one revolution or eight samples per revolution are requested
 */
MeanElementSet compute_mean_element_set(
    const State& state,
    Integrator& integrator,
    const Vehicle& vehicle,
    std::size_t revolutions          = 1,
    std::size_t samplesPerRevolution = 64,
    const GravParam& mu              = get_mu<frames::primary.origin>()
);

} // namespace astro
} // namespace astrea
