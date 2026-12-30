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

#include <hermes/secular/node_crossings.hpp>

#include <numbers>
#include <stdexcept>

#include <mp-units/math.h>
#include <mp-units/systems/si/math.h>

#include <astro/utilities/conversions.hpp>

namespace astrea {
namespace hermes {
namespace secular {

using mp_units::si::unit_symbols::mm;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;

namespace {

using PrimaryCartesian = astro::Cartesian<astro::frames::primary>;

// Crossings closer than this are treated as the current one, so the search moves on to the next
const Time MIN_TIME_TO_NODE = 1.0 * s;

// The refinement stops once the out-of-plane position is this small
const Distance NODE_TOLERANCE = 1.0 * mm;

// Newton steps on the out-of-plane position converge in two or three steps from the Keplerian prediction
constexpr int MAX_REFINEMENT_STEPS = 20;

} // namespace

NodeCrossing describe_node_crossing(const astro::State& state, const GravParam& mu)
{
    const PrimaryCartesian cartesian = state.in_element_set<PrimaryCartesian>();
    const astro::Keplerian<astro::frames::primary> osculating(cartesian, mu);
    const astro::MeanKeplerian<astro::frames::primary, astro::MeanElementTheory::BROUWER> mean(osculating, mu);

    // The node's inertial longitude, less the Earth's rotation angle, is its Earth-fixed longitude
    const auto& position          = cartesian.get_position();
    const Angle inertialLongitude = mp_units::si::atan2(position[1], position[0]);
    return NodeCrossing{ .state              = state,
                         .meanSemimajorAxis  = mean.get_semimajor(),
                         .meanInclination    = mean.get_inclination(),
                         .meanRightAscension = mean.get_right_ascension(),
                         .nodeLongitude      = astro::wrap_angle(inertialLongitude - state.get_epoch().gmst()) };
}

NodeCrossing
    find_next_ascending_node(const astro::State& state, astro::Integrator& integrator, const astro::Spacecraft& spacecraft, const GravParam& mu)
{
    const astro::Vehicle vehicle(spacecraft);

    // Predict the crossing from the osculating argument of latitude and mean motion
    const astro::Keplerian<astro::frames::primary> osculating(state.in_element_set<PrimaryCartesian>(), mu);
    const Distance& semimajorAxis = osculating.get_semimajor();
    const auto meanMotion         = mp_units::sqrt(mu / (semimajorAxis * semimajorAxis * semimajorAxis));
    const Angle argumentOfLatitude = astro::wrap_angle(osculating.get_argument_of_perigee() + osculating.get_true_anomaly());
    Time timeToNode = (2.0 * std::numbers::pi * rad - argumentOfLatitude) / (meanMotion * rad);
    if (timeToNode < MIN_TIME_TO_NODE) { timeToNode += 2.0 * std::numbers::pi / meanMotion; }
    astro::State crossing = integrator.propagate_no_storage(state, timeToNode, vehicle);

    // Refine on the out-of-plane position: z = 0 with z increasing
    for (int step = 0; step < MAX_REFINEMENT_STEPS; ++step) {
        const PrimaryCartesian cartesian = crossing.in_element_set<PrimaryCartesian>();
        const Distance height            = cartesian.get_position()[2];
        if (mp_units::abs(height) <= NODE_TOLERANCE) { return describe_node_crossing(crossing, mu); }
        crossing = integrator.propagate_no_storage(crossing, -height / cartesian.get_velocity()[2], vehicle);
    }
    throw std::runtime_error("The ascending node crossing did not converge.");
}

} // namespace secular
} // namespace hermes
} // namespace astrea
