/**
 * @file channels.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Thrust channels of the mean-element targeter: arc pairs that each mainly move one mean element
 * @date 2026-12-31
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

#include <array>
#include <cstddef>
#include <string>
#include <vector>

#include <astro/astro.hpp>
#include <units/units.hpp>

namespace astrea {
namespace hermes {
namespace mean_elements {

/**
 * @brief A thrust channel: a symmetric pair of arcs that mainly moves one mean element
 *
 * A channel fired with a positive sign uses the directions below; a negative sign reverses both arcs. Symmetric pairs
 * cancel each other's first-order effect on the other elements of a near-circular orbit.
 */
enum class ThrustChannel : std::size_t {
    SEMIMAJOR_AXIS,     //!< In-track, same sign, at both antinodes: raises the semimajor axis
    NODAL_ECCENTRICITY, //!< In-track, + at the ascending node and - at the descending node: moves e along the node line
    TRANSVERSE_ECCENTRICITY, //!< In-track, + at the north antinode and - at the south: moves e across the node line
    INCLINATION,    //!< Cross-track, + at the ascending node and - at the descending node: raises the inclination
    RIGHT_ASCENSION //!< Cross-track, + at the north antinode and - at the south: moves the node
};

//! Every thrust channel, in order
inline constexpr std::array<ThrustChannel, 5> ALL_CHANNELS = { ThrustChannel::SEMIMAJOR_AXIS,
                                                               ThrustChannel::NODAL_ECCENTRICITY,
                                                               ThrustChannel::TRANSVERSE_ECCENTRICITY,
                                                               ThrustChannel::INCLINATION,
                                                               ThrustChannel::RIGHT_ASCENSION };

/**
 * @brief Get a channel's name
 *
 * @param channel The channel
 * @return std::string The name
 */
std::string get_channel_name(ThrustChannel channel);

/**
 * @brief Build the arc pair a channel fires
 *
 * @param channel The channel
 * @param isPositive Whether to fire the channel's positive sense (otherwise both arcs are reversed)
 * @param thrustAcceleration The thrust acceleration while an arc is on
 * @param arcHalfWidth The half-width of each arc
 * @return std::vector<astro::ThrustArc> The two arcs
 */
std::vector<astro::ThrustArc>
    build_channel_arcs(ThrustChannel channel, bool isPositive, const Acceleration& thrustAcceleration, const Angle& arcHalfWidth);

/**
 * @brief Get the fraction of an orbit a channel thrusts for
 *
 * @param arcHalfWidth The half-width of each arc
 * @return Unitless The thrusting fraction of a revolution: two arcs of 2 w each, 2 w / pi
 */
Unitless compute_thrust_fraction(const Angle& arcHalfWidth);

} // namespace mean_elements
} // namespace hermes
} // namespace astrea
