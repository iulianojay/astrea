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
 * @brief Get the state on a trajectory at any epoch within it
 *
 * At a boundary (within one millisecond) the stored state on the requested side of the impulse is returned (the
 * arriving arc's final state before it, the leaving arc's initial state after it); at the first and last boundaries
 * the departure and arrival impulses are removed/applied as in Trajectory::get_initial_state() and
 * Trajectory::get_final_state(). Inside an arc the arc is propagated from its seed side, flying any thrust profile.
 *
 * @param trajectory The trajectory to sample
 * @param epoch The epoch at which to get the state
 * @param integrator The integrator (and equations of motion) used to propagate inside an arc
 * @param spacecraft The spacecraft flown along the arc; thrusting arcs add their thrust profile to it
 * @param side Which side of a boundary impulse to return when the epoch is at a boundary
 * @return astro::State The state at the epoch
 * @throws std::out_of_range If the epoch is outside the trajectory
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
 * Each history starts with the arc's seed state and covers the whole arc, ordered by increasing epoch.
 *
 * @param trajectory The trajectory whose arcs to propagate
 * @param integrator The integrator (and equations of motion) used for propagation
 * @param spacecraft The spacecraft flown along each arc; thrusting arcs add their thrust profile to it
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

    /**
     * @brief Get the largest position error over every arc residual and boundary defect
     *
     * @return Distance The largest position residual or defect (zero if there are none)
     */
    Distance get_max_position_error() const;

    /**
     * @brief Get the largest velocity error over every arc residual and boundary defect
     *
     * @return Velocity The largest velocity residual or defect (zero if there are none)
     */
    Velocity get_max_velocity_error() const;
};

/**
 * @brief Re-propagate every arc from its seed side and compare with the stored far-end state
 *
 * A trajectory that round-trips cleanly is dynamically consistent with the given integrator and spacecraft (residuals)
 * and continuous apart from its impulses (defects). Thrusting arcs are re-flown with their thrust profiles.
 *
 * @param trajectory The trajectory to check
 * @param integrator The integrator (and equations of motion) used for re-propagation
 * @param spacecraft The spacecraft flown along each arc; thrusting arcs add their thrust profile to it
 * @return RoundTripReport One residual per arc plus the trajectory's boundary defects
 */
RoundTripReport check_round_trip(const Trajectory& trajectory, astro::Integrator& integrator, const astro::Spacecraft& spacecraft);

/**
 * @brief Round a duration so that it exactly spans two representable epochs
 *
 * Dates are stored with finite resolution (tens of microseconds near J2000), so start + duration - start is generally
 * not the duration itself. Solvers that fly a step of the raw duration but label the result start + duration drift away
 * from their own epochs by that rounding every step, which shows up as round-trip residuals of metres after a few
 * hundred steps. Flying the snapped duration keeps the propagated time and the epoch labels consistent.
 *
 * @param start The epoch the duration starts at
 * @param duration The desired duration
 * @return Time The duration between start and the representable epoch start + duration
 */
Time snap_duration_to_date_resolution(const astro::Date& start, const Time& duration);

} // namespace hermes
} // namespace astrea
