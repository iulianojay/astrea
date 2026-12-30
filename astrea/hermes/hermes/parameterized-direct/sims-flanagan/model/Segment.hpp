/**
 * @file Segment.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Header file for the Segment module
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

#include <utilities/IdProvider.hpp>

#include <hermes/parameterized-direct/sims-flanagan/model/DeltaV.hpp>
#include <hermes/parameterized-direct/sims-flanagan/model/State.hpp>
#include <hermes/parameterized-direct/sims-flanagan/model/Subsegment.hpp>
#include <hermes/parameterized-direct/sims-flanagan/settings.hpp>
#include <hermes/types/typedefs.hpp>

namespace astrea {
namespace hermes {
namespace sims_flanagan {

/**
 * @brief A class representing a segment of a Sims-Flanagan trajectory, consisting of multiple subsegments
 *
 * A segment of m equal-duration subsegments has m + 1 nodes. The segment owns the burns at its m - 1 internal nodes; the
 * burns at its first and last nodes are owned by the trajectory and passed in when propagating. The segment is
 * propagated forward from its first node or backward from its last node, starting from its seed state.
 */
class Segment {
  public:
    /**
     * @brief Construct a new Segment object
     *
     * @param subsegments The subsegments that make up the segment
     * @param burns The burns at the internal nodes of the segment (at most subsegments.size() - 1; missing burns are zero)
     * @param duration The total duration of the segment
     * @param isForward Whether the segment is forward-propagating (true) or backward-propagating (false)
     * @throws std::invalid_argument If more burns are given than there are internal nodes
     */
    Segment(const std::vector<Subsegment>& subsegments = {}, const std::vector<DeltaV>& burns = {}, const Time& duration = Time::zero(), bool isForward = true);

    /**
     * @brief Construct a new, unpropagated Segment object from the given settings
     *
     * The seed state is stored as the entering state of the first node (forward) or the exiting state of the last node
     * (backward); every other node is default-constructed until the segment is propagated.
     *
     * @param settings The settings for the segment
     * @throws std::invalid_argument If the segment has no subsegments or more burns than internal nodes
     */
    Segment(const SegmentSettings& settings);

    /**
     * @brief Default destructor for the Segment class
     */
    ~Segment() = default;

    /**
     * @brief Create a new, propagated, forward Segment object representing a ballistic trajectory (all burns zero)
     *
     * @param integrator The integrator to use for propagating the trajectory
     * @param vehicle The vehicle to use for propagating the trajectory
     * @param initialState The state at the first node, used as the seed state
     * @param segmentTime The total time of flight for the segment
     * @param nSubsegments The number of subsegments to divide the segment into
     * @return Segment A new, propagated Segment object representing the ballistic trajectory
     * @throws std::invalid_argument If nSubsegments is zero
     * @throws std::runtime_error If segmentTime is (near) zero (1 ms or less in magnitude)
     */
    static Segment
        ballistic(astro::Integrator& integrator, astro::Vehicle& vehicle, const State& initialState, const Time& segmentTime, std::size_t nSubsegments);

    /**
     * @brief Propagate the segment from its seed state, optionally storing the full state history.
     *
     * The seed state (see get_seed_state) is the optimizer's decision variable. Subsegments are propagated in the
     * segment's direction, each seeded from the propagated state of the previous one, ensuring physical continuity
     * within the segment. Each subsegment has a time of flight of duration / nSubsegments. Burns create the permitted
     * velocity discontinuities at nodes. Propagation never modifies the seed, so repeated calls are idempotent.
     *
     * @param integrator The integrator to use for propagating the segment
     * @param vehicle The vehicle to use for propagating the segment
     * @param initialBurn The burn at the segment's first node (default zero)
     * @param finalBurn The burn at the segment's last node (default zero)
     * @param store When false (default) skips intermediate state storage; when true returns the full history
     * @return astro::StateHistory The state history of every subsegment (empty when store is false)
     * @throws std::runtime_error If the segment has no subsegments or (near) zero duration (1 ms or less in magnitude)
     */
    astro::StateHistory
        propagate(astro::Integrator& integrator, astro::Vehicle& vehicle, const DeltaV& initialBurn = {}, const DeltaV& finalBurn = {}, bool store = false);

    /**
     * @brief Get the unique identifier for this Segment instance
     *
     * @return std::size_t The unique identifier for this Segment instance
     */
    std::size_t get_id() const;

    /**
     * @brief Get the subsegments that make up this segment
     *
     * @return const std::vector<Subsegment>& The subsegments that make up this segment
     */
    const std::vector<Subsegment>& get_subsegments() const;

    /**
     * @brief Get the duration of the segment
     *
     * @return const Time& The duration of the segment
     */
    const Time& get_duration() const;

    /**
     * @brief Get the state the segment is propagated from
     *
     * @pre The segment has at least one subsegment.
     *
     * @return const State& The pre-burn state at the first node (forward) or the post-burn state at the last node (backward)
     */
    const State& get_seed_state() const;

    /**
     * @brief Get the first node of the segment
     *
     * @pre The segment has at least one subsegment.
     *
     * @return const Node& The first node of the segment
     */
    const Node& get_initial_node() const;

    /**
     * @brief Get the last node of the segment
     *
     * @pre The segment has at least one subsegment.
     *
     * @return const Node& The last node of the segment
     */
    const Node& get_final_node() const;

    /**
     * @brief Get the state of the trajectory at the beginning of the segment (pre-burn state at the first node)
     *
     * @pre The segment has at least one subsegment.
     *
     * @return const State& The state of the trajectory at the beginning of the segment
     */
    const State& get_initial_state() const;

    /**
     * @brief Get the state of the trajectory at the end of the segment (post-burn state at the last node)
     *
     * @pre The segment has at least one subsegment.
     *
     * @return const State& The state of the trajectory at the end of the segment
     */
    const State& get_final_state() const;

    /**
     * @brief Get the subsegment with the given ID
     *
     * @param id The unique identifier of the subsegment to retrieve
     * @return OptionalRef<const Subsegment> An optional reference to the subsegment with the given ID, or std::nullopt if no such subsegment exists
     */
    OptionalRef<const Subsegment> get_subsegment(std::size_t id) const;

    /**
     * @brief Get the subsegment with the given ID
     *
     * @param id The unique identifier of the subsegment to retrieve
     * @return OptionalRef<Subsegment> An optional reference to the subsegment with the given ID, or std::nullopt if no such subsegment exists
     */
    OptionalRef<Subsegment> get_subsegment(std::size_t id);

    /**
     * @brief Get the node with the given ID from any subsegment of the segment
     *
     * @param id The unique identifier of the node to retrieve
     * @return OptionalRef<const Node> An optional reference to the node with the given ID, or std::nullopt if no such node exists
     */
    OptionalRef<const Node> get_node(std::size_t id) const;

    /**
     * @brief Get the node with the given ID from any subsegment of the segment
     *
     * @param id The unique identifier of the node to retrieve
     * @return OptionalRef<Node> An optional reference to the node with the given ID, or std::nullopt if no such node exists
     */
    OptionalRef<Node> get_node(std::size_t id);

    /**
     * @brief Get the state with the given ID from any node of the segment
     *
     * @param id The unique identifier of the state to retrieve
     * @return OptionalRef<const State> An optional reference to the state with the given ID, or std::nullopt if no such state exists
     */
    OptionalRef<const State> get_state(std::size_t id) const;

    /**
     * @brief Get the state with the given ID from any node of the segment
     *
     * @param id The unique identifier of the state to retrieve
     * @return OptionalRef<State> An optional reference to the state with the given ID, or std::nullopt if no such state exists
     */
    OptionalRef<State> get_state(std::size_t id);

    /**
     * @brief Get the burns at the internal nodes of this segment
     *
     * @return const std::vector<DeltaV>& The burns at the internal nodes of this segment (one per internal node)
     */
    const std::vector<DeltaV>& get_burns() const;

    /**
     * @brief Check if the segment is forward-propagating
     *
     * @return true If the segment is forward-propagating
     * @return false If the segment is backward-propagating
     */
    bool is_forward() const;

  private:
    std::size_t _id;                      //!< Unique identifier for this Segment instance
    std::vector<Subsegment> _subsegments; //!< The subsegments that make up this segment
    std::vector<DeltaV> _burns;           //!< The burns at the internal nodes of this segment (one per internal node)
    bool _isForward; //!< Whether the segment is forward-propagating (true) or backward-propagating (false)
    Time _duration;  //!< The total duration of the segment

    /**
     * @brief Pad the internal burns with zero burns so there is exactly one per internal node
     *
     * @throws std::invalid_argument If there are more burns than internal nodes
     */
    void pad_burns_to_node_count();
};

} // namespace sims_flanagan
} // namespace hermes
} // namespace astrea