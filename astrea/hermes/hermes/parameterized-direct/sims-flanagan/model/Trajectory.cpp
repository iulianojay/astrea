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

#include <hermes/parameterized-direct/sims-flanagan/model/Trajectory.hpp>

#include <stdexcept>
#include <string>

namespace astrea {
namespace hermes {
namespace sims_flanagan {

Trajectory::Trajectory(const std::vector<Segment>& segments, const DeltaV& initialBurn, const DeltaV& finalBurn, const std::vector<DeltaV>& burns) :
    _id(utilities::IdProvider::get_next_id<"SimsFlanagan">()),
    _segments(segments),
    _initialBurn(initialBurn),
    _finalBurn(finalBurn),
    _burns(burns)
{
    pad_burns_to_node_count();
}

Trajectory::Trajectory(const TrajectorySettings& settings) :
    _id(utilities::IdProvider::get_next_id<"SimsFlanagan">()),
    _initialBurn(settings.initialBurn),
    _finalBurn(settings.finalBurn),
    _burns(settings.segBurns)
{
    _segments.reserve(settings.segmentSettings.size());
    for (const auto& segmentSettings : settings.segmentSettings) {
        _segments.emplace_back(segmentSettings);
    }

    pad_burns_to_node_count();
}

void Trajectory::pad_burns_to_node_count()
{
    const std::size_t nJunctions = _segments.empty() ? 0 : _segments.size() - 1;
    if (_burns.size() > nJunctions) {
        throw std::invalid_argument(
            "Trajectory has " + std::to_string(_burns.size()) + " junction burns but only " + std::to_string(nJunctions) + " junctions."
        );
    }

    // Missing burns are zero
    _burns.resize(nJunctions);
}

Trajectory Trajectory::ballistic(
    astro::Integrator& integrator,
    astro::Vehicle& vehicle,
    const State& initialState,
    const Time& propTime,
    std::size_t nSegments,
    std::size_t nSubsegmentsPerSegment,
    const DeltaV& initialBurn
)
{
    std::vector<Segment> segments;
    segments.reserve(nSegments);

    State segmentState     = initialState;
    const Time segmentTime = propTime / nSegments;
    for (std::size_t ii = 0; ii < nSegments; ++ii) {
        Segment segment(
            SegmentSettings{
                .nSubsegments = nSubsegmentsPerSegment, .isForward = true, .duration = segmentTime, .subsegBurns = {}, .seedState = segmentState }
        );
        segment.propagate(integrator, vehicle, (ii == 0) ? initialBurn : DeltaV{});

        // Chain the next seed from the pre-burn state at this segment's last node so every junction is continuous
        segmentState = segment.get_final_node().get_state_in();
        segments.emplace_back(std::move(segment));
    }
    return Trajectory(segments, initialBurn);
}

astro::StateHistory Trajectory::propagate_segment(std::size_t index, astro::Integrator& integrator, astro::Vehicle& vehicle, bool store)
{
    // Junction k sits between segments k and k + 1 and carries _burns[k]
    const DeltaV& initialBurn = (index == 0) ? _initialBurn : _burns[index - 1];
    const DeltaV& finalBurn   = (index + 1 == _segments.size()) ? _finalBurn : _burns[index];
    return _segments[index].propagate(integrator, vehicle, initialBurn, finalBurn, store);
}

astro::StateHistory Trajectory::propagate(astro::Integrator& integrator, astro::Vehicle& vehicle, bool store)
{
    astro::StateHistory history;
    for (std::size_t ii = 0; ii < _segments.size(); ++ii) {
        const auto segmentHistory = propagate_segment(ii, integrator, vehicle, store);
        if (store) { history.insert(segmentHistory); }
    }
    return history;
}

std::vector<astro::StateHistory> Trajectory::propagate_segments(astro::Integrator& integrator, astro::Vehicle& vehicle)
{
    std::vector<astro::StateHistory> histories;
    histories.reserve(_segments.size());
    for (std::size_t ii = 0; ii < _segments.size(); ++ii) {
        histories.push_back(propagate_segment(ii, integrator, vehicle, true));
    }
    return histories;
}

std::size_t Trajectory::get_id() const { return _id; }

const std::vector<Segment>& Trajectory::get_segments() const { return _segments; }

const State& Trajectory::get_initial_state() const { return _segments.front().get_initial_state(); }

const State& Trajectory::get_final_state() const { return _segments.back().get_final_state(); }

OptionalRef<const Segment> Trajectory::get_segment(std::size_t id) const
{
    for (const auto& segment : _segments) {
        if (segment.get_id() == id) { return segment; }
    }
    return std::nullopt;
}

OptionalRef<Segment> Trajectory::get_segment(std::size_t id)
{
    for (auto& segment : _segments) {
        if (segment.get_id() == id) { return segment; }
    }
    return std::nullopt;
}

OptionalRef<const Subsegment> Trajectory::get_subsegment(std::size_t id) const
{
    for (const auto& segment : _segments) {
        auto subsegment = segment.get_subsegment(id);
        if (subsegment) { return subsegment; }
    }
    return std::nullopt;
}

OptionalRef<Subsegment> Trajectory::get_subsegment(std::size_t id)
{
    for (auto& segment : _segments) {
        auto subsegment = segment.get_subsegment(id);
        if (subsegment) { return subsegment; }
    }
    return std::nullopt;
}

OptionalRef<const Node> Trajectory::get_node(std::size_t id) const
{
    for (const auto& segment : _segments) {
        const auto node = segment.get_node(id);
        if (node) { return node; }
    }
    return std::nullopt;
}

OptionalRef<Node> Trajectory::get_node(std::size_t id)
{
    for (auto& segment : _segments) {
        auto node = segment.get_node(id);
        if (node) { return node; }
    }
    return std::nullopt;
}

OptionalRef<const State> Trajectory::get_state(std::size_t id) const
{
    for (const auto& segment : _segments) {
        const auto state = segment.get_state(id);
        if (state) { return state; }
    }
    return std::nullopt;
}

OptionalRef<State> Trajectory::get_state(std::size_t id)
{
    for (auto& segment : _segments) {
        auto state = segment.get_state(id);
        if (state) { return state; }
    }
    return std::nullopt;
}

} // namespace sims_flanagan
} // namespace hermes
} // namespace astrea