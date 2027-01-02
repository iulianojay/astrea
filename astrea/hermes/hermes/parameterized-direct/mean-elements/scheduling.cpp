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

#include <hermes/parameterized-direct/mean-elements/scheduling.hpp>

#include <algorithm>
#include <cmath>
#include <numbers>
#include <stdexcept>

#include <mp-units/math.h>
#include <mp-units/systems/si/math.h>

#include <hermes/parameterized-direct/mean-elements/MeanElementTarget.hpp>

namespace astrea {
namespace hermes {
namespace mean_elements {

using mp_units::one;
using mp_units::si::unit_symbols::rad;

namespace {

/**
 * @brief Get the argument of latitude of an arc centre
 *
 * @param centre The arc centre (a node or antinode)
 * @return Angle The argument of latitude
 * @throws std::invalid_argument For apsis centres, which channel arcs do not use
 */
Angle get_centre_latitude(astro::ArcCentre centre)
{
    switch (centre) {
        case astro::ArcCentre::ASCENDING_NODE: return 0.0 * rad;
        case astro::ArcCentre::NORTH_ANTINODE: return 0.5 * std::numbers::pi * rad;
        case astro::ArcCentre::DESCENDING_NODE: return std::numbers::pi * rad;
        case astro::ArcCentre::SOUTH_ANTINODE: return 1.5 * std::numbers::pi * rad;
        default: throw std::invalid_argument("Channel arcs are centred on nodes or antinodes.");
    }
}

/**
 * @brief Get the continuous argument of latitude (lambda - Omega) of mean elements
 *
 * @param elements The mean elements
 * @param reference A nearby right ascension, so the result stays continuous across 2 pi
 * @return Angle The mean argument of latitude
 */
Angle compute_mean_argument_of_latitude(const astro::AveragedElements& elements, const Angle& reference)
{
    const Angle rightAscension = reference + astro::wrap_to_pm_pi(compute_right_ascension(elements) - reference);
    return elements.get_mean_longitude() - rightAscension;
}

} // namespace

std::vector<ChannelOrbit> assign_channel_orbits(const DutyPlan& plan, const astro::Date& start, const Time& orbitalPeriod)
{
    if (orbitalPeriod <= Time::zero()) {
        throw std::invalid_argument("Orbit assignment needs a positive orbital period.");
    }

    std::vector<ChannelOrbit> orbits;
    astro::Date segmentStart = start;
    for (std::size_t segment = 0; segment < plan.segmentDurations.size(); ++segment) {
        const Time duration = plan.segmentDurations[segment];
        const auto orbitCount =
            std::max<std::size_t>(1, static_cast<std::size_t>(std::llround((duration / orbitalPeriod).numerical_value_in(one))));
        const Time orbitLength       = duration / static_cast<double>(orbitCount);
        const astro::Date segmentEnd = segmentStart + duration;

        // Whole orbits per channel, plus one partial orbit for each channel's remainder
        const ChannelDuties& duties = plan.duties[segment];
        std::vector<std::size_t> counts(ALL_CHANNELS.size(), 0);
        std::vector<Unitless> remainders(ALL_CHANNELS.size(), Unitless::zero());
        std::size_t assigned = 0;
        for (std::size_t channel = 0; channel < ALL_CHANNELS.size(); ++channel) {
            const Unitless share = mp_units::abs(duties[channel]) * static_cast<double>(orbitCount);
            counts[channel]      = static_cast<std::size_t>(std::floor(share.numerical_value_in(one)));
            remainders[channel]  = share - static_cast<double>(counts[channel]) * one;
            assigned += counts[channel];
        }
        std::vector<bool> hasPartial(ALL_CHANNELS.size(), false);
        for (std::size_t channel = 0; channel < ALL_CHANNELS.size() && assigned < orbitCount; ++channel) {
            if (remainders[channel] > Unitless::zero()) {
                hasPartial[channel] = true;
                ++counts[channel];
                ++assigned;
            }
        }

        // Interleave evenly (smooth weighted round-robin, with coasting as its own entry): each orbit every entry earns
        // its count in credit, the richest is chosen and pays a full segment's worth, so each fires exactly its count.
        // A channel's partial orbit is its last one.
        std::vector<double> credits(ALL_CHANNELS.size() + 1, 0.0);
        std::vector<std::size_t> weights = counts;
        weights.push_back(orbitCount - assigned);
        std::vector<std::size_t> fired(ALL_CHANNELS.size(), 0);
        for (std::size_t orbit = 0; orbit < orbitCount; ++orbit) {
            for (std::size_t entry = 0; entry < weights.size(); ++entry) {
                credits[entry] += static_cast<double>(weights[entry]);
            }
            const auto chosen =
                static_cast<std::size_t>(std::distance(credits.begin(), std::max_element(credits.begin(), credits.end())));
            credits[chosen] -= static_cast<double>(orbitCount);

            // Neighbouring orbits share their boundary epoch exactly, and the last one ends with the segment
            const astro::Date orbitStart = segmentStart + static_cast<double>(orbit) * orbitLength;
            const astro::Date orbitEnd =
                orbit + 1 == orbitCount ? segmentEnd : segmentStart + static_cast<double>(orbit + 1) * orbitLength;
            ChannelOrbit assignment{
                .start = orbitStart, .end = orbitEnd, .segment = segment, .channel = std::nullopt, .isPositive = true, .share = 1.0 * one
            };
            if (chosen < ALL_CHANNELS.size()) {
                assignment.channel    = ALL_CHANNELS[chosen];
                assignment.isPositive = duties[chosen] > Unitless::zero();
                ++fired[chosen];
                if (hasPartial[chosen] && fired[chosen] == counts[chosen]) { assignment.share = remainders[chosen]; }
            }
            orbits.push_back(assignment);
        }
        segmentStart = segmentEnd;
    }
    return orbits;
}

std::vector<ScheduledArc> schedule_channel_arcs(
    const std::vector<ChannelOrbit>& orbits,
    const astro::MeanElementHistory& history,
    const Acceleration& thrustAcceleration,
    const Angle& arcHalfWidth
)
{
    const Angle turn = 2.0 * std::numbers::pi * rad;
    std::vector<ScheduledArc> arcs;
    for (const ChannelOrbit& orbit : orbits) {
        if (!orbit.channel) { continue; }

        // The mean argument of latitude advances linearly over the orbit
        const astro::AveragedElements startElements = history.get_set_at(orbit.start).get_elements();
        const astro::AveragedElements endElements   = history.get_set_at(orbit.end).get_elements();
        const Angle startRightAscension             = compute_right_ascension(startElements);
        const Angle startLatitude          = compute_mean_argument_of_latitude(startElements, startRightAscension);
        const Angle endLatitude            = compute_mean_argument_of_latitude(endElements, startRightAscension);
        const AngularVelocity latitudeRate = (endLatitude - startLatitude) / (orbit.end - orbit.start);

        // A partial orbit narrows its arcs to deliver its share of a full orbit's effect
        const Angle halfWidth = orbit.share >= 1.0 * one ? arcHalfWidth :
                                *orbit.channel == ThrustChannel::SEMIMAJOR_AXIS ?
                                                           orbit.share * arcHalfWidth :
                                                           mp_units::si::asin(orbit.share * mp_units::si::sin(arcHalfWidth));
        for (const astro::ThrustArc& arc : build_channel_arcs(*orbit.channel, orbit.isPositive, thrustAcceleration, halfWidth)) {
            const Angle centre = get_centre_latitude(arc.centre);
            const auto firstTurn =
                static_cast<long>(std::floor(((startLatitude - centre - halfWidth) / turn).numerical_value_in(one)));
            const auto lastTurn =
                static_cast<long>(std::ceil(((endLatitude - centre + halfWidth) / turn).numerical_value_in(one)));
            for (long turnIndex = firstTurn; turnIndex <= lastTurn; ++turnIndex) {
                const Angle arcStart = std::max(centre + static_cast<double>(turnIndex) * turn - halfWidth, startLatitude);
                const Angle arcEnd = std::min(centre + static_cast<double>(turnIndex) * turn + halfWidth, endLatitude);
                if (arcEnd <= arcStart) { continue; }

                // Arcs clipped at the orbit's ends take its exact epochs, so neighbouring orbits' arcs touch without overlapping
                const astro::Date intervalStart =
                    arcStart == startLatitude ? orbit.start : orbit.start + (arcStart - startLatitude) / latitudeRate;
                const astro::Date intervalEnd =
                    arcEnd == endLatitude ? orbit.end : orbit.start + (arcEnd - startLatitude) / latitudeRate;
                arcs.push_back(
                    ScheduledArc{ .interval = astro::ThrustInterval{ .start        = intervalStart,
                                                                     .end          = intervalEnd,
                                                                     .acceleration = arc.acceleration,
                                                                     .direction    = arc.direction },
                                  .channel  = *orbit.channel,
                                  .segment  = orbit.segment }
                );
            }
        }
    }
    std::stable_sort(arcs.begin(), arcs.end(), [](const ScheduledArc& lhs, const ScheduledArc& rhs) {
        return lhs.interval.start < rhs.interval.start;
    });
    return arcs;
}

} // namespace mean_elements
} // namespace hermes
} // namespace astrea
