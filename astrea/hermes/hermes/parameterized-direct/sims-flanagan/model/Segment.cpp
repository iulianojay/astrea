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

#include <hermes/parameterized-direct/sims-flanagan/model/Segment.hpp>

#include <stdexcept>
#include <string>

namespace astrea {
namespace hermes {
namespace sims_flanagan {

Segment::Segment(const std::vector<Subsegment>& subsegments, const std::vector<DeltaV>& burns, const Time& duration, bool isForward) :
    _id(utilities::IdProvider::get_next_id<"SimsFlanagan">()),
    _subsegments(subsegments),
    _burns(burns),
    _isForward(isForward),
    _duration(duration)
{
    pad_burns_to_node_count();
}

Segment::Segment(const SegmentSettings& settings) :
    _id(utilities::IdProvider::get_next_id<"SimsFlanagan">()),
    _burns(settings.subsegBurns),
    _isForward(settings.isForward),
    _duration(settings.duration)
{
    if (settings.nSubsegments == 0) { throw std::invalid_argument("Segment must have at least one subsegment."); }

    // Only the seed node is meaningful until the segment is propagated
    _subsegments.reserve(settings.nSubsegments);
    for (std::size_t ii = 0; ii < settings.nSubsegments; ++ii) {
        _subsegments.emplace_back();
        _subsegments.back().set_direction(_isForward);
    }

    if (_isForward) { _subsegments.front().set_initial_node(Node(settings.seedState)); }
    else {
        _subsegments.back().set_final_node(Node(settings.seedState));
    }

    pad_burns_to_node_count();
}

void Segment::pad_burns_to_node_count()
{
    const std::size_t nInternalNodes = _subsegments.empty() ? 0 : _subsegments.size() - 1;
    if (_burns.size() > nInternalNodes) {
        throw std::invalid_argument(
            "Segment has " + std::to_string(_burns.size()) + " burns but only " + std::to_string(nInternalNodes) + " internal nodes."
        );
    }

    // Missing burns are zero
    _burns.resize(nInternalNodes);
}

Segment Segment::ballistic(astro::Integrator& integrator, astro::Vehicle& vehicle, const State& initialState, const Time& segmentTime, std::size_t nSubsegments)
{
    Segment segment(
        SegmentSettings{ .nSubsegments = nSubsegments, .isForward = true, .duration = segmentTime, .subsegBurns = {}, .seedState = initialState }
    );
    segment.propagate(integrator, vehicle);
    return segment;
}

astro::StateHistory
    Segment::propagate(astro::Integrator& integrator, astro::Vehicle& vehicle, const DeltaV& initialBurn, const DeltaV& finalBurn, bool store)
{
    if (_subsegments.empty()) { throw std::runtime_error("Segment has no subsegments to propagate."); }
    else if (mp_units::abs(_duration) <= 1.0 * mp_units::si::unit_symbols::ms) {
        throw std::runtime_error("Segment has zero duration.");
    }

    astro::StateHistory history;
    const std::size_t N     = _subsegments.size();
    const Time timeOfFlight = _duration / N;

    // Copy, since propagating the seed subsegment rebuilds the node holding it
    State currentState = get_seed_state();
    for (std::size_t step = 0; step < N; ++step) {
        const std::size_t ii = _isForward ? step : (N - 1 - step);
        auto& subsegment     = _subsegments[ii];

        // Node ii sits between subsegments ii - 1 and ii; internal node k carries _burns[k - 1]
        const DeltaV& iBurn = (ii == 0) ? initialBurn : _burns[ii - 1];
        const DeltaV& fBurn = (ii + 1 == N) ? finalBurn : _burns[ii];

        subsegment.set_direction(_isForward);
        const auto subsegmentHistory = subsegment.propagate(integrator, vehicle, currentState, timeOfFlight, iBurn, fBurn, store);
        if (store) { history.insert(subsegmentHistory); }

        // Seed the next subsegment with the shared node's state on the side not yet crossed by its burn
        currentState = _isForward ? subsegment.get_final_node().get_state_in() : subsegment.get_initial_node().get_state_out();
    }
    return history;
}

std::size_t Segment::get_id() const { return _id; }

const std::vector<Subsegment>& Segment::get_subsegments() const { return _subsegments; }

const Time& Segment::get_duration() const { return _duration; }

const State& Segment::get_seed_state() const
{
    return _isForward ? _subsegments.front().get_initial_node().get_state_in() :
                        _subsegments.back().get_final_node().get_state_out();
}

const Node& Segment::get_initial_node() const { return _subsegments.front().get_initial_node(); }

const Node& Segment::get_final_node() const { return _subsegments.back().get_final_node(); }

const State& Segment::get_initial_state() const { return _subsegments.front().get_initial_state(); }

const State& Segment::get_final_state() const { return _subsegments.back().get_final_state(); }

OptionalRef<const Subsegment> Segment::get_subsegment(std::size_t id) const
{
    for (const auto& subsegment : _subsegments) {
        if (subsegment.get_id() == id) { return subsegment; }
    }
    return std::nullopt;
}

OptionalRef<Subsegment> Segment::get_subsegment(std::size_t id)
{
    for (auto& subsegment : _subsegments) {
        if (subsegment.get_id() == id) { return subsegment; }
    }
    return std::nullopt;
}

OptionalRef<const Node> Segment::get_node(std::size_t id) const
{
    for (const auto& subsegment : _subsegments) {
        const auto node = subsegment.get_node(id);
        if (node) { return node; }
    }
    return std::nullopt;
}

OptionalRef<Node> Segment::get_node(std::size_t id)
{
    for (auto& subsegment : _subsegments) {
        auto node = subsegment.get_node(id);
        if (node) { return node; }
    }
    return std::nullopt;
}

OptionalRef<const State> Segment::get_state(std::size_t id) const
{
    for (const auto& subsegment : _subsegments) {
        const auto state = subsegment.get_state(id);
        if (state) { return state; }
    }
    return std::nullopt;
}

OptionalRef<State> Segment::get_state(std::size_t id)
{
    for (auto& subsegment : _subsegments) {
        auto state = subsegment.get_state(id);
        if (state) { return state; }
    }
    return std::nullopt;
}

const std::vector<DeltaV>& Segment::get_burns() const { return _burns; }

bool Segment::is_forward() const { return _isForward; }

} // namespace sims_flanagan
} // namespace hermes
} // namespace astrea