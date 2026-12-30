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

#include <hermes/analytic-heuristic/repeat-ground-track/scheduling.hpp>

#include <cmath>
#include <format>
#include <stdexcept>

#include <mp-units/math.h>

namespace astrea {
namespace hermes {
namespace repeat_ground_track {

using mp_units::one;
using mp_units::si::unit_symbols::s;

namespace {

const Unitless MIN_DUTY_CYCLE = 2.0e-4 * one; //!< Segments needing less thrust than this coast

} // namespace

Unitless compute_max_duty_cycle(const ArcScheduleSettings& settings)
{
    return settings.burnDuration / (settings.burnDuration + settings.minimumGap);
}

std::vector<ScheduledArc> schedule_thrust_arcs(
    const RepeatGroundTrackPlan& plan,
    const astro::Date& start,
    const secular::SecularDriftModel& drift,
    const Acceleration& thrustAcceleration,
    const ArcScheduleSettings& settings,
    const GravParam& mu
)
{
    if (settings.burnDuration <= Time::zero() || settings.minimumGap < Time::zero() ||
        settings.successFraction <= 0.0 * one || thrustAcceleration <= Acceleration::zero()) {
        throw std::invalid_argument("Thrust-arc scheduling needs a positive burn duration, success fraction and thrust, and a nonnegative gap.");
    }
    const Unitless maxDutyCycle           = compute_max_duty_cycle(settings);
    const std::vector<Distance> waypoints = plan.get_waypoints();

    std::vector<ScheduledArc> arcs;
    astro::Date segmentStart = start;
    for (std::size_t index = 0; index < plan.segments.size(); ++index) {
        const PlanSegment& segment   = plan.segments[index];
        const astro::Date segmentEnd = segmentStart + segment.duration;

        const Distance middle      = 0.5 * (waypoints[index] + waypoints[index + 1]);
        const Velocity naturalRate = drift.compute_rates(middle, plan.initialInclination).semimajorAxisRate;
        const Time rateFactor      = 2.0 * mp_units::sqrt(middle * middle * middle / mu);
        const Acceleration needed  = (segment.semimajorAxisRate - naturalRate) / rateFactor;
        const Unitless dutyCycle   = mp_units::abs(needed) / (thrustAcceleration * settings.successFraction);

        if (dutyCycle < MIN_DUTY_CYCLE || segment.duration <= Time::zero()) {
            segmentStart = segmentEnd;
            continue;
        }
        if (dutyCycle > maxDutyCycle * (1.0 + 1.0e-9)) {
            throw std::invalid_argument(
                std::format(
                    "Plan segment {} needs a duty cycle of {}, but {} s arcs with {} s gaps allow at most {}.",
                    index,
                    dutyCycle.numerical_value_in(one),
                    settings.burnDuration.numerical_value_in(s),
                    settings.minimumGap.numerical_value_in(s),
                    maxDutyCycle.numerical_value_in(one)
                )
            );
        }

        const astro::Direction<astro::frames::dynamic::ric> direction{ 0.0 * one,
                                                                       (needed > Acceleration::zero() ? 1.0 : -1.0) * one,
                                                                       0.0 * one };
        const auto add_centred_arc = [&](const astro::Date& windowStart, const Time& window, const Time& burn) {
            const astro::Date arcStart = windowStart + 0.5 * (window - burn);
            arcs.push_back(
                ScheduledArc{ .interval = astro::ThrustInterval{ .start        = arcStart,
                                                                 .end          = arcStart + burn,
                                                                 .acceleration = thrustAcceleration,
                                                                 .direction    = direction },
                              .segment  = index }
            );
        };

        // Whole repeat windows each get a full arc; the partial window left at the end gets a shortened one
        const Time repeatWindow = settings.burnDuration / dutyCycle;
        const auto wholeWindows =
            static_cast<std::size_t>(std::floor((segment.duration / repeatWindow).numerical_value_in(one)));
        for (std::size_t window = 0; window < wholeWindows; ++window) {
            add_centred_arc(segmentStart + static_cast<double>(window) * repeatWindow, repeatWindow, settings.burnDuration);
        }
        const Time partialWindow = segment.duration - static_cast<double>(wholeWindows) * repeatWindow;
        const Time partialBurn   = dutyCycle * partialWindow;
        if (partialBurn > 1.0 * s) {
            add_centred_arc(segmentStart + static_cast<double>(wholeWindows) * repeatWindow, partialWindow, partialBurn);
        }

        segmentStart = segmentEnd;
    }
    return arcs;
}

} // namespace repeat_ground_track
} // namespace hermes
} // namespace astrea
