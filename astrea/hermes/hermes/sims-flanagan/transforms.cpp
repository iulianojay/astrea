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

#include <hermes/sims-flanagan/transforms.hpp>

#include <algorithm>
#include <cmath>
#include <stdexcept>

#include <hermes/sims-flanagan/settings.hpp>
#include <hermes/trajectory/propagation.hpp>

namespace astrea {
namespace hermes {
namespace sims_flanagan {

using mp_units::one;

namespace {

// Thrust pieces shorter than this are ignored when lumping continuous thrust onto nodes
const Time MIN_THRUST_PIECE = 1.0 * mp_units::si::unit_symbols::ms;

/**
 * @brief Append a burn to a list of impulses, unless it is zero
 *
 * @param impulses The impulses to append to
 * @param epoch The epoch of the burn
 * @param burn The burn to append
 * @param label The label to give the impulse
 */
void add_nonzero_impulse(std::vector<Impulse>& impulses, const astro::Date& epoch, const DeltaV& burn, const std::string& label)
{
    if (burn.get_delta_v().norm() > Velocity::zero()) {
        impulses.push_back(Impulse{ .epoch = epoch, .deltaV = burn.get_delta_v(), .label = label });
    }
}

/**
 * @brief Get the delta-v of the impulse exactly at an epoch of a shared trajectory
 *
 * @param trajectory The shared trajectory to search
 * @param epoch The epoch to look up (matched to a boundary within the trajectory's epoch tolerance)
 * @return astro::VelocityVector<astro::frames::primary> The delta-v of the impulse at the epoch, or zero if there is none
 */
astro::VelocityVector<astro::frames::primary>
    get_impulse_delta_v_at_epoch(const hermes::Trajectory& trajectory, const astro::Date& epoch)
{
    if (const auto boundary = trajectory.find_boundary_at_epoch(epoch)) {
        if (const auto impulse = trajectory.get_impulse_at_boundary(*boundary)) { return impulse->get().deltaV; }
    }
    return astro::VelocityVector<astro::frames::primary>{};
}

} // namespace

hermes::Trajectory convert_to_trajectory(const Trajectory& propagated, const std::string& description)
{
    std::vector<Arc> arcs;
    std::vector<Impulse> impulses;
    const auto& segments = propagated.get_segments();

    for (std::size_t ii = 0; ii < segments.size(); ++ii) {
        const auto& segment     = segments[ii];
        const auto& subsegments = segment.get_subsegments();
        const auto direction    = segment.is_forward() ? PropagationDirection::FORWARD : PropagationDirection::BACKWARD;

        // The burn at the segment's first node is the departure burn for the first segment and a junction burn otherwise
        const astro::Date& segmentStart = segment.get_initial_node().get_state_in().get_state().get_epoch();
        if (ii == 0) { add_nonzero_impulse(impulses, segmentStart, propagated.get_initial_burn(), "departure"); }
        else {
            add_nonzero_impulse(impulses, segmentStart, propagated.get_burns()[ii - 1], "junction");
        }

        // Each subsegment is one ballistic arc between its post-burn initial state and pre-burn final state
        for (std::size_t jj = 0; jj < subsegments.size(); ++jj) {
            const auto& subsegment = subsegments[jj];
            if (jj > 0) {
                add_nonzero_impulse(
                    impulses, subsegment.get_initial_node().get_state_in().get_state().get_epoch(), segment.get_burns()[jj - 1], "internal"
                );
            }
            arcs.push_back(
                Arc{ .initialState = subsegment.get_initial_node().get_state_out().get_state(),
                     .finalState   = subsegment.get_final_node().get_state_in().get_state(),
                     .control      = ArcControl::BALLISTIC,
                     .segment      = ii,
                     .direction    = direction }
            );
        }
    }

    add_nonzero_impulse(impulses, segments.back().get_final_node().get_state_in().get_state().get_epoch(), propagated.get_final_burn(), "arrival");

    return hermes::Trajectory(std::move(arcs), std::move(impulses), { .source = "sims-flanagan", .description = description });
}

Trajectory convert_from_trajectory(
    const hermes::Trajectory& trajectory,
    std::size_t nSegments,
    std::size_t nSubsegmentsPerSegment,
    astro::Integrator& integrator,
    const astro::Spacecraft& spacecraft,
    const std::vector<bool>& segmentDirections
)
{
    if (nSegments == 0 || nSubsegmentsPerSegment == 0) {
        throw std::invalid_argument("Need at least one segment and one subsegment.");
    }
    if (!segmentDirections.empty() && segmentDirections.size() != nSegments) {
        throw std::invalid_argument("segmentDirections must have one entry per segment.");
    }
    if (trajectory.get_duration() <= Time::zero()) {
        throw std::invalid_argument("The trajectory has no duration to resample.");
    }

    const std::size_t nNodes      = nSegments * nSubsegmentsPerSegment;
    const astro::Date& start      = trajectory.get_initial_epoch();
    const Time nodeSpacing        = trajectory.get_duration() / static_cast<double>(nNodes);
    const auto compute_node_epoch = [&](std::size_t node) { return start + nodeSpacing * static_cast<double>(node); };
    const auto is_segment_forward = [&](std::size_t segment) {
        return segmentDirections.empty() || segmentDirections[segment];
    };

    // One accumulated burn per node: nNodes subsegments have nNodes + 1 nodes
    std::vector<astro::VelocityVector<astro::frames::primary>> nodeBurns(nNodes + 1);
    const auto find_nearest_node = [&](const astro::Date& epoch) {
        const double position = ((epoch - start) / nodeSpacing).numerical_value_in(one);
        return static_cast<std::size_t>(std::clamp(std::lround(position), 0L, static_cast<long>(nNodes)));
    };

    // Lump continuous thrust onto nodes: cut each interval at the node windows (half a spacing either side of each node)
    for (const auto& arc : trajectory.get_arcs()) {
        for (const auto& interval : arc.thrustProfile.get_intervals()) {
            astro::Date pieceStart = interval.start;
            while (interval.end - pieceStart > MIN_THRUST_PIECE) {
                // Probe just inside the piece so a start on a window edge picks the window the piece runs into, not the previous one
                const astro::Date middleProbe = pieceStart + MIN_THRUST_PIECE / 2.0;
                const std::size_t node        = find_nearest_node(middleProbe);
                const astro::Date windowEnd   = compute_node_epoch(node) + nodeSpacing / 2.0;
                const astro::Date pieceEnd =
                    (windowEnd - interval.end < Time::zero() && node < nNodes) ? windowEnd : interval.end;

                // Thrust direction is RIC, so rotate it to inertial at the piece midpoint before lumping
                const astro::Date middle = pieceStart + (pieceEnd - pieceStart) / 2.0;
                const astro::State state = get_state_at_epoch(trajectory, middle, integrator, spacecraft);
                const auto ricFrame = astro::frames::dynamic::ric.instantaneous(state.get_position(), state.get_velocity());
                nodeBurns[node] += ricFrame.rotate_out_of_this_frame(interval.direction, middle) *
                                   (interval.acceleration * (pieceEnd - pieceStart));
                pieceStart = pieceEnd;
            }
        }
    }

    // Lump every impulse onto its nearest node
    for (const auto& impulse : trajectory.get_impulses()) {
        nodeBurns[find_nearest_node(impulse.epoch)] += impulse.deltaV;
    }

    TrajectorySettings settings{
        .segmentSettings = {}, .initialBurn = DeltaV(nodeBurns.front()), .finalBurn = DeltaV(nodeBurns.back()), .segBurns = {}
    };
    for (std::size_t ii = 0; ii < nSegments; ++ii) {
        const std::size_t first = ii * nSubsegmentsPerSegment;
        const std::size_t last  = first + nSubsegmentsPerSegment;

        // Forward seeds sit before the first node's burn on the leaving arc; backward seeds after the last node's burn
        // on the arriving arc. Only an impulse exactly at the node is removed or added; lumped impulses are applied by
        // the Sims-Flanagan burns themselves.
        astro::State seed;
        if (is_segment_forward(ii)) {
            const astro::Date epoch = compute_node_epoch(first);
            seed                    = apply_delta_v(
                get_state_at_epoch(trajectory, epoch, integrator, spacecraft, ImpulseSide::AFTER),
                -get_impulse_delta_v_at_epoch(trajectory, epoch)
            );
        }
        else {
            const astro::Date epoch = compute_node_epoch(last);
            seed                    = apply_delta_v(
                get_state_at_epoch(trajectory, epoch, integrator, spacecraft, ImpulseSide::BEFORE),
                get_impulse_delta_v_at_epoch(trajectory, epoch)
            );
        }

        // Nodes first and last belong to the trajectory (departure, junction or arrival); the rest are internal
        std::vector<DeltaV> internalBurns;
        for (std::size_t node = first + 1; node < last; ++node) {
            internalBurns.emplace_back(nodeBurns[node]);
        }
        settings.segmentSettings.push_back(
            SegmentSettings{ .nSubsegments = nSubsegmentsPerSegment,
                             .isForward    = is_segment_forward(ii),
                             .duration     = nodeSpacing * static_cast<double>(nSubsegmentsPerSegment),
                             .subsegBurns  = std::move(internalBurns),
                             .seedState    = State(seed) }
        );
        if (ii + 1 < nSegments) { settings.segBurns.emplace_back(nodeBurns[last]); }
    }
    return Trajectory(settings);
}

} // namespace sims_flanagan
} // namespace hermes
} // namespace astrea
