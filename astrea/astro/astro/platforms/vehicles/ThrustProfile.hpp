/**
 * @file ThrustProfile.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief A piecewise-constant thrust-acceleration profile expressed in the local orbital (RIC) frame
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

#include <optional>
#include <vector>

#include <units/units.hpp>

#include <astro/frames/definitions/dynamic_frames/tags.hpp>
#include <astro/frames/definitions/primary_frame.hpp>
#include <astro/time/Date.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {

/**
 * @brief A window of constant thrust acceleration with a constant direction in the local orbital frame
 *
 * The direction is fixed in the radial/in-track/cross-track frame of the instantaneous state, so it turns with the orbit.
 */
struct ThrustInterval {
    Date start;                                //!< When thrusting starts
    Date end;                                  //!< When thrusting stops
    Acceleration acceleration;                 //!< Thrust acceleration magnitude (thrust divided by mass)
    Direction<frames::dynamic::ric> direction; //!< Unit thrust direction in the local RIC frame
};

/**
 * @brief A time-ordered set of non-overlapping constant-thrust intervals; no thrust outside them
 */
class ThrustProfile {
  public:
    /**
     * @brief Construct an empty profile that never thrusts
     */
    ThrustProfile() = default;

    /**
     * @brief Construct a profile from its intervals
     *
     * Intervals are sorted by start epoch before validation. Intervals may touch (one ending exactly when the next
     * starts) but not overlap.
     *
     * @param intervals The thrust intervals, in any order
     * @throws std::invalid_argument If an interval ends before it starts, has a negative acceleration, or has a
     * direction whose norm differs from one by more than 1e-9, or if any two intervals overlap
     */
    explicit ThrustProfile(std::vector<ThrustInterval> intervals);

    /**
     * @brief Get the intervals, sorted by start epoch
     *
     * @return const std::vector<ThrustInterval>& The intervals, sorted by start epoch
     */
    const std::vector<ThrustInterval>& get_intervals() const { return _intervals; }

    /**
     * @brief Check whether the profile has no intervals
     *
     * @return bool True if the profile has no intervals (never thrusts)
     */
    bool is_empty() const { return _intervals.empty(); }

    /**
     * @brief Find the interval containing an epoch
     *
     * Start and end epochs are inclusive; when two intervals share an edge, the earlier interval is returned.
     *
     * @param epoch The epoch to look up
     * @return std::optional<ThrustInterval> The interval containing the epoch, or std::nullopt if there is none
     */
    std::optional<ThrustInterval> find_interval_at_epoch(const Date& epoch) const;

    /**
     * @brief Get the thrust acceleration in the local RIC frame at an epoch
     *
     * @param epoch The epoch at which to evaluate the profile
     * @return AccelerationVector<frames::dynamic::ric> The thrust acceleration in the local RIC frame, or a zero vector
     * if the epoch is outside every interval
     */
    AccelerationVector<frames::dynamic::ric> get_acceleration_at_epoch(const Date& epoch) const;

    /**
     * @brief Get the delta-v delivered by the whole profile
     *
     * Computed as the sum of acceleration magnitude times duration over all intervals; mass depletion is ignored.
     *
     * @return Velocity The total delta-v of the profile
     */
    Velocity get_total_delta_v() const;

  private:
    std::vector<ThrustInterval> _intervals; //!< The intervals, sorted by start epoch
};

} // namespace astro
} // namespace astrea
