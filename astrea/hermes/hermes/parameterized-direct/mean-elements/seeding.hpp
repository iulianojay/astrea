/**
 * @file seeding.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Re-expressing a seed trajectory as channel duties for the mean-element planner
 * @date 2026-12-31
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
#include <vector>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/parameterized-direct/mean-elements/ChannelDynamics.hpp>
#include <hermes/parameterized-direct/mean-elements/MeanElementPlanner.hpp>
#include <hermes/trajectory/Trajectory.hpp>

namespace astrea {
namespace hermes {
namespace mean_elements {

/**
 * @brief Re-express a seed trajectory as channel duties
 *
 * The seed's mean elements are measured at every segment boundary by averaging its trajectory under the caller's
 * dynamics. Each segment's change in (a, h, k, p, q), less the natural drift the averaged dynamics predict over the same
 * time, is what the segment's thrust achieved; the duties that reproduce it with each channel's averaged rate at the
 * segment's start are found by bounded least squares (with the semimajor axis scaled by 1 km and the other elements by
 * 1e-4). Segments after the seed ends get no thrust. The mean longitude is not matched: a seed's phase is rarely
 * meaningful to the target.
 *
 * @param seed The seed trajectory (starting at the transfer's departure)
 * @param segmentDurations The planner's segment durations
 * @param channels The channels the planner may use
 * @param maxDuty The largest summed duty of a segment
 * @param dynamics The averaged channel dynamics (natural forces, thrust and arc width)
 * @param integrator The integrator (and equations of motion) the seed is flown and measured with
 * @param spacecraft The spacecraft
 * @param averagingRevolutions The revolutions averaged when measuring mean elements
 * @param mu The gravitational parameter of the central body
 * @return DutyPlan The duties that best reproduce the seed
 */
DutyPlan estimate_seed_duties(
    const Trajectory& seed,
    const std::vector<Time>& segmentDurations,
    const std::vector<ThrustChannel>& channels,
    const Unitless& maxDuty,
    const ChannelDynamics& dynamics,
    astro::Integrator& integrator,
    const astro::Spacecraft& spacecraft,
    std::size_t averagingRevolutions,
    const GravParam& mu
);

} // namespace mean_elements
} // namespace hermes
} // namespace astrea
