/**
 * @file RepeatGroundTrackPlanner.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Cheap repeat-ground-track planning from an ascending node, for direct use and outer optimisers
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
#include <vector>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/analytic-heuristic/repeat-ground-track/RepeatGroundTrackModel.hpp>
#include <hermes/analytic-heuristic/repeat-ground-track/RepeatGroundTrackPlan.hpp>
#include <hermes/secular/node_crossings.hpp>

namespace astrea {
namespace hermes {
namespace repeat_ground_track {

/**
 * @brief The free choices of a repeat-ground-track plan; an outer optimiser's decision vector
 */
struct PlanDecisions {
    std::vector<Distance> intermediateSemimajorAxes; //!< Mean semimajor-axis waypoints between the start and the stable value
    std::vector<Unitless> timeWeights; //!< Each segment's share of extra time (one more than waypoints; empty for equal shares)
    Unitless extraTimeRatio = 0.0 * mp_units::one; //!< The share of the deadline slack to spend after closure, in [0, 1]
    Unitless slotChoice = 0.0 * mp_units::one; //!< The rank of the chosen repeat slot by duration, in [0, 1] (0 is fastest)
};

/**
 * @brief Plans repeat-ground-track transfers from a fixed ascending node
 *
 * Holds everything that does not depend on the plan decisions: the repeat-ground-track model, the starting node, the
 * targeted track, the stable semimajor axis and the net rate bounds. plan() then only runs the closed-form waypoint
 * targeting, so it is cheap enough for an outer optimiser's fitness function.
 */
class RepeatGroundTrackPlanner {
  public:
    /**
     * @brief Construct a new RepeatGroundTrackPlanner
     *
     * The net rate bounds are the natural semimajor-axis rate at the middle of the initial and stable semimajor axes,
     * plus or minus the maximum thrust rate.
     *
     * @param model The repeat-ground-track model
     * @param start The ascending node the plan starts at
     * @param initialSemimajorAxis The semimajor axis to plan from (see RepeatGroundTrackModel::find_semimajor_axis_for_nodal_period)
     * @param targetNodeLongitude The Earth-fixed node longitude of the targeted reference track
     * @param maxThrustRate The largest semimajor-axis rate the thrust can supply
     * @param deadline The longest allowed plan
     * @param slotFamily The repeat slots the plan may land on
     * @throws std::invalid_argument If the thrust rate or deadline is not positive, or the rate bounds do not straddle
     * zero
     */
    RepeatGroundTrackPlanner(
        RepeatGroundTrackModel model,
        secular::NodeCrossing start,
        const Distance& initialSemimajorAxis,
        const Angle& targetNodeLongitude,
        const Velocity& maxThrustRate,
        const Time& deadline,
        const RepeatSlotFamily& slotFamily = {}
    );

    /**
     * @brief Plan a repeat-ground-track transfer
     *
     * @param decisions The plan decisions
     * @return std::optional<RepeatGroundTrackPlan> The plan (possibly past the deadline when no slot fits it), or
     * std::nullopt if the waypoints cannot close the ground-track error
     * @throws std::invalid_argument If the decisions are malformed (see validate_decisions)
     */
    std::optional<RepeatGroundTrackPlan> plan(const PlanDecisions& decisions) const;

    /**
     * @brief Check plan decisions
     *
     * @param decisions The plan decisions
     * @throws std::invalid_argument If the time weights do not match the segments, or a ratio is outside [0, 1]
     */
    void validate_decisions(const PlanDecisions& decisions) const;

    /**
     * @brief Get the repeat-ground-track model
     *
     * @return const RepeatGroundTrackModel& The model
     */
    const RepeatGroundTrackModel& get_model() const { return _model; }

    /**
     * @brief Get the ascending node the plan starts at
     *
     * @return const secular::NodeCrossing& The starting node
     */
    const secular::NodeCrossing& get_start() const { return _start; }

    /**
     * @brief Get the semimajor axis the plan starts from
     *
     * @return const Distance& The initial planning semimajor axis
     */
    const Distance& get_initial_semimajor_axis() const { return _initialSemimajorAxis; }

    /**
     * @brief Get the targeted node longitude
     *
     * @return const Angle& The Earth-fixed node longitude of the targeted reference track
     */
    const Angle& get_target_node_longitude() const { return _targetNodeLongitude; }

    /**
     * @brief Get the ground-track error at the start
     *
     * @return const Distance& The initial GTE
     */
    const Distance& get_initial_ground_track_error() const { return _initialGroundTrackError; }

    /**
     * @brief Get the semimajor axis that holds the ground track at the starting inclination
     *
     * @return const Distance& The stable mean semimajor axis (every plan's final waypoint)
     */
    const Distance& get_stable_semimajor_axis() const { return _stableSemimajorAxis; }

    /**
     * @brief Get the largest semimajor-axis rate the thrust can supply
     *
     * @return const Velocity& The maximum thrust rate
     */
    const Velocity& get_max_thrust_rate() const { return _maxThrustRate; }

    /**
     * @brief Get the most negative net semimajor-axis rate
     *
     * @return const Velocity& The lower rate bound
     */
    const Velocity& get_min_rate() const { return _minRate; }

    /**
     * @brief Get the most positive net semimajor-axis rate
     *
     * @return const Velocity& The upper rate bound
     */
    const Velocity& get_max_rate() const { return _maxRate; }

    /**
     * @brief Get the deadline
     *
     * @return const Time& The longest allowed plan
     */
    const Time& get_deadline() const { return _deadline; }

  private:
    RepeatGroundTrackModel _model;     //!< The repeat-ground-track model
    secular::NodeCrossing _start;      //!< The ascending node the plan starts at
    Distance _initialSemimajorAxis;    //!< The semimajor axis the plan starts from
    Angle _targetNodeLongitude;        //!< The targeted node longitude
    Velocity _maxThrustRate;           //!< The largest thrust-supplied semimajor-axis rate
    Time _deadline;                    //!< The longest allowed plan
    RepeatSlotFamily _slotFamily;      //!< The repeat slots the plan may land on
    Distance _initialGroundTrackError; //!< The GTE at the start
    Distance _stableSemimajorAxis;     //!< The semimajor axis that holds the ground track
    Velocity _minRate;                 //!< The most negative net semimajor-axis rate
    Velocity _maxRate;                 //!< The most positive net semimajor-axis rate
};

} // namespace repeat_ground_track
} // namespace hermes
} // namespace astrea
