/**
 * @file Trajectory.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Header file for the Trajectory module
 * @date 2026-04-24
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
#include <utilities/IdProvider.hpp>

#include <hermes/parameterized-direct/sims-flanagan/model/DeltaV.hpp>
#include <hermes/parameterized-direct/sims-flanagan/model/Segment.hpp>
#include <hermes/parameterized-direct/sims-flanagan/model/State.hpp>
#include <hermes/parameterized-direct/sims-flanagan/settings.hpp>
#include <hermes/types/typedefs.hpp>

namespace astrea {
namespace hermes {
namespace sims_flanagan {

/**
 * @brief A class representing a Sims-Flanagan trajectory consisting of multiple segments
 *
 * The trajectory owns the departure burn (first node of the first segment), the arrival burn (last node of the last
 * segment), and one burn at each junction between consecutive segments. Each segment owns its internal node burns and
 * is propagated independently from its own seed state, so the junctions are only continuous for consistent seeds.
 */
class Trajectory {
  public:
    /**
     * @brief Construct a new Trajectory object
     *
     * @param segments The segments that make up the trajectory
     * @param initialBurn The departure burn, applied at the first node of the trajectory
     * @param finalBurn The arrival burn, applied at the last node of the trajectory
     * @param burns The burns at the junctions between segments (at most segments.size() - 1; missing burns are zero)
     * @throws std::invalid_argument If more junction burns are given than there are junctions
     */
    Trajectory(
        const std::vector<Segment>& segments = {},
        const DeltaV& initialBurn            = {},
        const DeltaV& finalBurn              = {},
        const std::vector<DeltaV>& burns     = {}
    );

    /**
     * @brief Construct a new, unpropagated Trajectory object from the given settings
     *
     * @param settings The settings for the trajectory
     * @throws std::invalid_argument If any segment has no subsegments or more burns than internal nodes, or if more
     * junction burns are given than there are junctions
     */
    Trajectory(const TrajectorySettings& settings);

    /**
     * @brief Default destructor for the Trajectory class
     */
    ~Trajectory() = default;

    /**
     * @brief Create a new, propagated, all-forward Trajectory object representing a ballistic trajectory
     *
     * Only the departure burn is non-zero, so every segment and junction is continuous. Each segment is seeded with
     * the pre-burn state at the last node of the previous segment.
     *
     * @param integrator The integrator to use for propagating the trajectory
     * @param vehicle The vehicle to use for propagating the trajectory
     * @param initialState The pre-departure-burn state of the trajectory
     * @param propTime The total propagation time for the trajectory, split evenly between segments
     * @param nSegments The number of segments in the trajectory
     * @param nSubsegmentsPerSegment The number of subsegments per segment in the trajectory
     * @param initialBurn The departure burn (default zero)
     * @return Trajectory A new, propagated Trajectory object representing a ballistic trajectory with the given parameters
     * @throws std::invalid_argument If nSubsegmentsPerSegment is zero
     * @throws std::runtime_error If the duration of each segment is (near) zero (1 ms or less in magnitude)
     */
    static Trajectory ballistic(
        astro::Integrator& integrator,
        astro::Vehicle& vehicle,
        const State& initialState,
        const Time& propTime,
        std::size_t nSegments,
        std::size_t nSubsegmentsPerSegment,
        const DeltaV& initialBurn = {}
    );

    /**
     * @brief Propagate the trajectory, optionally storing the full state history.
     *
     * Each segment is propagated independently from its own seed state, so the result is only continuous across the
     * junctions between segments if the seeds are consistent (see compute_continuity_violations). The burn at a
     * junction is applied by both adjacent segments.
     *
     * When store is false (default) each segment uses the integrator's propagate_no_storage path,
     * which avoids building intermediate state vectors and runs significantly faster. Use this for
     * fitness evaluations. Pass store=true when you need the full history for plotting or analysis.
     *
     * @param integrator The integrator to use for propagating the trajectory
     * @param vehicle The vehicle to use for propagating the trajectory
     * @param store When false (default) skips intermediate state storage; when true returns the full history
     * @return astro::StateHistory The state history (empty when store is false)
     * @throws std::runtime_error If any segment has no subsegments or (near) zero duration
     */
    astro::StateHistory propagate(astro::Integrator& integrator, astro::Vehicle& vehicle, bool store = false);

    /**
     * @brief Propagate the trajectory, returning the full state history of each segment separately.
     *
     * @param integrator The integrator to use for propagating the trajectory
     * @param vehicle The vehicle to use for propagating the trajectory
     * @return std::vector<astro::StateHistory> One state history per segment, in segment order
     * @throws std::runtime_error If any segment has no subsegments or (near) zero duration
     */
    std::vector<astro::StateHistory> propagate_segments(astro::Integrator& integrator, astro::Vehicle& vehicle);

    /**
     * @brief Get the unique identifier for this Trajectory instance
     *
     * @return std::size_t The unique identifier for this Trajectory instance
     */
    std::size_t get_id() const;

    /**
     * @brief Get the segments that make up this trajectory
     *
     * @return const std::vector<Segment>& The segments that make up this trajectory
     */
    const std::vector<Segment>& get_segments() const;

    /**
     * @brief Get the state of the trajectory at the beginning of the trajectory (pre-departure-burn state at the first node)
     *
     * @pre The trajectory has at least one segment, which has at least one subsegment.
     *
     * @return const State& The state of the trajectory at the beginning of the trajectory
     */
    const State& get_initial_state() const;

    /**
     * @brief Get the state of the trajectory at the end of the trajectory (post-arrival-burn state at the last node)
     *
     * @pre The trajectory has at least one segment, which has at least one subsegment.
     *
     * @return const State& The state of the trajectory at the end of the trajectory
     */
    const State& get_final_state() const;

    /**
     * @brief Get the segment with the given ID
     *
     * @param id The unique identifier of the segment to retrieve
     * @return OptionalRef<const Segment> An optional reference to the segment with the given ID, or std::nullopt if no such segment exists
     */
    OptionalRef<const Segment> get_segment(std::size_t id) const;

    /**
     * @brief Get the segment with the given ID
     *
     * @param id The unique identifier of the segment to retrieve
     * @return OptionalRef<Segment> An optional reference to the segment with the given ID, or std::nullopt if no such segment exists
     */
    OptionalRef<Segment> get_segment(std::size_t id);

    /**
     * @brief Get the subsegment with the given ID from any segment of the trajectory
     *
     * @param id The unique identifier of the subsegment to retrieve
     * @return OptionalRef<const Subsegment> An optional reference to the subsegment with the given ID, or std::nullopt if no such subsegment exists
     */
    OptionalRef<const Subsegment> get_subsegment(std::size_t id) const;

    /**
     * @brief Get the subsegment with the given ID from any segment of the trajectory
     *
     * @param id The unique identifier of the subsegment to retrieve
     * @return OptionalRef<Subsegment> An optional reference to the subsegment with the given ID, or std::nullopt if no such subsegment exists
     */
    OptionalRef<Subsegment> get_subsegment(std::size_t id);

    /**
     * @brief Get the node with the given ID from any segment of the trajectory
     *
     * @param id The unique identifier of the node to retrieve
     * @return OptionalRef<const Node> An optional reference to the node with the given ID, or std::nullopt if no such node exists
     */
    OptionalRef<const Node> get_node(std::size_t id) const;

    /**
     * @brief Get the node with the given ID from any segment of the trajectory
     *
     * @param id The unique identifier of the node to retrieve
     * @return OptionalRef<Node> An optional reference to the node with the given ID, or std::nullopt if no such node exists
     */
    OptionalRef<Node> get_node(std::size_t id);

    /**
     * @brief Get the state with the given ID from any node of the trajectory
     *
     * @param id The unique identifier of the state to retrieve
     * @return OptionalRef<const State> An optional reference to the state with the given ID, or std::nullopt if no such state exists
     */
    OptionalRef<const State> get_state(std::size_t id) const;

    /**
     * @brief Get the state with the given ID from any node of the trajectory
     *
     * @param id The unique identifier of the state to retrieve
     * @return OptionalRef<State> An optional reference to the state with the given ID, or std::nullopt if no such state exists
     */
    OptionalRef<State> get_state(std::size_t id);

    /**
     * @brief Get the departure burn of the trajectory
     *
     * @return const DeltaV& The departure burn, applied at the first node of the trajectory
     */
    const DeltaV& get_initial_burn() const { return _initialBurn; }

    /**
     * @brief Get the arrival burn of the trajectory
     *
     * @return const DeltaV& The arrival burn, applied at the last node of the trajectory
     */
    const DeltaV& get_final_burn() const { return _finalBurn; }

    /**
     * @brief Get the burns at the junctions between segments
     *
     * @return const std::vector<DeltaV>& The burns at the junctions between segments (one per junction)
     */
    const std::vector<DeltaV>& get_burns() const { return _burns; }

  private:
    std::size_t _id;                //!< Unique identifier for this Trajectory instance
    std::vector<Segment> _segments; //!< The segments that make up this trajectory
    DeltaV _initialBurn;            //!< The departure burn of the trajectory
    DeltaV _finalBurn;              //!< The arrival burn of the trajectory
    std::vector<DeltaV> _burns;     //!< The burns at the junctions between segments (one per junction)

    /**
     * @brief Pad the junction burns with zero burns so there is exactly one per junction
     *
     * @throws std::invalid_argument If there are more burns than junctions
     */
    void pad_burns_to_node_count();

    /**
     * @brief Propagate a single segment with the burns at its two end nodes
     *
     * The first segment uses the departure burn at its first node, the last segment uses the arrival burn at its last
     * node, and every other end node uses the burn of the junction it sits on.
     *
     * @param index The index of the segment to propagate (must be less than the number of segments)
     * @param integrator The integrator to use for propagating the segment
     * @param vehicle The vehicle to use for propagating the segment
     * @param store When true returns the full state history of the segment
     * @return astro::StateHistory The state history of the segment (empty when store is false)
     * @throws std::runtime_error If the segment has no subsegments or (near) zero duration
     */
    astro::StateHistory propagate_segment(std::size_t index, astro::Integrator& integrator, astro::Vehicle& vehicle, bool store);
};

} // namespace sims_flanagan
} // namespace hermes
} // namespace astrea