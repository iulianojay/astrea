/**
 * @file Node.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Header file for the Node module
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

#include <astro/astro.hpp>
#include <units/units.hpp>
#include <utilities/IdProvider.hpp>

#include <hermes/parameterized-direct/sims-flanagan/model/State.hpp>
#include <hermes/types/typedefs.hpp>

namespace astrea {
namespace hermes {
namespace sims_flanagan {

/**
 * @brief A class representing a node in the Sims-Flanagan trajectory
 *
 * A node is an instant at which an impulsive burn may be applied. It stores the state entering the node (pre-burn) and
 * the state exiting the node (post-burn), always in forward time, so state_out = state_in + burn.
 */
class Node {
  public:
    /**
     * @brief Construct a new Node object with no burn, so the entering and exiting states are identical
     *
     * @param state The state of the node, used as both the entering and exiting state
     */
    Node(const State& state = {});

    /**
     * @brief Construct a new Node object from its entering and exiting states
     *
     * @param stateIn The state of the trajectory entering the node (pre-burn)
     * @param stateOut The state of the trajectory exiting the node (post-burn)
     */
    Node(const State& stateIn, const State& stateOut);

    /**
     * @brief Default destructor for the Node class
     */
    ~Node() = default;

    /**
     * @brief Get the unique identifier for this Node instance
     *
     * @return std::size_t The unique identifier for this Node instance
     */
    std::size_t get_id() const;

    /**
     * @brief Get the state of the trajectory entering the node
     *
     * @return const State& The state of the trajectory entering the node (pre-burn)
     */
    const State& get_state_in() const;

    /**
     * @brief Get the state of the trajectory exiting the node
     *
     * @return const State& The state of the trajectory exiting the node (post-burn)
     */
    const State& get_state_out() const;

    /**
     * @brief Get the entering or exiting state of the node with the given ID
     *
     * @param id The unique identifier of the state to retrieve
     * @return OptionalRef<const State> An optional reference to the state with the given ID, or std::nullopt if no such state exists
     */
    OptionalRef<const State> get_state(std::size_t id) const;

    /**
     * @brief Get the entering or exiting state of the node with the given ID
     *
     * @param id The unique identifier of the state to retrieve
     * @return OptionalRef<State> An optional reference to the state with the given ID, or std::nullopt if no such state exists
     */
    OptionalRef<State> get_state(std::size_t id);

  private:
    std::size_t _id; //!< Unique identifier for this Node instance
    State _stateIn;  //!< The state of the trajectory entering the node (pre-burn)
    State _stateOut; //!< The state of the trajectory exiting the node (post-burn)
};

} // namespace sims_flanagan
} // namespace hermes
} // namespace astrea