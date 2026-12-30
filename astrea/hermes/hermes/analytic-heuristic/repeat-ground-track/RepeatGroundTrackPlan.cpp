/*
 * The GNU Lesser General Public License (LGPL)
 *
 * Copyright (c) 2026 Jay Iuliano
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 */

#include <hermes/analytic-heuristic/repeat-ground-track/RepeatGroundTrackPlan.hpp>

#include <algorithm>
#include <cmath>

#include <mp-units/math.h>

namespace astrea {
namespace hermes {
namespace repeat_ground_track {

using mp_units::one;

namespace {

constexpr double MARGIN_NORMALISER     = 4.6;    //!< The thrust-margin normaliser, 2 x 2.3
constexpr double ROBUSTNESS_NORMALISER = 0.1956; //!< The largest attainable raw robustness score

/**
 * @brief Get the natural semimajor-axis rate at the middle of a segment's ramp
 *
 * @param drift The secular drift model
 * @param initialSemimajorAxis The mean semimajor axis at the start of the segment
 * @param segment The segment
 * @param inclination The mean inclination
 * @return Velocity The natural mean semimajor-axis rate
 */
Velocity get_natural_rate(const secular::SecularDriftModel& drift, const Distance& initialSemimajorAxis, const PlanSegment& segment, const Angle& inclination)
{
    const Distance middle = initialSemimajorAxis + 0.5 * segment.semimajorAxisRate * segment.duration;
    return drift.compute_rates(middle, inclination).semimajorAxisRate;
}

} // namespace

Time RepeatGroundTrackPlan::get_total_duration() const
{
    Time total = Time::zero();
    for (const PlanSegment& segment : segments) {
        total += segment.duration;
    }
    return total;
}

std::vector<Distance> RepeatGroundTrackPlan::get_waypoints() const
{
    std::vector<Distance> waypoints{ initialSemimajorAxis };
    waypoints.reserve(segments.size() + 1);
    for (const PlanSegment& segment : segments) {
        waypoints.push_back(waypoints.back() + segment.semimajorAxisRate * segment.duration);
    }
    return waypoints;
}

Distance compute_final_ground_track_error(const RepeatGroundTrackPlan& plan, const RepeatGroundTrackModel& model)
{
    const std::vector<Distance> waypoints = plan.get_waypoints();
    Distance groundTrackError             = plan.initialGroundTrackError;
    for (std::size_t index = 0; index < plan.segments.size(); ++index) {
        groundTrackError +=
            model.build_segment_polynomial(waypoints[index], waypoints[index + 1], plan.initialInclination)
                .compute_displacement(plan.segments[index].duration);
    }
    return groundTrackError;
}

Distance compute_thrust_semimajor_axis_change(const RepeatGroundTrackPlan& plan, const secular::SecularDriftModel& drift)
{
    const std::vector<Distance> waypoints = plan.get_waypoints();
    Distance total                        = Distance::zero();
    for (std::size_t index = 0; index < plan.segments.size(); ++index) {
        const PlanSegment& segment = plan.segments[index];
        const Velocity naturalRate = get_natural_rate(drift, waypoints[index], segment, plan.initialInclination);
        total += mp_units::abs(segment.semimajorAxisRate - naturalRate) * segment.duration;
    }
    return total;
}

Velocity compute_delta_v(const RepeatGroundTrackPlan& plan, const secular::SecularDriftModel& drift, const GravParam& mu)
{
    const std::vector<Distance> waypoints = plan.get_waypoints();
    Velocity total                        = Velocity::zero();
    for (std::size_t index = 0; index < plan.segments.size(); ++index) {
        const PlanSegment& segment = plan.segments[index];
        const Velocity naturalRate = get_natural_rate(drift, waypoints[index], segment, plan.initialInclination);
        const Distance middle      = 0.5 * (waypoints[index] + waypoints[index + 1]);
        const Time rateFactor      = 2.0 * mp_units::sqrt(middle * middle * middle / mu);
        total += mp_units::abs(segment.semimajorAxisRate - naturalRate) * segment.duration / rateFactor;
    }
    return total;
}

Unitless compute_robustness(const RepeatGroundTrackPlan& plan, const secular::SecularDriftModel& drift, const Velocity& maxThrustRate)
{
    const Time totalDuration = plan.get_total_duration();
    if (totalDuration == Time::zero()) { return 1.0 * one; }

    const std::vector<Distance> waypoints = plan.get_waypoints();
    const double lnTen                    = std::log(10.0);
    Unitless score                        = Unitless::zero();
    Time elapsed                          = Time::zero();
    for (std::size_t index = 0; index < plan.segments.size(); ++index) {
        const PlanSegment& segment = plan.segments[index];
        const Velocity naturalRate = get_natural_rate(drift, waypoints[index], segment, plan.initialInclination);
        const Unitless dutyCycle = std::min(mp_units::abs((segment.semimajorAxisRate - naturalRate) / maxThrustRate), 1.0 * one);
        const Unitless thrustMargin = 1.0 * one - dutyCycle;
        const Unitless timeWeight   = mp_units::exp(-lnTen * elapsed / totalDuration) -
                                    mp_units::exp(-lnTen * (elapsed + segment.duration) / totalDuration);
        score += thrustMargin * thrustMargin / MARGIN_NORMALISER * timeWeight / ROBUSTNESS_NORMALISER;
        elapsed += segment.duration;
    }
    return std::clamp(score, Unitless::zero(), 1.0 * one);
}

} // namespace repeat_ground_track
} // namespace hermes
} // namespace astrea
