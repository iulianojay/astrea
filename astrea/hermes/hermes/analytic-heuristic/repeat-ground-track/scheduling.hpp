/**
 * @file scheduling.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Turning a semimajor-axis rate plan into duty-cycled in-track thrust arcs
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

#include <cstddef>
#include <vector>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/analytic-heuristic/repeat-ground-track/RepeatGroundTrackPlan.hpp>
#include <hermes/secular/SecularDrift.hpp>

namespace astrea {
namespace hermes {
namespace repeat_ground_track {

/**
 * @brief How thrust arcs are laid out
 */
struct ArcScheduleSettings {
    Time burnDuration        = 96.0 * mp_units::si::unit_symbols::min; //!< The length of a full thrust arc
    Time minimumGap          = 30.0 * mp_units::si::unit_symbols::min; //!< The shortest coast between full thrust arcs
    Unitless successFraction = 1.0 * mp_units::one; //!< The expected delivered share of planned thrust
};

/**
 * @brief A scheduled thrust arc and the plan segment it serves
 */
struct ScheduledArc {
    astro::ThrustInterval interval; //!< The in-track thrust interval
    std::size_t segment;            //!< The index of the plan segment the arc belongs to
};

/**
 * @brief Compute the largest duty cycle the arc layout allows
 *
 * @param settings The arc layout settings
 * @return Unitless burnDuration / (burnDuration + minimumGap)
 */
Unitless compute_max_duty_cycle(const ArcScheduleSettings& settings);

/**
 * @brief Lay out duty-cycled in-track thrust arcs that fly a repeat-ground-track plan
 *
 * Each segment needs a mean in-track acceleration of (net rate - natural rate) / (2 sqrt(a^3 / mu)), with a at the
 * middle of its ramp, which the arcs supply at a duty cycle of |acceleration| / (thrustAcceleration x successFraction).
 * Segments below a 2e-4 duty cycle coast. Otherwise the segment is split into repeat windows of burnDuration / duty, each
 * with a full arc at its centre, and a final partial window gets a proportionally shorter arc so the segment delivers
 * all of its planned thrust time. Arcs point along +in-track to raise the semimajor axis and -in-track to lower it.
 *
 * @param plan The repeat-ground-track plan
 * @param start The epoch the plan starts at
 * @param drift The secular drift model the plan was built with
 * @param thrustAcceleration The thrust acceleration while an arc is on
 * @param settings The arc layout settings
 * @param mu The gravitational parameter of the primary body
 * @return std::vector<ScheduledArc> The arcs, in time order
 * @throws std::invalid_argument If the settings are not positive, or a segment needs a duty cycle above
 * compute_max_duty_cycle(settings)
 */
std::vector<ScheduledArc> schedule_thrust_arcs(
    const RepeatGroundTrackPlan& plan,
    const astro::Date& start,
    const secular::SecularDriftModel& drift,
    const Acceleration& thrustAcceleration,
    const ArcScheduleSettings& settings = {},
    const GravParam& mu                 = astro::get_mu<astro::frames::primary.origin>()
);

} // namespace repeat_ground_track
} // namespace hermes
} // namespace astrea
