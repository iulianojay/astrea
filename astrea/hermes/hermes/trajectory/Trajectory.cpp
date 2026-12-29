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

#include <hermes/trajectory/Trajectory.hpp>

#include <algorithm>
#include <numeric>
#include <stdexcept>
#include <string>
#include <utility>

namespace astrea {
namespace hermes {

using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::ms;
using mp_units::si::unit_symbols::s;

namespace {

// Epochs closer than this are the same boundary
const Time EPOCH_TOLERANCE = 1.0 * ms;

} // namespace

astro::State apply_delta_v(const astro::State& state, const astro::VelocityVector<astro::frames::primary>& deltaV)
{
    return astro::State{ state.in_element_set<astro::Cartesian<astro::frames::primary>>() + deltaV, state.get_epoch() };
}

Trajectory::Trajectory(std::vector<Arc> arcs, std::vector<Impulse> impulses, TrajectoryMetadata metadata) :
    _arcs(std::move(arcs)),
    _metadata(std::move(metadata))
{
    if (_arcs.empty()) { throw std::invalid_argument("A trajectory needs at least one arc."); }

    for (std::size_t ii = 0; ii < _arcs.size(); ++ii) {
        if (_arcs[ii].get_duration() < -EPOCH_TOLERANCE) {
            throw std::invalid_argument("Arc " + std::to_string(ii) + " ends before it starts.");
        }

        const auto& intervals = _arcs[ii].thrustProfile.get_intervals();
        if (_arcs[ii].control == ArcControl::BALLISTIC && !intervals.empty()) {
            throw std::invalid_argument("Ballistic arc " + std::to_string(ii) + " has a thrust profile.");
        }

        // Intervals are sorted, so checking the first start and last end covers the whole profile
        if (!intervals.empty() && (intervals.front().start - _arcs[ii].get_start() < -EPOCH_TOLERANCE ||
                                   _arcs[ii].get_end() - intervals.back().end < -EPOCH_TOLERANCE)) {
            throw std::invalid_argument("The thrust profile of arc " + std::to_string(ii) + " extends outside the arc.");
        }

        if (ii > 0 && mp_units::abs(_arcs[ii].get_start() - _arcs[ii - 1].get_end()) > EPOCH_TOLERANCE) {
            throw std::invalid_argument("Arc " + std::to_string(ii) + " does not start when arc " + std::to_string(ii - 1) + " ends.");
        }
    }

    // Sort impulses by boundary, rejecting any that are not at a boundary or share one
    std::vector<std::pair<std::size_t, Impulse>> located;
    for (auto& impulse : impulses) {
        const auto boundary = find_boundary_at_epoch(impulse.epoch);
        if (!boundary) { throw std::invalid_argument("Impulse '" + impulse.label + "' is not at an arc boundary."); }
        located.emplace_back(*boundary, std::move(impulse));
    }

    std::sort(located.begin(), located.end(), [](const auto& lhs, const auto& rhs) { return lhs.first < rhs.first; });
    for (std::size_t ii = 0; ii < located.size(); ++ii) {
        if (ii > 0 && located[ii].first == located[ii - 1].first) {
            throw std::invalid_argument("Boundary " + std::to_string(located[ii].first) + " has more than one impulse.");
        }
        _impulseBoundary.push_back(located[ii].first);
        _impulses.push_back(std::move(located[ii].second));
    }
}

const astro::Date& Trajectory::get_boundary_epoch(std::size_t boundary) const
{
    if (boundary > _arcs.size()) {
        throw std::out_of_range("Boundary " + std::to_string(boundary) + " does not exist.");
    }
    return (boundary < _arcs.size()) ? _arcs[boundary].get_start() : _arcs.back().get_end();
}

OptionalRef<const Impulse> Trajectory::get_impulse_at_boundary(std::size_t boundary) const
{
    for (std::size_t ii = 0; ii < _impulses.size(); ++ii) {
        if (_impulseBoundary[ii] == boundary) { return _impulses[ii]; }
    }
    return std::nullopt;
}

std::optional<std::size_t> Trajectory::find_boundary_at_epoch(const astro::Date& epoch) const
{
    for (std::size_t boundary = 0; boundary <= _arcs.size(); ++boundary) {
        if (mp_units::abs(get_boundary_epoch(boundary) - epoch) <= EPOCH_TOLERANCE) { return boundary; }
    }
    return std::nullopt;
}

astro::State Trajectory::get_initial_state() const
{
    const auto impulse = get_impulse_at_boundary(0);
    return impulse ? apply_delta_v(_arcs.front().initialState, -impulse->get().deltaV) : _arcs.front().initialState;
}

astro::State Trajectory::get_final_state() const
{
    const auto impulse = get_impulse_at_boundary(_arcs.size());
    return impulse ? apply_delta_v(_arcs.back().finalState, impulse->get().deltaV) : _arcs.back().finalState;
}

Velocity Trajectory::get_impulsive_delta_v() const
{
    Velocity total = 0.0 * km / s;
    for (const auto& impulse : _impulses) {
        total += impulse.deltaV.norm();
    }
    return total;
}

Velocity Trajectory::get_thrust_delta_v() const
{
    Velocity total = 0.0 * km / s;
    for (const auto& arc : _arcs) {
        total += arc.thrustProfile.get_total_delta_v();
    }
    return total;
}

Velocity Trajectory::get_total_delta_v() const { return get_impulsive_delta_v() + get_thrust_delta_v(); }

std::vector<Defect> Trajectory::get_defects() const
{
    std::vector<Defect> defects;
    for (std::size_t boundary = 1; boundary < _arcs.size(); ++boundary) {
        // Arc states are stored either side of the impulse, so apply it to the arriving state before comparing
        const auto impulse          = get_impulse_at_boundary(boundary);
        const astro::State arriving = impulse ? apply_delta_v(_arcs[boundary - 1].finalState, impulse->get().deltaV) :
                                                _arcs[boundary - 1].finalState;
        const astro::State& leaving = _arcs[boundary].initialState;
        defects.push_back(
            Defect{ .boundary = boundary,
                    .position = (leaving.get_position() - arriving.get_position()).norm(),
                    .velocity = (leaving.get_velocity() - arriving.get_velocity()).norm() }
        );
    }
    return defects;
}

} // namespace hermes
} // namespace astrea
