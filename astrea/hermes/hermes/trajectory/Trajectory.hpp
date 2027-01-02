/**
 * @file Trajectory.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief The shared trajectory format exchanged between every hermes solver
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

#include <string>
#include <vector>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/types/typedefs.hpp>

namespace astrea {
namespace hermes {

/**
 * @brief How the spacecraft is controlled along an arc
 */
enum class ArcControl {
    BALLISTIC,                //!< No thrust; the arc follows the natural dynamics
    PIECEWISE_CONSTANT_THRUST //!< Thrust from the arc's thrust profile (constant over each interval, none between)
};

/**
 * @brief The direction in time in which the producing solver computed an arc
 */
enum class PropagationDirection {
    FORWARD, //!< Computed from its initial state
    BACKWARD //!< Computed from its final state
};

/**
 * @brief A continuous stretch of trajectory between two boundaries, stored by its boundary states
 *
 * Dense states are not stored; they are re-propagated on demand from the arc's seed side (the initial state for forward
 * arcs, the final state for backward arcs) with whatever dynamics the caller provides. Thrusting arcs also carry the
 * thrust profile needed to re-fly them; it must lie within the arc.
 */
struct Arc {
    astro::State initialState; //!< The state at the start of the arc (after any impulse there)
    astro::State finalState;   //!< The state at the end of the arc (before any impulse there)
    ArcControl control             = ArcControl::BALLISTIC;         //!< How the arc is controlled
    std::size_t segment            = 0;                             //!< Solver grouping, e.g. a Sims-Flanagan segment
    PropagationDirection direction = PropagationDirection::FORWARD; //!< How the producing solver computed the arc
    astro::ThrustProfile thrustProfile; //!< The thrust flown along the arc (empty for ballistic arcs)

    /**
     * @brief Get the epoch at which the arc starts
     *
     * @return const astro::Date& The epoch of the initial state
     */
    const astro::Date& get_start() const { return initialState.get_epoch(); }

    /**
     * @brief Get the epoch at which the arc ends
     *
     * @return const astro::Date& The epoch of the final state
     */
    const astro::Date& get_end() const { return finalState.get_epoch(); }

    /**
     * @brief Get the duration of the arc
     *
     * @return Time The end epoch minus the start epoch (negative if the arc runs backward in time)
     */
    Time get_duration() const { return get_end() - get_start(); }
};

/**
 * @brief An instantaneous velocity change at a trajectory boundary
 */
struct Impulse {
    astro::Date epoch;                                    //!< When the impulse is applied
    astro::VelocityVector<astro::frames::primary> deltaV; //!< The velocity change
    std::string label;                                    //!< What the impulse is for (informational)
};

/**
 * @brief The mismatch at a boundary between the arc that arrives there and the arc that leaves it
 */
struct Defect {
    std::size_t boundary; //!< The boundary index (boundary k sits between arcs k - 1 and k)
    Distance position;    //!< Position mismatch
    Velocity velocity;    //!< Velocity mismatch, after applying any impulse at the boundary
};

/**
 * @brief Which side of an impulse a state is wanted on
 */
enum class ImpulseSide {
    BEFORE, //!< Before the impulse (on the arc arriving at the boundary)
    AFTER   //!< After the impulse (on the arc leaving the boundary)
};

/**
 * @brief Information about where a trajectory came from
 */
struct TrajectoryMetadata {
    std::string source;      //!< The producing solver, e.g. "impulsive" or "sims-flanagan"
    std::string description; //!< A human-readable description of the solution
};

/**
 * @brief The shared trajectory format: time-ordered arcs joined at boundaries, with impulses at the boundaries
 *
 * A trajectory of N arcs has N + 1 boundaries. Boundary 0 is the start of the first arc, boundary N is the end of the
 * last arc, and boundary k (0 < k < N) joins arc k - 1 to arc k. Each boundary carries at most one impulse. Arcs must
 * be contiguous in time, but their states need not match at a boundary; any mismatch is reported as a defect, so
 * unconverged solutions (e.g. multiple-shooting iterates) can be represented too.
 */
class Trajectory {
  public:
    /**
     * @brief Construct a new Trajectory
     *
     * Epoch comparisons (arc ordering, contiguity, thrust-profile containment and impulse placement) use a tolerance of
     * one millisecond.
     *
     * @param arcs The arcs, in time order
     * @param impulses The impulses, each at a boundary epoch (any order); they are stored sorted by boundary
     * @param metadata Information about the producing solver
     * @throws std::invalid_argument If there are no arcs, an arc runs backward in time, a ballistic arc has a non-empty
     * thrust profile, an arc's thrust profile extends outside the arc, arcs are not contiguous in time, an impulse is
     * not at a boundary, or a boundary has more than one impulse
     */
    Trajectory(std::vector<Arc> arcs, std::vector<Impulse> impulses = {}, TrajectoryMetadata metadata = {});

    /**
     * @brief Get the arcs
     *
     * @return const std::vector<Arc>& The arcs, in time order
     */
    const std::vector<Arc>& get_arcs() const { return _arcs; }

    /**
     * @brief Get the impulses
     *
     * @return const std::vector<Impulse>& The impulses, sorted by boundary
     */
    const std::vector<Impulse>& get_impulses() const { return _impulses; }

    /**
     * @brief Get the information about the producing solver
     *
     * @return const TrajectoryMetadata& The trajectory metadata
     */
    const TrajectoryMetadata& get_metadata() const { return _metadata; }

    /**
     * @brief Get the number of boundaries
     *
     * @return std::size_t The number of boundaries (one more than the number of arcs)
     */
    std::size_t get_boundary_count() const { return _arcs.size() + 1; }

    /**
     * @brief Get the epoch of a boundary
     *
     * @param boundary The boundary index, from 0 (start of the first arc) to N (end of the last arc)
     * @return const astro::Date& The start epoch of arc `boundary`, or the end epoch of the last arc for boundary N
     * @throws std::out_of_range If the boundary index is greater than the number of arcs
     */
    const astro::Date& get_boundary_epoch(std::size_t boundary) const;

    /**
     * @brief Get the impulse at a boundary, if there is one
     *
     * @param boundary The boundary index
     * @return OptionalRef<const Impulse> A reference to the impulse at the boundary, or std::nullopt if there is none
     * (including for boundary indices that do not exist)
     */
    OptionalRef<const Impulse> get_impulse_at_boundary(std::size_t boundary) const;

    /**
     * @brief Find the boundary at an epoch
     *
     * @param epoch The epoch to look up
     * @return std::optional<std::size_t> The lowest-index boundary within one millisecond of the epoch, or std::nullopt
     * if the epoch is not at a boundary
     */
    std::optional<std::size_t> find_boundary_at_epoch(const astro::Date& epoch) const;

    /**
     * @brief Get the epoch at which the trajectory starts
     *
     * @return const astro::Date& The start epoch of the first arc
     */
    const astro::Date& get_initial_epoch() const { return _arcs.front().get_start(); }

    /**
     * @brief Get the epoch at which the trajectory ends
     *
     * @return const astro::Date& The end epoch of the last arc
     */
    const astro::Date& get_final_epoch() const { return _arcs.back().get_end(); }

    /**
     * @brief Get the duration of the trajectory
     *
     * @return Time The final epoch minus the initial epoch
     */
    Time get_duration() const { return get_final_epoch() - get_initial_epoch(); }

    /**
     * @brief Get the initial state before any departure impulse
     *
     * The first arc's initial state is stored after the departure impulse, so the impulse is subtracted here.
     *
     * @return astro::State The state at the initial epoch before any impulse at boundary 0
     */
    astro::State get_initial_state() const;

    /**
     * @brief Get the final state after any arrival impulse
     *
     * The last arc's final state is stored before the arrival impulse, so the impulse is added here.
     *
     * @return astro::State The state at the final epoch after any impulse at boundary N
     */
    astro::State get_final_state() const;

    /**
     * @brief Get the total impulsive delta-v
     *
     * @return Velocity The sum of the impulse magnitudes
     */
    Velocity get_impulsive_delta_v() const;

    /**
     * @brief Get the total continuous-thrust delta-v
     *
     * @return Velocity The sum of the delta-v delivered by the thrust profiles of every arc
     */
    Velocity get_thrust_delta_v() const;

    /**
     * @brief Get the total delta-v of the trajectory
     *
     * @return Velocity The impulsive plus continuous-thrust delta-v
     */
    Velocity get_total_delta_v() const;

    /**
     * @brief Compute the state mismatch at every interior boundary
     *
     * At each interior boundary the arriving arc's final state has the boundary impulse (if any) applied before being
     * compared with the leaving arc's initial state.
     *
     * @return std::vector<Defect> The defects at boundaries 1 to N - 1, in boundary order (empty for a single arc)
     */
    std::vector<Defect> get_defects() const;

  private:
    std::vector<Arc> _arcs;                    //!< The arcs, in time order
    std::vector<Impulse> _impulses;            //!< The impulses, sorted by boundary
    std::vector<std::size_t> _impulseBoundary; //!< The boundary of each impulse
    TrajectoryMetadata _metadata;              //!< Information about the producing solver
};

/**
 * @brief Apply a velocity change to a state
 *
 * @param state The state to modify; it is converted to Cartesian elements in the primary frame
 * @param deltaV The velocity change, in the primary frame
 * @return astro::State A Cartesian state at the same epoch and position with the velocity change added
 */
astro::State apply_delta_v(const astro::State& state, const astro::VelocityVector<astro::frames::primary>& deltaV);

} // namespace hermes
} // namespace astrea
