/**
 * @file calculations.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Header file for the calculations module
 * @date 2026-04-24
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

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/parameterized-direct/sims-flanagan/model.hpp>

namespace astrea {
namespace hermes {
namespace sims_flanagan {

/**
 * @brief A struct representing summed position and velocity mismatches between states that should coincide
 */
struct ContinuityViolations {
    Distance positionViolation;                                 //!< The sum of position mismatch magnitudes
    Velocity velocityViolation;                                 //!< The sum of velocity mismatch magnitudes
    SurfaceArea squaredPositionViolation;                       //!< The sum of squared position mismatch magnitudes
    decltype(Velocity{} * Velocity{}) squaredVelocityViolation; //!< The sum of squared velocity mismatch magnitudes
};

/**
 * @brief A struct representing the delta-v costs of a trajectory
 */
struct DeltaVCosts {
    Velocity initialBurnDV; //!< The delta-v of the departure burn
    Velocity finalBurnDV;   //!< The delta-v of the arrival burn
    Velocity totalDeltaV;   //!< The total delta-v of every burn in the trajectory, including departure and arrival
};

/**
 * @brief Compute the continuity violations at the junctions between the segments of a propagated trajectory
 *
 * At each junction the pre-burn state arriving from the earlier segment is compared with the pre-burn state leaving into
 * the later segment. Both segments apply the same junction burn, so this is equivalent to comparing post-burn states.
 *
 * @param trajectory The propagated trajectory to compute the continuity violations for
 * @return ContinuityViolations The summed junction mismatches (zero for a single-segment trajectory)
 */
ContinuityViolations compute_continuity_violations(const Trajectory& trajectory);

/**
 * @brief Compute the mismatches between a propagated trajectory's end points and the required boundary states
 *
 * The pre-departure-burn state at the first node is compared with initialCartesian and the post-arrival-burn state at
 * the last node is compared with targetCartesian. The trajectory must have at least one segment.
 *
 * @param trajectory The propagated trajectory to compute the boundary violations for
 * @param initialCartesian The required pre-departure-burn state at the first node
 * @param targetCartesian The required post-arrival-burn state at the last node
 * @return ContinuityViolations The summed departure and arrival mismatches
 */
ContinuityViolations compute_boundary_violations(
    const Trajectory& trajectory,
    const astro::Cartesian<astro::frames::primary>& initialCartesian,
    const astro::Cartesian<astro::frames::primary>& targetCartesian
);

/**
 * @brief Compute the delta-v costs of a trajectory
 *
 * The total is the sum of the magnitudes of the departure burn, the arrival burn, every internal subsegment-node burn
 * of every segment, and every junction burn.
 *
 * @param trajectory The trajectory to compute the delta-v costs for
 * @return DeltaVCosts The departure, arrival and total delta-v of the trajectory
 */
DeltaVCosts compute_total_delta_v(const Trajectory& trajectory);

/**
 * @brief Compute the total time of flight for a given trajectory
 *
 * @param trajectory The trajectory to compute the total time of flight for
 * @return Time The sum of the durations of every segment in the trajectory
 */
Time compute_total_time_of_flight(const Trajectory& trajectory);

} // namespace sims_flanagan
} // namespace hermes
} // namespace astrea
