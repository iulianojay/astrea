/**
 * @file scheduling.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Turning channel duties into orbit assignments and timed thrust arcs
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

#include <cstddef>
#include <optional>
#include <vector>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/parameterized-direct/mean-elements/MeanElementPlanner.hpp>
#include <hermes/parameterized-direct/mean-elements/channels.hpp>

namespace astrea {
namespace hermes {
namespace mean_elements {

/**
 * @brief One orbit of a schedule and the channel it fires (if any)
 */
struct ChannelOrbit {
    astro::Date start;                    //!< When the orbit starts
    astro::Date end;                      //!< When the orbit ends
    std::size_t segment;                  //!< The plan segment the orbit belongs to
    std::optional<ThrustChannel> channel; //!< The channel fired on this orbit (unset to coast)
    bool isPositive;                      //!< Whether the channel fires in its positive sense
    Unitless share; //!< The share of a full orbit's effect delivered (1, or less for a channel's remainder)
};

/**
 * @brief A timed thrust arc and the channel it belongs to
 */
struct ScheduledArc {
    astro::ThrustInterval interval; //!< The thrust interval
    ThrustChannel channel;          //!< The channel the arc belongs to
    std::size_t segment;            //!< The plan segment the arc belongs to
};

/**
 * @brief Assign each orbit of each segment to at most one channel
 *
 * Each segment is split into a whole number of equal orbits (as close to the orbital period as possible). Every channel
 * gets the whole orbits its duty covers plus, for the remainder, one partial orbit that delivers that share of a full
 * orbit's effect, so the scheduled effect matches the duty exactly. The channels' orbits are interleaved evenly through
 * the segment. If a segment's orbits run out (a summed duty very close to one), remainders are dropped.
 *
 * @param plan The duties
 * @param start The epoch the plan starts at
 * @param orbitalPeriod The orbital period (of the mean longitude)
 * @return std::vector<ChannelOrbit> Every orbit, in time order
 * @throws std::invalid_argument If the orbital period is not positive
 */
std::vector<ChannelOrbit> assign_channel_orbits(const DutyPlan& plan, const astro::Date& start, const Time& orbitalPeriod);

/**
 * @brief Time each assigned orbit's arcs from the mean argument of latitude
 *
 * Within an orbit the argument of latitude advances at the mean rate of lambda - Omega from the planned mean elements
 * at the orbit's start; arcs crossing the orbit's ends are clipped to it.
 * A partial orbit's arcs are narrowed to deliver its share of a full orbit's effect: the semimajor-axis channel's
 * effect grows with the arc width (w' = share x w) and the others' with its sine (w' = asin(share x sin w)).
 *
 * @param orbits The orbit assignments
 * @param history The planned mean elements (covering every orbit)
 * @param thrustAcceleration The thrust acceleration while an arc is on
 * @param arcHalfWidth The half-width of every channel arc
 * @return std::vector<ScheduledArc> The timed arcs, in time order
 */
std::vector<ScheduledArc> schedule_channel_arcs(
    const std::vector<ChannelOrbit>& orbits,
    const astro::MeanElementHistory& history,
    const Acceleration& thrustAcceleration,
    const Angle& arcHalfWidth
);

} // namespace mean_elements
} // namespace hermes
} // namespace astrea
