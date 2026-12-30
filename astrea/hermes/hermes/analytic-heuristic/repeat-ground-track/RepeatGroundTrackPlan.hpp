/**
 * @file RepeatGroundTrackPlan.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Piecewise-constant mean semimajor-axis rate profiles that reach a repeat ground track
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

#include <vector>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/analytic-heuristic/repeat-ground-track/RepeatGroundTrackModel.hpp>

namespace astrea {
namespace hermes {
namespace repeat_ground_track {

/**
 * @brief One segment of a repeat-ground-track plan: a constant net mean semimajor-axis rate held for a duration
 */
struct PlanSegment {
    Time duration;              //!< How long the segment lasts
    Velocity semimajorAxisRate; //!< The net mean semimajor-axis rate (natural drift plus thrust)
};

/**
 * @brief A piecewise-constant mean semimajor-axis rate profile, starting at an ascending node
 */
struct RepeatGroundTrackPlan {
    std::vector<PlanSegment> segments; //!< The segments, in time order
    Distance initialSemimajorAxis;     //!< The mean semimajor axis at the start
    Angle initialInclination;          //!< The mean inclination at the start
    Distance initialGroundTrackError;  //!< The ground-track error at the start

    /**
     * @brief Get the total duration of the plan
     *
     * @return Time The sum of the segment durations
     */
    Time get_total_duration() const;

    /**
     * @brief Get the mean semimajor axis at the end of each segment
     *
     * @return std::vector<Distance> The waypoints, starting with the initial semimajor axis (one more than segments)
     */
    std::vector<Distance> get_waypoints() const;
};

/**
 * @brief Predict the ground-track error at the end of a plan
 *
 * @param plan The repeat-ground-track plan
 * @param model The repeat-ground-track model the plan was built with
 * @return Distance The predicted final GTE
 */
Distance compute_final_ground_track_error(const RepeatGroundTrackPlan& plan, const RepeatGroundTrackModel& model);

/**
 * @brief Compute the mean semimajor-axis change the thrust must supply over a plan
 *
 * The sum over segments of |net rate - natural rate| times the duration, with the natural rate at the middle of each
 * segment's ramp: a fuel cost in semimajor-axis units.
 *
 * @param plan The repeat-ground-track plan
 * @param drift The secular drift model
 * @return Distance The thrust-supplied semimajor-axis change
 */
Distance compute_thrust_semimajor_axis_change(const RepeatGroundTrackPlan& plan, const secular::SecularDriftModel& drift);

/**
 * @brief Estimate the delta-v of a plan flown with in-track thrust on a near-circular orbit
 *
 * Each segment's thrust-supplied rate needs a mean in-track acceleration of rate / (2 sqrt(a^3 / mu)).
 *
 * @param plan The repeat-ground-track plan
 * @param drift The secular drift model
 * @param mu The gravitational parameter of the primary body
 * @return Velocity The estimated delta-v
 */
Velocity compute_delta_v(const RepeatGroundTrackPlan& plan, const secular::SecularDriftModel& drift, const GravParam& mu);

/**
 * @brief Estimate how robust a plan is to missed thrust
 *
 * Segments that leave more thrust margin (lower duty cycle), weighted towards the start of the plan,
 * score higher. Each segment contributes (1 - dutyCycle)^2 / 4.6 times its share of an exponential time weight that
 * falls by a factor of 10 over the plan, normalised by 0.1956 and clamped to [0, 1].
 *
 * @param plan The repeat-ground-track plan
 * @param drift The secular drift model
 * @param maxThrustRate The largest semimajor-axis rate the thrust can supply (the duty cycle's normaliser)
 * @return Unitless The robustness in [0, 1] (1 for an empty plan)
 */
Unitless compute_robustness(const RepeatGroundTrackPlan& plan, const secular::SecularDriftModel& drift, const Velocity& maxThrustRate);

} // namespace repeat_ground_track
} // namespace hermes
} // namespace astrea
