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


#include <mp-units/math.h>

namespace astrea {
namespace hermes {
namespace repeat_ground_track {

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

Velocity compute_delta_v(const RepeatGroundTrackPlan& plan, const secular::SecularDriftModel& drift, const GravParam& mu)
{
    const std::vector<Distance> waypoints = plan.get_waypoints();
    Velocity total                        = Velocity::zero();
    for (std::size_t index = 0; index < plan.segments.size(); ++index) {
        const PlanSegment& segment = plan.segments[index];
        const Distance middle      = 0.5 * (waypoints[index] + waypoints[index + 1]);
        const Velocity naturalRate = drift.compute_rates(middle, plan.initialInclination).semimajorAxisRate;
        const Time rateFactor      = 2.0 * mp_units::sqrt(middle * middle * middle / mu);
        total += mp_units::abs(segment.semimajorAxisRate - naturalRate) * segment.duration / rateFactor;
    }
    return total;
}

} // namespace repeat_ground_track
} // namespace hermes
} // namespace astrea
