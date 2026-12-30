/**
 * @file WaypointTargeting.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Rate-bounded semimajor-axis waypoint profiles that close the ground-track error on a repeat slot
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

#include <optional>
#include <utility>
#include <vector>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/analytic-heuristic/repeat-ground-track/RepeatGroundTrackModel.hpp>
#include <hermes/analytic-heuristic/repeat-ground-track/RepeatGroundTrackPlan.hpp>

namespace astrea {
namespace hermes {
namespace repeat_ground_track {

/**
 * @brief Finds segment durations that ramp the mean semimajor axis through fixed waypoints and close the ground-track
 * error (GTE)
 *
 * The semimajor axis moves linearly between consecutive waypoints, so each segment's GTE displacement is a polynomial
 * in its duration alone (RepeatGroundTrackModel::build_segment_polynomial). Planning starts from the fastest durations
 * the rate bounds allow, extends them along the shortest direction that zeroes the terminal GTE, then spends a share of
 * the remaining deadline slack on segments that drift the GTE both ways so the closure is preserved.
 */
class WaypointTargeting {
  public:
    /**
     * @brief Construct a new WaypointTargeting and precompute each segment's GTE polynomial and minimum duration
     *
     * @param model The repeat-ground-track model
     * @param waypoints The mean semimajor axes, including the initial and final values (one more than segments)
     * @param timeWeights The relative share of extra time given to each segment
     * @param initialInclination The mean inclination at the start
     * @param minRate The most negative net semimajor-axis rate
     * @param maxRate The most positive net semimajor-axis rate
     * @param deadline The longest allowed plan
     * @throws std::invalid_argument If there are fewer than two waypoints, the weights do not match the segments or are
     * negative, the rate bounds do not straddle zero, the deadline is not positive, or a waypoint is below the surface
     */
    WaypointTargeting(
        RepeatGroundTrackModel model,
        const std::vector<Distance>& waypoints,
        const std::vector<Unitless>& timeWeights,
        const Angle& initialInclination,
        const Velocity& minRate,
        const Velocity& maxRate,
        const Time& deadline
    );

    /**
     * @brief Find segment durations that bring the GTE to zero
     *
     * @param initialGroundTrackError The GTE at the start
     * @param extraTimeRatio The share of the deadline slack (after closure) to spend, in [0, 1]
     * @return std::optional<RepeatGroundTrackPlan> The closed plan, or std::nullopt if these waypoints cannot close
     * @throws std::invalid_argument If the extra time ratio is outside [0, 1]
     */
    std::optional<RepeatGroundTrackPlan> find_closed_plan(const Distance& initialGroundTrackError, const Unitless& extraTimeRatio) const;

    /**
     * @brief Compute the range of terminal GTE reachable before the deadline
     *
     * @param initialGroundTrackError The GTE at the start
     * @return std::optional<std::pair<Distance, Distance>> The {lowest, highest} terminal GTE, or std::nullopt if the
     * fastest profile already misses the deadline
     */
    std::optional<std::pair<Distance, Distance>> compute_reachable_bounds(const Distance& initialGroundTrackError) const;

    /**
     * @brief Get the repeat-ground-track model
     *
     * @return const RepeatGroundTrackModel& The model
     */
    const RepeatGroundTrackModel& get_model() const { return _model; }

    /**
     * @brief Get the deadline
     *
     * @return const Time& The longest allowed plan
     */
    const Time& get_deadline() const { return _deadline; }

  private:
    /**
     * @brief A segment between two waypoints
     */
    struct Segment {
        Distance initialSemimajorAxis;           //!< The waypoint at the start of the segment
        Distance semimajorAxisChange;            //!< The change to the next waypoint
        Time minimumDuration;                    //!< The shortest duration the rate bounds allow
        Unitless timeWeight;                     //!< The relative share of extra time
        RepeatGroundTrackPolynomial groundTrack; //!< The GTE displacement as a function of the segment's duration
    };

    RepeatGroundTrackModel _model;        //!< The repeat-ground-track model
    std::vector<Segment> _segments;       //!< The segments, in waypoint order
    Angle _initialInclination;            //!< The mean inclination at the start
    Time _deadline;                       //!< The longest allowed plan
    Time _minimumDuration = Time::zero(); //!< The sum of the minimum segment durations

    /**
     * @brief Get the minimum duration of every segment
     *
     * @return std::vector<Time> The minimum durations
     */
    std::vector<Time> get_minimum_durations() const;

    /**
     * @brief Build the normalised time-weight direction over segments whose GTE rate has the requested sign
     *
     * @param durations The current segment durations
     * @param isPositive Select segments drifting the GTE positively (otherwise negatively)
     * @return std::vector<Unitless> The extension share of each segment (all zero if none qualify)
     */
    std::vector<Unitless> build_time_direction(const std::vector<Time>& durations, bool isPositive) const;

    /**
     * @brief Combine the segment polynomials along an extension direction
     *
     * @param durations The current segment durations
     * @param direction The extension share of each segment
     * @return RepeatGroundTrackPolynomial The GTE displacement as a function of the total extension
     */
    RepeatGroundTrackPolynomial
        build_extension_polynomial(const std::vector<Time>& durations, const std::vector<Unitless>& direction) const;

    /**
     * @brief Extend the segment durations along a direction
     *
     * @param durations The durations to extend
     * @param direction The extension share of each segment
     * @param extension The total extension
     */
    void extend_durations(std::vector<Time>& durations, const std::vector<Unitless>& direction, const Time& extension) const;

    /**
     * @brief Extend the durations along the shortest direction that zeroes the terminal GTE
     *
     * The candidates are the positive and negative weighted groups and each segment on its own.
     *
     * @param durations The durations to extend
     * @param initialGroundTrackError The GTE at the start
     * @return true If a closing extension was found
     */
    bool close_terminal_error(std::vector<Time>& durations, const Distance& initialGroundTrackError) const;

    /**
     * @brief Spend extra time without disturbing the terminal GTE, balancing segments that drift it both ways
     *
     * Halves the extra time (up to 48 times) until the balance has a root. Without drift both ways the time goes to a
     * segment with no drift, if there is one.
     *
     * @param durations The closed durations to extend
     * @param extraTime The time to spend
     */
    void allocate_balanced_extra_time(std::vector<Time>& durations, Time extraTime) const;

    /**
     * @brief Build a plan from segment durations
     *
     * @param durations The segment durations
     * @param initialGroundTrackError The GTE at the start
     * @return RepeatGroundTrackPlan The plan, with each segment's rate its waypoint change over its duration
     */
    RepeatGroundTrackPlan build_plan(const std::vector<Time>& durations, const Distance& initialGroundTrackError) const;
};

/**
 * @brief Searches the repeat slots reachable before the deadline and chooses one of their closed plans
 */
class RepeatSlotSearch {
  public:
    /**
     * @brief Construct a new RepeatSlotSearch
     *
     * @param targeting The waypoint targeting shared by every candidate slot
     * @param slotFamily The slots the plan may land on
     * @throws std::invalid_argument If the slot family has a zero modulus or a residue outside [0, modulus)
     */
    explicit RepeatSlotSearch(WaypointTargeting targeting, const RepeatSlotFamily& slotFamily = {});

    /**
     * @brief Choose a deadline-feasible slot by its rank in duration order
     *
     * @param initialGroundTrackError The GTE at the start
     * @param extraTimeRatio The share of the deadline slack to spend, in [0, 1]
     * @param slotChoice The normalised rank of the chosen slot, in [0, 1] (0 picks the fastest)
     * @return std::optional<RepeatGroundTrackPlan> The chosen plan. If no allowed slot meets the deadline, the closure
     * onto the allowed slot nearest zero (which overruns the deadline), or std::nullopt if that cannot close either
     * @throws std::invalid_argument If a ratio is outside [0, 1] or the reachable slot range overflows
     */
    std::optional<RepeatGroundTrackPlan>
        find_plan(const Distance& initialGroundTrackError, const Unitless& extraTimeRatio, const Unitless& slotChoice) const;

    /**
     * @brief Get the waypoint targeting
     *
     * @return const WaypointTargeting& The targeting
     */
    const WaypointTargeting& get_targeting() const { return _targeting; }

  private:
    WaypointTargeting _targeting; //!< The waypoint targeting
    RepeatSlotFamily _slotFamily; //!< The slots the plan may land on

    /**
     * @brief Close the plan onto one repeat slot
     *
     * @param initialGroundTrackError The GTE at the start
     * @param extraTimeRatio The share of the deadline slack to spend
     * @param slot The repeat slot index
     * @return std::optional<RepeatGroundTrackPlan> The closed plan, reporting the real initial GTE, or std::nullopt
     */
    std::optional<RepeatGroundTrackPlan>
        close_on_slot(const Distance& initialGroundTrackError, const Unitless& extraTimeRatio, long slot) const;
};

} // namespace repeat_ground_track
} // namespace hermes
} // namespace astrea
