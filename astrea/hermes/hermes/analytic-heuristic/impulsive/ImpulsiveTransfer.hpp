/**
 * @file ImpulsiveTransfer.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief A sequence of impulsive burns and the two-body coast arcs between them
 * @date 2026-12-29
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

#include <string>
#include <vector>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/analytic-heuristic/impulsive/Conic.hpp>
#include <hermes/trajectory/Trajectory.hpp>

namespace astrea {
namespace hermes {
namespace impulsive {

/**
 * @brief What an impulsive burn does
 */
enum class BurnPurpose {
    SHAPE_CHANGE,           //!< Changes the orbit's size, shape or in-plane orientation only
    PLANE_CHANGE,           //!< Rotates the orbit plane only (speed and flight-path angle unchanged)
    SHAPE_AND_PLANE_CHANGE, //!< Both of the above in one burn
    PHASING_ENTRY,          //!< Enters a phasing orbit (possibly combined with the arrival burn)
    PHASING_EXIT            //!< Leaves the phasing orbit onto the target orbit
};

/**
 * @brief Get a short human-readable name for a burn purpose
 *
 * @param purpose The burn purpose
 * @return std::string The name, e.g. "plane change" ("unknown" for an out-of-range value)
 */
std::string to_string(BurnPurpose purpose);

/**
 * @brief A single impulsive burn
 */
struct ImpulsiveBurn {
    astro::Date epoch;                                    //!< When the burn is applied
    astro::Cartesian<astro::frames::primary> stateBefore; //!< The state immediately before the burn
    astro::Cartesian<astro::frames::primary> stateAfter;  //!< The state immediately after the burn
    astro::VelocityVector<astro::frames::primary> deltaV; //!< The burn (stateAfter velocity - stateBefore velocity)
    BurnPurpose purpose;                                  //!< What the burn does
    Angle planeChange;               //!< The angle between the orbit planes before and after the burn
    bool limitedByMaxDeltaV = false; //!< Whether the burn was clipped to the per-burn delta-v limit
};

/**
 * @brief Describe a burn: its purpose, plus "(limited)" when it was clipped to the per-burn delta-v limit
 *
 * @param burn The burn to describe
 * @return std::string The description, e.g. "shape change (limited)"
 */
std::string describe_burn(const ImpulsiveBurn& burn);

/**
 * @brief An unpowered two-body arc
 */
struct CoastArc {
    astro::Date start;                                     //!< When the coast starts
    Time duration;                                         //!< How long the coast lasts (may be zero)
    astro::Cartesian<astro::frames::primary> initialState; //!< The state at the start of the coast
    astro::Keplerian<astro::frames::primary> elements;     //!< Osculating elements at the start of the coast
};

/**
 * @brief A complete impulsive transfer: coast, burn, coast, ..., burn, coast
 *
 * There is always one more coast than burns. Coast k ends where burn k is applied and coast k + 1 starts from the state
 * after it. The first coast starts from the initial state and the last coast ends at the final state; either may have
 * zero duration.
 */
class ImpulsiveTransfer {
  public:
    /**
     * @brief Construct a new ImpulsiveTransfer
     *
     * @param name A description of the transfer strategy
     * @param mu The gravitational parameter of the central body
     * @param coasts The coast arcs (one more than burns)
     * @param burns The burns
     * @throws std::invalid_argument If there is not exactly one more coast than burns
     */
    ImpulsiveTransfer(std::string name, const GravParam& mu, std::vector<CoastArc> coasts, std::vector<ImpulsiveBurn> burns);

    /**
     * @brief Get the description of the transfer strategy
     * @return const std::string& The transfer name
     */
    const std::string& get_name() const { return _name; }

    /**
     * @brief Get the gravitational parameter of the central body
     * @return const GravParam& The gravitational parameter
     */
    const GravParam& get_mu() const { return _mu; }

    /**
     * @brief Get the burns, in time order
     * @return const std::vector<ImpulsiveBurn>& The burns
     */
    const std::vector<ImpulsiveBurn>& get_burns() const { return _burns; }

    /**
     * @brief Get the coast arcs, in time order (one more than burns)
     * @return const std::vector<CoastArc>& The coast arcs
     */
    const std::vector<CoastArc>& get_coasts() const { return _coasts; }

    /**
     * @brief Get the sum of the burn magnitudes
     *
     * @return Velocity The total delta-v
     */
    Velocity get_total_delta_v() const;

    /**
     * @brief Get the time from the initial state to the final state (the sum of the coast durations)
     *
     * @return Time The transfer duration
     */
    Time get_duration() const;

    /**
     * @brief Get the state at the start of the first coast
     *
     * @return astro::State The initial state and its epoch
     */
    astro::State get_initial_state() const;

    /**
     * @brief Get the state at the end of the last coast, propagated analytically (two-body)
     *
     * @return astro::State The final state and its epoch
     * @throws std::invalid_argument If the last coast does not start on a closed orbit
     */
    astro::State get_final_state() const;

    /**
     * @brief Sample the transfer analytically (two-body), including the states either side of every burn
     *
     * Each coast is sampled from its start every step, and its end is always included.
     *
     * @param step The sampling interval along each coast
     * @return astro::StateHistory The sampled states, in epoch order
     * @throws std::invalid_argument If step is not positive, or a coast does not start on a closed orbit
     */
    astro::StateHistory sample_states(const Time& step) const;

    /**
     * @brief Inverse transform: express the transfer in the shared trajectory format
     *
     * Every coast longer than 1 ms becomes one forward ballistic arc, in its own segment, with analytic (two-body)
     * boundary states; shorter coasts are treated as instantaneous. Every burn becomes an impulse at the matching
     * boundary; burns within 1 ms of each other are at the same place and time, so they are summed into one impulse
     * whose label joins their descriptions.
     *
     * @return hermes::Trajectory The shared trajectory
     * @throws std::invalid_argument If the transfer has no coast longer than 1 ms, a coast does not start on a closed
     * orbit, or the resulting arcs and impulses are rejected by hermes::Trajectory
     */
    hermes::Trajectory convert_to_trajectory() const;

  private:
    std::string _name;                 //!< A description of the transfer strategy
    GravParam _mu;                     //!< The gravitational parameter of the central body
    std::vector<CoastArc> _coasts;     //!< The coast arcs (one more than burns)
    std::vector<ImpulsiveBurn> _burns; //!< The burns
};

} // namespace impulsive
} // namespace hermes
} // namespace astrea
