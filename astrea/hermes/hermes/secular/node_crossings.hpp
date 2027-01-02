/**
 * @file node_crossings.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Ascending node crossings: where ground-track and nodal quantities are measured
 * @date 2026-12-30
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
namespace secular {

/**
 * @brief An ascending node crossing, with the mean elements and Earth-fixed longitude measured there
 */
struct NodeCrossing {
    astro::State state;         //!< The osculating state at the crossing
    Distance meanSemimajorAxis; //!< The Brouwer mean semimajor axis
    Angle meanInclination;      //!< The Brouwer mean inclination
    Angle meanRightAscension;   //!< The Brouwer mean right ascension of the ascending node
    Angle nodeLongitude;        //!< The Earth-fixed longitude of the crossing, in [0, 2 pi)
};

/**
 * @brief Describe a state that lies on the ascending node
 *
 * @param state The osculating state at the crossing
 * @param mu The gravitational parameter of the central body
 * @return NodeCrossing The crossing's mean elements and Earth-fixed longitude
 */
NodeCrossing describe_node_crossing(const astro::State& state, const GravParam& mu);

/**
 * @brief Fly a state to its next ascending node crossing with the given dynamics
 *
 * The crossing is first predicted from the osculating argument of latitude, then refined with Newton steps on the
 * out-of-plane position until it is within a millimetre of the equator. Crossings less than a second ahead are skipped
 * in favour of the following one.
 *
 * @param state The state to start from
 * @param integrator The integrator (and force model) to fly with
 * @param spacecraft The spacecraft flown
 * @param mu The gravitational parameter of the central body
 * @return NodeCrossing The next ascending node crossing
 * @throws std::runtime_error If the refinement does not converge
 */
NodeCrossing
    find_next_ascending_node(const astro::State& state, astro::Integrator& integrator, const astro::Spacecraft& spacecraft, const GravParam& mu);

} // namespace secular
} // namespace hermes
} // namespace astrea
