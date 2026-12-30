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

#include <hermes/analytic-heuristic/repeat-ground-track/RepeatGroundTrackPlanner.hpp>

#include <stdexcept>

#include <hermes/analytic-heuristic/repeat-ground-track/WaypointTargeting.hpp>

namespace astrea {
namespace hermes {
namespace repeat_ground_track {

using mp_units::one;

RepeatGroundTrackPlanner::RepeatGroundTrackPlanner(
    RepeatGroundTrackModel model,
    secular::NodeCrossing start,
    const Distance& initialSemimajorAxis,
    const Angle& targetNodeLongitude,
    const Velocity& maxThrustRate,
    const Time& deadline,
    const RepeatSlotFamily& slotFamily
) :
    _model(std::move(model)),
    _start(std::move(start)),
    _initialSemimajorAxis(initialSemimajorAxis),
    _targetNodeLongitude(targetNodeLongitude),
    _maxThrustRate(maxThrustRate),
    _deadline(deadline),
    _slotFamily(slotFamily)
{
    if (_maxThrustRate <= Velocity::zero() || _deadline <= Time::zero()) {
        throw std::invalid_argument("Repeat-ground-track planning needs a positive thrust rate and deadline.");
    }
    _initialGroundTrackError = _model.compute_ground_track_error(_start.nodeLongitude, _targetNodeLongitude);
    _stableSemimajorAxis     = _model.find_stable_semimajor_axis(_start.meanInclination);

    const Distance middle = 0.5 * (_initialSemimajorAxis + _stableSemimajorAxis);
    const Velocity naturalRate = _model.get_drift_model().compute_rates(middle, _start.meanInclination).semimajorAxisRate;
    _minRate = naturalRate - _maxThrustRate;
    _maxRate = naturalRate + _maxThrustRate;
    if (!(_minRate < Velocity::zero() && _maxRate > Velocity::zero())) {
        throw std::invalid_argument("The thrust cannot overcome the natural semimajor-axis drift in both directions.");
    }
}

void RepeatGroundTrackPlanner::validate_decisions(const PlanDecisions& decisions) const
{
    if (!decisions.timeWeights.empty() && decisions.timeWeights.size() != decisions.intermediateSemimajorAxes.size() + 1) {
        throw std::invalid_argument("A repeat-ground-track plan needs one time weight per segment (one more than the intermediate waypoints).");
    }
    for (const Unitless& ratio : { decisions.extraTimeRatio, decisions.slotChoice }) {
        if (!mp_units::isfinite(ratio) || ratio < 0.0 * one || ratio > 1.0 * one) {
            throw std::invalid_argument("The extra time ratio and slot choice must be in [0, 1].");
        }
    }
}

std::optional<RepeatGroundTrackPlan> RepeatGroundTrackPlanner::plan(const PlanDecisions& decisions) const
{
    validate_decisions(decisions);

    std::vector<Distance> waypoints{ _initialSemimajorAxis };
    waypoints.insert(waypoints.end(), decisions.intermediateSemimajorAxes.begin(), decisions.intermediateSemimajorAxes.end());
    waypoints.push_back(_stableSemimajorAxis);
    const std::vector<Unitless> timeWeights =
        decisions.timeWeights.empty() ? std::vector<Unitless>(waypoints.size() - 1, 1.0 * one) : decisions.timeWeights;

    const RepeatSlotSearch search(WaypointTargeting(_model, waypoints, timeWeights, _start.meanInclination, _minRate, _maxRate, _deadline), _slotFamily);
    return search.find_plan(_initialGroundTrackError, decisions.extraTimeRatio, decisions.slotChoice);
}

} // namespace repeat_ground_track
} // namespace hermes
} // namespace astrea
