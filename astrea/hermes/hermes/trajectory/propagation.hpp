/**
 * @file propagation.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief On-demand propagation of shared trajectories and the round-trip consistency check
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

#include <vector>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/trajectory/Trajectory.hpp>

namespace astrea {
namespace hermes {

/**
 * @brief The state on a trajectory at any epoch within it
 *
 * At a boundary the stored state on the requested side of the impulse is returned (the arriving arc's final state
 * before it, the leaving arc's initial state after it). Inside an arc the arc is propagated from its seed side.
 *
 * @throws std::out_of_range If the epoch is outside the trajectory
 * @throws std::invalid_argument If the arc is not ballistic
 */
astro::State get_state_at_epoch(
    const Trajectory& trajectory,
    const astro::Date& epoch,
    astro::Integrator& integrator,
    const astro::Spacecraft& spacecraft,
    ImpulseSide side = ImpulseSide::BEFORE
);

/**
 * @brief Densely propagate every arc from its seed side, flying any thrust profile with the given spacecraft
 *
 * @return std::vector<astro::StateHistory> One history per arc, in arc order
 */
std::vector<astro::StateHistory>
    propagate_all_arcs(const Trajectory& trajectory, astro::Integrator& integrator, const astro::Spacecraft& spacecraft);

/**
 * @brief The mismatch between an arc's stored far-end state and the state reached by re-propagating it
 */
struct ArcResidual {
    std::size_t arc;   //!< The arc index
    Distance position; //!< Position mismatch at the far end
    Velocity velocity; //!< Velocity mismatch at the far end
};

/**
 * @brief The outcome of re-propagating a trajectory with the caller's dynamics
 */
struct RoundTripReport {
    std::vector<ArcResidual> arcs; //!< One residual per arc
    std::vector<Defect> defects;   //!< The trajectory's boundary defects

    Distance get_max_position_error() const; //!< The largest position residual or defect
    Velocity get_max_velocity_error() const; //!< The largest velocity residual or defect
};

/**
 * @brief Re-propagate every arc from its seed side and compare with the stored far-end state
 *
 * A trajectory that round-trips cleanly is dynamically consistent with the given integrator and spacecraft (residuals)
 * and continuous apart from its impulses (defects). Thrusting arcs are re-flown with their thrust profiles.
 */
RoundTripReport check_round_trip(const Trajectory& trajectory, astro::Integrator& integrator, const astro::Spacecraft& spacecraft);

} // namespace hermes
} // namespace astrea
