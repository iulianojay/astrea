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

#include <hermes/parameterized-direct/mean-elements/channels.hpp>

#include <numbers>
#include <stdexcept>

namespace astrea {
namespace hermes {
namespace mean_elements {

using mp_units::one;
using mp_units::si::unit_symbols::rad;

namespace {

using RicDirection = astro::Direction<astro::frames::dynamic::ric>;

/**
 * @brief Build one arc
 *
 * @param centre Where the arc is centred
 * @param halfWidth The arc half-width
 * @param acceleration The thrust acceleration
 * @param inTrack The in-track component of the direction
 * @param crossTrack The cross-track component of the direction
 * @return astro::ThrustArc The arc
 */
astro::ThrustArc build_arc(astro::ArcCentre centre, const Angle& halfWidth, const Acceleration& acceleration, double inTrack, double crossTrack)
{
    return astro::ThrustArc{ .centre       = centre,
                             .halfWidth    = halfWidth,
                             .acceleration = acceleration,
                             .direction    = RicDirection{ 0.0 * one, inTrack * one, crossTrack * one } };
}

} // namespace

std::string get_channel_name(ThrustChannel channel)
{
    switch (channel) {
        case ThrustChannel::SEMIMAJOR_AXIS: return "semimajor axis";
        case ThrustChannel::NODAL_ECCENTRICITY: return "nodal eccentricity";
        case ThrustChannel::TRANSVERSE_ECCENTRICITY: return "transverse eccentricity";
        case ThrustChannel::INCLINATION: return "inclination";
        case ThrustChannel::RIGHT_ASCENSION: return "right ascension";
        default: throw std::invalid_argument("Unknown thrust channel.");
    }
}

std::vector<astro::ThrustArc>
    build_channel_arcs(ThrustChannel channel, bool isPositive, const Acceleration& thrustAcceleration, const Angle& arcHalfWidth)
{
    using astro::ArcCentre;
    const double sign = isPositive ? 1.0 : -1.0;
    switch (channel) {
        case ThrustChannel::SEMIMAJOR_AXIS:
            return { build_arc(ArcCentre::NORTH_ANTINODE, arcHalfWidth, thrustAcceleration, sign, 0.0),
                     build_arc(ArcCentre::SOUTH_ANTINODE, arcHalfWidth, thrustAcceleration, sign, 0.0) };
        case ThrustChannel::NODAL_ECCENTRICITY:
            return { build_arc(ArcCentre::ASCENDING_NODE, arcHalfWidth, thrustAcceleration, sign, 0.0),
                     build_arc(ArcCentre::DESCENDING_NODE, arcHalfWidth, thrustAcceleration, -sign, 0.0) };
        case ThrustChannel::TRANSVERSE_ECCENTRICITY:
            return { build_arc(ArcCentre::NORTH_ANTINODE, arcHalfWidth, thrustAcceleration, sign, 0.0),
                     build_arc(ArcCentre::SOUTH_ANTINODE, arcHalfWidth, thrustAcceleration, -sign, 0.0) };
        case ThrustChannel::INCLINATION:
            return { build_arc(ArcCentre::ASCENDING_NODE, arcHalfWidth, thrustAcceleration, 0.0, sign),
                     build_arc(ArcCentre::DESCENDING_NODE, arcHalfWidth, thrustAcceleration, 0.0, -sign) };
        case ThrustChannel::RIGHT_ASCENSION:
            return { build_arc(ArcCentre::NORTH_ANTINODE, arcHalfWidth, thrustAcceleration, 0.0, sign),
                     build_arc(ArcCentre::SOUTH_ANTINODE, arcHalfWidth, thrustAcceleration, 0.0, -sign) };
        default: throw std::invalid_argument("Unknown thrust channel.");
    }
}

Unitless compute_thrust_fraction(const Angle& arcHalfWidth) { return 2.0 * arcHalfWidth / (std::numbers::pi * rad); }

} // namespace mean_elements
} // namespace hermes
} // namespace astrea
