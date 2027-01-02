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

#include <hermes/parameterized-direct/sims-flanagan/calculations.hpp>

namespace astrea {
namespace hermes {
namespace sims_flanagan {

using namespace mp_units;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::s;

namespace {

/**
 * @brief Add the position and velocity mismatch between two states to a running total
 *
 * @param violations The running totals to add the mismatch magnitudes to
 * @param lhs The first state to compare
 * @param rhs The second state to compare
 */
void accumulate_state_mismatch(
    ContinuityViolations& violations,
    const astro::Cartesian<astro::frames::primary>& lhs,
    const astro::Cartesian<astro::frames::primary>& rhs
)
{
    const Distance positionMismatch = (lhs.get_position() - rhs.get_position()).norm();
    const Velocity velocityMismatch = (lhs.get_velocity() - rhs.get_velocity()).norm();
    violations.positionViolation += positionMismatch;
    violations.velocityViolation += velocityMismatch;
    violations.squaredPositionViolation += positionMismatch * positionMismatch;
    violations.squaredVelocityViolation += velocityMismatch * velocityMismatch;
}

} // namespace

ContinuityViolations compute_continuity_violations(const Trajectory& trajectory)
{
    ContinuityViolations violations{ .positionViolation        = 0.0 * km,
                                     .velocityViolation        = 0.0 * km / s,
                                     .squaredPositionViolation = 0.0 * km * km,
                                     .squaredVelocityViolation = 0.0 * km * km / (s * s) };
    const auto& segments = trajectory.get_segments();

    // Junction ii joins the last node of segment ii to the first node of segment ii + 1
    for (std::size_t ii = 0; ii + 1 < segments.size(); ++ii) {
        accumulate_state_mismatch(
            violations,
            segments[ii].get_final_node().get_state_in().get_cartesian(),
            segments[ii + 1].get_initial_node().get_state_in().get_cartesian()
        );
    }
    return violations;
}

ContinuityViolations compute_boundary_violations(
    const Trajectory& trajectory,
    const astro::Cartesian<astro::frames::primary>& initialCartesian,
    const astro::Cartesian<astro::frames::primary>& targetCartesian
)
{
    ContinuityViolations violations{ .positionViolation        = 0.0 * km,
                                     .velocityViolation        = 0.0 * km / s,
                                     .squaredPositionViolation = 0.0 * km * km,
                                     .squaredVelocityViolation = 0.0 * km * km / (s * s) };
    accumulate_state_mismatch(violations, trajectory.get_initial_state().get_cartesian(), initialCartesian);
    accumulate_state_mismatch(violations, trajectory.get_final_state().get_cartesian(), targetCartesian);
    return violations;
}

DeltaVCosts compute_total_delta_v(const Trajectory& trajectory)
{
    const Velocity initialBurnDV = trajectory.get_initial_burn().get_delta_v().norm();
    const Velocity finalBurnDV   = trajectory.get_final_burn().get_delta_v().norm();

    // Departure and arrival, then the internal burns of every segment, then the junction burns
    Velocity totalDeltaV = initialBurnDV + finalBurnDV;
    for (const auto& segment : trajectory.get_segments()) {
        for (const auto& burn : segment.get_burns()) {
            totalDeltaV += burn.get_delta_v().norm();
        }
    }

    for (const auto& burn : trajectory.get_burns()) {
        totalDeltaV += burn.get_delta_v().norm();
    }
    return { .initialBurnDV = initialBurnDV, .finalBurnDV = finalBurnDV, .totalDeltaV = totalDeltaV };
}

Time compute_total_time_of_flight(const Trajectory& trajectory)
{
    Time totalTimeOfFlight = 0.0 * s;
    for (const auto& segment : trajectory.get_segments()) {
        totalTimeOfFlight += segment.get_duration();
    }
    return totalTimeOfFlight;
}

} // namespace sims_flanagan
} // namespace hermes
} // namespace astrea
