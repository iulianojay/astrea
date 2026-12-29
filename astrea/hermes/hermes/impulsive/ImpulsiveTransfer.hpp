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

#include <hermes/impulsive/Conic.hpp>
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

    const std::string& get_name() const { return _name; }
    const GravParam& get_mu() const { return _mu; }
    const std::vector<ImpulsiveBurn>& get_burns() const { return _burns; }
    const std::vector<CoastArc>& get_coasts() const { return _coasts; }

    /**
     * @brief The sum of the burn magnitudes
     */
    Velocity get_total_delta_v() const;

    /**
     * @brief The time from the initial state to the final state
     */
    Time get_duration() const;

    /**
     * @brief The state at the start of the first coast
     */
    astro::State get_initial_state() const;

    /**
     * @brief The state at the end of the last coast
     */
    astro::State get_final_state() const;

    /**
     * @brief Sample the transfer analytically (two-body), including the states either side of every burn
     *
     * @param step The sampling interval along each coast
     * @return astro::StateHistory The sampled states, in epoch order
     */
    astro::StateHistory sample_states(const Time& step) const;

    /**
     * @brief Inverse transform: express the transfer in the shared trajectory format
     *
     * Every coast with non-zero duration becomes one forward ballistic arc, in its own segment, with analytic
     * (two-body) boundary states. Every burn becomes an impulse at the matching boundary; burns separated by a
     * zero-length coast are at the same place and time, so they are summed into one impulse.
     *
     * @return hermes::Trajectory The shared trajectory
     * @throws std::invalid_argument If the transfer has no coast with non-zero duration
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
