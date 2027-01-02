/**
 * @file settings.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Header file for the settings module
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

#include <optional>
#include <vector>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/parameterized-direct/sims-flanagan/model/DeltaV.hpp>
#include <hermes/parameterized-direct/sims-flanagan/model/State.hpp>

namespace astrea {
namespace hermes {
namespace sims_flanagan {

/**
 * @brief A struct representing the settings for a single Sims-Flanagan segment
 *
 * A segment of m subsegments has m + 1 nodes. The burns at the m - 1 internal nodes are owned by the segment; the burns
 * at its two end nodes are owned by the trajectory (departure, junction, or arrival burns).
 */
struct SegmentSettings {
    std::size_t nSubsegments = 1; //!< The number of subsegments in the segment
    bool isForward = true;        //!< Whether the segment is forward-propagating (true) or backward-propagating (false)
    Time duration  = Time::zero(); //!< The duration of the segment
    std::vector<DeltaV> subsegBurns; //!< The burns at the internal nodes of the segment (nSubsegments - 1). Missing burns are zero.
    State seedState; //!< The state the segment is propagated from. For forward segments this is the pre-burn state at
                     //!< the first node; for backward segments this is the post-burn state at the last node.
};

/**
 * @brief A struct representing the settings for a Sims-Flanagan trajectory
 */
struct TrajectorySettings {
    std::vector<SegmentSettings> segmentSettings; //!< The settings for each segment
    DeltaV initialBurn;                           //!< The departure burn, applied at the first node of the trajectory
    DeltaV finalBurn;                             //!< The arrival burn, applied at the last node of the trajectory
    std::vector<DeltaV> segBurns; //!< The burns at the junctions between segments (nSegments - 1). Missing burns are zero.
};

/**
 * @brief A struct representing the settings for a Sims-Flanagan problem
 */
struct SimsFlanaganSettings {
    astro::Date epoch;                  //!< The departure epoch for the trajectory
    std::size_t nSegments;              //!< The number of segments in the trajectory
    std::size_t nSubsegmentsPerSegment; //!< The number of subsegments per segment in the trajectory
    Time maxFlightTime;                 //!< The maximum duration of any single segment
    Distance minPosition;               //!< The minimum value of any position component of a segment seed state
    Distance maxPosition;               //!< The maximum value of any position component of a segment seed state
    Velocity minVelocity;               //!< The minimum value of any velocity component of a segment seed state
    Velocity maxVelocity;               //!< The maximum value of any velocity component of a segment seed state
    Velocity maxDeltaV;                 //!< The maximum magnitude of any component of any burn
    astro::Integrator integrator;       //!< The integrator to use for propagating the trajectory
    astro::Vehicle vehicle;             //!< The vehicle to use for propagating the trajectory
    astro::Cartesian<astro::frames::primary> initialCartesian; //!< The pre-departure-burn state at the first node
    astro::Cartesian<astro::frames::primary> targetCartesian;  //!< The post-arrival-burn state at the last node
    std::vector<bool> segmentDirections;                       //!< Forward (true) / backward (false) per segment.
                                                               //!< If empty, all segments are forward except the last.
    std::optional<DeltaV> initialBurn; //!< Fixed departure burn. If empty, the departure burn is a decision variable.
    std::optional<DeltaV> finalBurn;   //!< Fixed arrival burn. If empty, the arrival burn is a decision variable.
};

} // namespace sims_flanagan
} // namespace hermes
} // namespace astrea
