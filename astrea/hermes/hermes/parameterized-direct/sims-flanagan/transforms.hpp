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

#include <hermes/parameterized-direct/sims-flanagan/model.hpp>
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
 * The trajectory's span is divided into nSegments x nSubsegmentsPerSegment equal subsegments. The seed's position is
 * sampled at every node, and each subsegment becomes the ballistic (Lambert) arc between its two node positions in the
 * subsegment's duration. Each node's burn is the jump from the arriving arc's velocity to the leaving arc's (at a node
 * where the seed itself has a gap, the seed's own impulse is kept instead, so the gap is preserved); the
 * departure and arrival burns bridge to the seed's own velocities before the departure and after the arrival. Every node
 * therefore lies on the seed and the segments meet at the junctions by construction, whatever the seed's thrust
 * history: impulses between nodes and continuous thrust are both absorbed into the node burns. Segment seeds are the
 * pre-burn state at a forward segment's first node and the post-burn state at a backward segment's last node. A seed
 * whose arcs already lie on the node grid is reproduced exactly, including any defects it has at its nodes.
 *
 * The Lambert arcs are two-body, so with other forces in the dynamics the propagated arcs drift slightly from the node
 * positions; that drift, not the re-expression, is what a closure optimiser then removes.
 *
 * @param trajectory The trajectory to re-express
 * @param nSegments The number of segments
 * @param nSubsegmentsPerSegment The number of subsegments per segment
 * @param integrator The integrator used to evaluate the trajectory between its boundaries
 * @param spacecraft The spacecraft used to evaluate the trajectory between its boundaries
 * @param segmentDirections Forward (true) / backward (false) per segment; empty means all forward
 * @param mu The gravitational parameter the Lambert arcs are solved with
 * @return Trajectory The unpropagated Sims-Flanagan trajectory
 * @throws std::invalid_argument If the shape is empty, the directions have the wrong size, the trajectory has no
 * duration, or a subsegment spans close to half an orbit or more (use more subsegments)
 * @throws std::runtime_error If a Lambert solve fails to converge
 */
Trajectory convert_from_trajectory(
    const hermes::Trajectory& trajectory,
    std::size_t nSegments,
    std::size_t nSubsegmentsPerSegment,
    astro::Integrator& integrator,
    const astro::Spacecraft& spacecraft,
    const std::vector<bool>& segmentDirections = {},
    const GravParam& mu                        = astro::get_mu<astro::frames::primary.origin>()
);

} // namespace sims_flanagan
} // namespace hermes
} // namespace astrea
