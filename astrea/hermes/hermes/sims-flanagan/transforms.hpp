/**
 * @file transforms.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Translation between Sims-Flanagan trajectories and the shared hermes trajectory format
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

#include <hermes/sims-flanagan/model.hpp>
#include <hermes/trajectory/Trajectory.hpp>

namespace astrea {
namespace hermes {
namespace sims_flanagan {

/**
 * @brief Inverse transform: express a propagated Sims-Flanagan trajectory in the shared format
 *
 * Each subsegment becomes one ballistic arc, tagged with its segment index and propagation direction. Every non-zero node
 * burn (departure, internal, junction, arrival) becomes an impulse. Junction continuity errors become boundary defects.
 *
 * @pre The trajectory has at least one segment.
 *
 * @param propagated A Sims-Flanagan trajectory that has been propagated
 * @param description A description to store in the metadata
 * @return hermes::Trajectory The shared trajectory
 * @throws std::invalid_argument If the subsegment arcs are not contiguous in time (e.g. segment seed epochs that are
 * inconsistent with the segment durations)
 */
hermes::Trajectory convert_to_trajectory(const Trajectory& propagated, const std::string& description = "");

/**
 * @brief Forward transform: re-express any shared trajectory as Sims-Flanagan segments, seeds and burns
 *
 * The trajectory's span is divided into nSegments x nSubsegmentsPerSegment equal subsegments. Each impulse is added to
 * the burn of the node nearest its epoch. Continuous thrust is approximated by impulses: each node owns the half node
 * spacing either side of it, and the thrust delta-v within that window (in the inertial direction at the middle of each
 * constant-thrust piece) is added to the node's burn. Thrust pieces of 1 ms or less are ignored. Segment seeds come
 * from the shared trajectory at the segment's seed node (its first node before the burn for forward segments, its last
 * node after the burn for backward segments), taken from the arc on that side so boundary defects are preserved. When
 * the shared trajectory already has its boundaries on the node grid, the result reproduces it exactly. The first and
 * last node burns become the departure and arrival burns, the burns at segment boundaries become junction burns, and
 * the rest become internal burns.
 *
 * @param trajectory The trajectory to re-express
 * @param nSegments The number of segments
 * @param nSubsegmentsPerSegment The number of subsegments per segment
 * @param integrator The integrator used to evaluate the trajectory between its boundaries
 * @param spacecraft The spacecraft used to evaluate the trajectory between its boundaries
 * @param segmentDirections Forward (true) / backward (false) per segment; empty means all forward
 * @return Trajectory The unpropagated Sims-Flanagan trajectory
 * @throws std::invalid_argument If nSegments or nSubsegmentsPerSegment is zero, segmentDirections is neither empty nor
 * of size nSegments, or the trajectory has no duration
 */
Trajectory convert_from_trajectory(
    const hermes::Trajectory& trajectory,
    std::size_t nSegments,
    std::size_t nSubsegmentsPerSegment,
    astro::Integrator& integrator,
    const astro::Spacecraft& spacecraft,
    const std::vector<bool>& segmentDirections = {}
);

} // namespace sims_flanagan
} // namespace hermes
} // namespace astrea
