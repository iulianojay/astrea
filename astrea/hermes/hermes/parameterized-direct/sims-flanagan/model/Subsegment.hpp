/**
 * @file Subsegment.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Header file for the Subsegment module
 * @date 2026-04-24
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
#include <utilities/IdProvider.hpp>

#include <hermes/parameterized-direct/sims-flanagan/model/DeltaV.hpp>
#include <hermes/parameterized-direct/sims-flanagan/model/Node.hpp>
#include <hermes/parameterized-direct/sims-flanagan/model/State.hpp>
#include <hermes/types/typedefs.hpp>

namespace astrea {
namespace hermes {
namespace sims_flanagan {

/**
 * @brief A class representing a subsegment of a Sims-Flanagan trajectory, consisting of an initial node and a final node
 *
 * The subsegment is a single ballistic arc between the exiting state of its initial node and the entering state of its
 * final node. It can be propagated forward (from the initial node) or backward (from the final node).
 */
class Subsegment {
  public:
    /**
     * @brief Construct a new, forward-propagating Subsegment object with default nodes and zero time of flight
     */
    Subsegment();

    /**
     * @brief Construct a new, forward-propagating Subsegment object from existing nodes
     *
     * The time of flight is the epoch of the final node's entering state minus the epoch of the initial node's exiting
     * state.
     *
     * @param initialNode The initial node of the subsegment
     * @param finalNode The final node of the subsegment (default-constructed if omitted)
     */
    Subsegment(const Node& initialNode, const Node& finalNode = {});

    /**
     * @brief Default destructor for the Subsegment class
     */
    ~Subsegment() = default;

    /**
     * @brief Create a new, propagated, forward Subsegment object representing a ballistic trajectory (no burns)
     *
     * @param integrator The integrator to use for propagating the trajectory
     * @param vehicle The vehicle to use for propagating the trajectory
     * @param initialState The state at the initial node
     * @param timeOfFlight The time of flight for the subsegment
     * @return Subsegment A new, propagated Subsegment object representing a ballistic trajectory
     */
    static Subsegment ballistic(astro::Integrator& integrator, astro::Vehicle& vehicle, const State& initialState, const Time& timeOfFlight);

    /**
     * @brief Propagate the subsegment, optionally storing the full state history.
     *
     * Node states are always expressed in forward time: state_out = state_in + burn. The ballistic arc runs between
     * initial_node.state_out and final_node.state_in.
     *
     * Forward subsegments are seeded with initial_node.state_in (pre-burn) and propagated forward in time. Backward
     * subsegments are seeded with final_node.state_out (post-burn) and propagated backward in time. In both cases the seed
     * is the state on the side of the seed node that the propagation does not cross. Both nodes are rebuilt, so their
     * identifiers (and those of their states) change on every call.
     *
     * @param integrator The integrator to use for propagating the trajectory
     * @param vehicle The vehicle to use for propagating the trajectory
     * @param seedState The pre-burn state at the initial node (forward) or the post-burn state at the final node (backward)
     * @param timeOfFlight The (positive) time of flight for the subsegment arc
     * @param initialBurn Burn applied at the initial node (default zero)
     * @param finalBurn Burn applied at the final node (default zero)
     * @param store When false (default) skips intermediate state storage; when true returns the full history
     * @return astro::StateHistory The state history (empty when store is false)
     */
    astro::StateHistory propagate(
        astro::Integrator& integrator,
        astro::Vehicle& vehicle,
        const State& seedState,
        const Time& timeOfFlight,
        const DeltaV& initialBurn = {},
        const DeltaV& finalBurn   = {},
        bool store                = false
    );

    /**
     * @brief Get the unique identifier for this Subsegment instance
     *
     * @return std::size_t The unique identifier for this Subsegment instance
     */
    std::size_t get_id() const;

    /**
     * @brief Set the initial node of the subsegment
     *
     * @param node The initial node to set for the subsegment
     */
    void set_initial_node(const Node& node);

    /**
     * @brief Set the final node of the subsegment
     *
     * @param node The final node to set for the subsegment
     */
    void set_final_node(const Node& node);

    /**
     * @brief Set the direction the subsegment is propagated in by the next call to propagate
     *
     * @param isForward Whether the subsegment is forward-propagating (true) or backward-propagating (false)
     */
    void set_direction(bool isForward);

    /**
     * @brief Get the initial node of the subsegment
     *
     * @return const Node& The initial node of the subsegment
     */
    const Node& get_initial_node() const;

    /**
     * @brief Get the final node of the subsegment
     *
     * @return const Node& The final node of the subsegment
     */
    const Node& get_final_node() const;

    /**
     * @brief Get the subsegment time of flight
     *
     * @return const Time& The time of flight for the subsegment
     */
    const Time& get_time_of_flight() const;

    /**
     * @brief Check if the subsegment is forward-propagating
     *
     * @return true If the subsegment is forward-propagating
     * @return false If the subsegment is backward-propagating
     */
    bool is_forward() const;

    /**
     * @brief Get the initial state of the subsegment (pre-burn state at the initial node)
     *
     * @return const State& The initial state of the subsegment
     */
    const State& get_initial_state() const;

    /**
     * @brief Get the final state of the subsegment (post-burn state at the final node)
     *
     * @return const State& The final state of the subsegment
     */
    const State& get_final_state() const;

    /**
     * @brief Get the node with the given ID
     *
     * @param id The unique identifier of the node to retrieve
     * @return OptionalRef<const Node> An optional reference to the node with the given ID, or std::nullopt if no such node exists
     */
    OptionalRef<const Node> get_node(std::size_t id) const;

    /**
     * @brief Get the node with the given ID
     *
     * @param id The unique identifier of the node to retrieve
     * @return OptionalRef<Node> An optional reference to the node with the given ID, or std::nullopt if no such node exists
     */
    OptionalRef<Node> get_node(std::size_t id);

    /**
     * @brief Get the state with the given ID from either node of the subsegment
     *
     * @param id The unique identifier of the state to retrieve
     * @return OptionalRef<const State> An optional reference to the state with the given ID, or std::nullopt if no such state exists
     */
    OptionalRef<const State> get_state(std::size_t id) const;

    /**
     * @brief Get the state with the given ID from either node of the subsegment
     *
     * @param id The unique identifier of the state to retrieve
     * @return OptionalRef<State> An optional reference to the state with the given ID, or std::nullopt if no such state exists
     */
    OptionalRef<State> get_state(std::size_t id);

  private:
    std::size_t _id;    //!< Unique identifier for this Subsegment instance
    Node _initialNode;  //!< The initial node of the subsegment
    Node _finalNode;    //!< The final node of the subsegment
    bool _isForward;    //!< Whether the subsegment is forward-propagating (true) or backward-propagating (false)
    Time _timeOfFlight; //!< The (positive) time of flight of the subsegment arc
};

} // namespace sims_flanagan
} // namespace hermes
} // namespace astrea