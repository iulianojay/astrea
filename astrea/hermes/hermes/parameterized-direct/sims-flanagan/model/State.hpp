/**
 * @file State.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Header file for the State module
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

namespace astrea {
namespace hermes {
namespace sims_flanagan {

class DeltaV; // forward declaration for operator+/-

/**
 * @brief A class representing the state of the trajectory at a given point in time
 *
 * Wraps an astro::State and gives it a unique identifier so it can be looked up within a trajectory. Burns are applied
 * with operator+ and undone with operator-, which keep the position and epoch and change only the velocity.
 */
class State {
  public:
    /**
     * @brief Construct a new State object
     *
     * @param state The state of the trajectory at a given point in time (default-constructed if omitted)
     */
    State(const astro::State& state = {});

    /**
     * @brief Default destructor for the State class
     */
    ~State() = default;

    /**
     * @brief Get the unique identifier for this State instance
     *
     * @return std::size_t The unique identifier for this State instance
     */
    std::size_t get_id() const;

    /**
     * @brief Get the state of the trajectory at a given point in time
     *
     * @return const astro::State& The state of the trajectory at a given point in time
     */
    const astro::State& get_state() const;

    /**
     * @brief Get the state of the trajectory at a given point in time as a Cartesian state vector
     *
     * The stored element set is converted on every call, so callers that need it repeatedly should keep a copy.
     *
     * @return astro::Cartesian<astro::frames::primary> The state as a Cartesian state vector in the primary frame
     */
    astro::Cartesian<astro::frames::primary> get_cartesian() const;

    /**
     * @brief Apply an impulsive burn, adding the delta-v to the velocity.
     *
     * The result is a new State with a new unique identifier.
     * @param burn The burn to apply
     * @return State The post-burn state at the same epoch
     */
    State operator+(const DeltaV& burn) const;

    /**
     * @brief Undo an impulsive burn, subtracting the delta-v from the velocity.
     * Used when propagating backward in time through a burn node. The result is a new State with a new unique identifier.
     *
     * @param burn The burn to undo
     * @return State The pre-burn state at the same epoch
     */
    State operator-(const DeltaV& burn) const;

  private:
    std::size_t _id;     //!< The unique identifier for this State instance
    astro::State _state; //!< The state of the trajectory at a given point in time
};

} // namespace sims_flanagan
} // namespace hermes
} // namespace astrea