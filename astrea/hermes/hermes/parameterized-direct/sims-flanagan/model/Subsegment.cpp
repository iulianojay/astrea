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

#include <hermes/parameterized-direct/sims-flanagan/model/Subsegment.hpp>

namespace astrea {
namespace hermes {
namespace sims_flanagan {

Subsegment::Subsegment() :
    _id(utilities::IdProvider::get_next_id<"SimsFlanagan">()),
    _isForward(true),
    _timeOfFlight(Time::zero())
{
}

Subsegment::Subsegment(const Node& initialNode, const Node& finalNode) :
    _id(utilities::IdProvider::get_next_id<"SimsFlanagan">()),
    _initialNode(initialNode),
    _finalNode(finalNode),
    _isForward(true),
    _timeOfFlight(finalNode.get_state_in().get_state().get_epoch() - initialNode.get_state_out().get_state().get_epoch())
{
}

Subsegment Subsegment::ballistic(astro::Integrator& integrator, astro::Vehicle& vehicle, const State& initialState, const Time& timeOfFlight)
{
    Subsegment subsegment;
    subsegment.propagate(integrator, vehicle, initialState, timeOfFlight);
    return subsegment;
}

astro::StateHistory Subsegment::propagate(
    astro::Integrator& integrator,
    astro::Vehicle& vehicle,
    const State& seedState,
    const Time& timeOfFlight,
    const DeltaV& initialBurn,
    const DeltaV& finalBurn,
    bool store
)
{
    // The seed node's state on the side the arc departs from
    const State arcStart = _isForward ? seedState + initialBurn : seedState - finalBurn;
    const Time propTime  = _isForward ? timeOfFlight : -timeOfFlight;

    // A backward history is in time order, so its earliest state is the end of the arc
    astro::StateHistory history;
    State arcEnd;
    if (store) {
        history = integrator.propagate(arcStart.get_state(), propTime, vehicle);
        arcEnd  = _isForward ? history.last() : history.first();
    }
    else {
        arcEnd = integrator.propagate_no_storage(arcStart.get_state(), propTime, vehicle);
    }

    // Rebuild both nodes in forward time (state_out = state_in + burn) whichever way the arc was flown
    if (_isForward) {
        _initialNode = Node(seedState, arcStart);
        _finalNode   = Node(arcEnd, arcEnd + finalBurn);
    }
    else {
        _initialNode = Node(arcEnd - initialBurn, arcEnd);
        _finalNode   = Node(arcStart, seedState);
    }
    _timeOfFlight = timeOfFlight;


    return history;
}

std::size_t Subsegment::get_id() const { return _id; }

void Subsegment::set_initial_node(const Node& node) { _initialNode = node; }

void Subsegment::set_final_node(const Node& node) { _finalNode = node; }

void Subsegment::set_direction(bool isForward) { _isForward = isForward; }

bool Subsegment::is_forward() const { return _isForward; }

const Time& Subsegment::get_time_of_flight() const { return _timeOfFlight; }

const Node& Subsegment::get_initial_node() const { return _initialNode; }

const Node& Subsegment::get_final_node() const { return _finalNode; }

const State& Subsegment::get_initial_state() const { return _initialNode.get_state_in(); }

const State& Subsegment::get_final_state() const { return _finalNode.get_state_out(); }

OptionalRef<const Node> Subsegment::get_node(std::size_t id) const
{
    if (_initialNode.get_id() == id) { return _initialNode; }
    else if (_finalNode.get_id() == id) {
        return _finalNode;
    }
    return std::nullopt;
}

OptionalRef<Node> Subsegment::get_node(std::size_t id)
{
    if (_initialNode.get_id() == id) { return _initialNode; }
    else if (_finalNode.get_id() == id) {
        return _finalNode;
    }
    return std::nullopt;
}

OptionalRef<const State> Subsegment::get_state(std::size_t id) const
{
    const auto state0 = _initialNode.get_state(id);
    if (state0) { return state0; }

    const auto statef = _finalNode.get_state(id);
    if (statef) { return statef; }

    return std::nullopt;
}

OptionalRef<State> Subsegment::get_state(std::size_t id)
{
    auto state0 = _initialNode.get_state(id);
    if (state0) { return state0; }

    auto statef = _finalNode.get_state(id);
    if (statef) { return statef; }

    return std::nullopt;
}

} // namespace sims_flanagan
} // namespace hermes
} // namespace astrea