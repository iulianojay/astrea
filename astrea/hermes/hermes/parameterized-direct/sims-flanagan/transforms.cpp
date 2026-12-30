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

#include <hermes/parameterized-direct/sims-flanagan/transforms.hpp>

#include <algorithm>
#include <cmath>
#include <stdexcept>

#include <mp-units/systems/si/unit_symbols.h>

#include <hermes/parameterized-direct/sims-flanagan/settings.hpp>
#include <hermes/trajectory/propagation.hpp>

namespace astrea {
namespace hermes {
namespace sims_flanagan {

using mp_units::one;

namespace {

// Subsegments turning further than this along the orbit make Lambert's problem ill-conditioned (it is singular at half
// a revolution, where the transfer plane is undefined)
const Angle MAX_SUBSEGMENT_TRANSFER_ANGLE = 170.0 * mp_units::si::unit_symbols::deg;

// Seed boundaries whose two sides differ by more than this are genuine gaps (defects), not numerical noise
const Distance DEFECT_POSITION_THRESHOLD = 1.0 * mp_units::si::unit_symbols::m;
const Velocity DEFECT_VELOCITY_THRESHOLD = 1.0 * mp_units::si::unit_symbols::mm / mp_units::si::unit_symbols::s;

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

/**
 * @brief Choose the Lambert direction that sends the transfer the same way round as the seed's motion
 *
 * astro::LambertSolver takes the short way round when PROGRADE and r0 x rf points toward +z (or RETROGRADE and -z), so
 * the direction is chosen from where r0 x rf points and whether the short way agrees with the seed's angular momentum.
 *
 * @param initialPosition Where the arc starts
 * @param finalPosition Where the arc ends
 * @param angularMomentum The seed's angular momentum at the start of the arc, which defines the direction of motion
 * @return astro::LambertSolver::OrbitDirection The direction to pass to the Lambert solver
 */
astro::LambertSolver::OrbitDirection choose_lambert_direction(
    const astro::RadiusVector<astro::frames::primary>& initialPosition,
    const astro::RadiusVector<astro::frames::primary>& finalPosition,
    const astro::CartesianVector<SpecificAngularMomentum, astro::frames::primary>& angularMomentum
)
{
    const auto sweep                      = initialPosition.cross(finalPosition);
    const bool isShortWayAlongMotion      = mp_units::is_gteq_zero(sweep.dot(angularMomentum));
    const bool isShortWayCounterclockwise = mp_units::is_gteq_zero(sweep[2]);
    return isShortWayAlongMotion == isShortWayCounterclockwise ? astro::LambertSolver::OrbitDirection::PROGRADE :
                                                                 astro::LambertSolver::OrbitDirection::RETROGRADE;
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
    const std::vector<bool>& segmentDirections,
    const GravParam& mu
)
{
    using VelocityVector = astro::VelocityVector<astro::frames::primary>;

    if (nSegments == 0 || nSubsegmentsPerSegment == 0) {
        throw std::invalid_argument("Need at least one segment and one subsegment.");
    }
    if (!segmentDirections.empty() && segmentDirections.size() != nSegments) {
        throw std::invalid_argument("segmentDirections must have one entry per segment.");
    }
    if (trajectory.get_duration() <= Time::zero()) {
        throw std::invalid_argument("The trajectory has no duration to resample.");
    }

    const std::size_t nSubsegments = nSegments * nSubsegmentsPerSegment;
    const astro::Date& start       = trajectory.get_initial_epoch();
    const Time nodeSpacing         = trajectory.get_duration() / static_cast<double>(nSubsegments);
    const auto compute_node_epoch  = [&](std::size_t node) { return start + nodeSpacing * static_cast<double>(node); };
    const auto is_segment_forward  = [&](std::size_t segment) {
        return segmentDirections.empty() || segmentDirections[segment];
    };

    // Fly each subsegment as the ballistic arc between the seed's positions at its two nodes. A subsegment starts on
    // the seed just after its first node and ends just before its last, so arcs that match the seed reproduce it
    // exactly and any defect the seed has at a node is kept.
    std::vector<VelocityVector> leavingVelocities(nSubsegments);
    std::vector<VelocityVector> arrivingVelocities(nSubsegments);
    std::vector<astro::RadiusVector<astro::frames::primary>> leavingPositions(nSubsegments);
    std::vector<astro::RadiusVector<astro::frames::primary>> arrivingPositions(nSubsegments);
    for (std::size_t ii = 0; ii < nSubsegments; ++ii) {
        const astro::State leaving =
            get_state_at_epoch(trajectory, compute_node_epoch(ii), integrator, spacecraft, ImpulseSide::AFTER);
        const astro::State arriving =
            get_state_at_epoch(trajectory, compute_node_epoch(ii + 1), integrator, spacecraft, ImpulseSide::BEFORE);
        leavingPositions[ii]  = leaving.get_position();
        arrivingPositions[ii] = arriving.get_position();

        const auto angularMomentum = leavingPositions[ii].cross(leaving.get_velocity());
        const Angle transferAngle  = leavingPositions[ii].offset_angle(arrivingPositions[ii]);
        const bool isShortWay = mp_units::is_gteq_zero(leavingPositions[ii].cross(arrivingPositions[ii]).dot(angularMomentum));
        if (!isShortWay || transferAngle > MAX_SUBSEGMENT_TRANSFER_ANGLE) {
            throw std::invalid_argument(
                "A Sims-Flanagan subsegment spans close to half an orbit or more; use more subsegments so Lambert arcs "
                "between "
                "the seed's node positions are well defined."
            );
        }

        const auto [initialVelocity, finalVelocity] = astro::LambertSolver::solve<astro::frames::primary>(
            leavingPositions[ii],
            arrivingPositions[ii],
            nodeSpacing,
            mu,
            choose_lambert_direction(leavingPositions[ii], arrivingPositions[ii], angularMomentum)
        );
        leavingVelocities[ii]  = initialVelocity;
        arrivingVelocities[ii] = finalVelocity;
    }

    // The seed's own velocities before the departure and after the arrival bound the first and last burns
    const VelocityVector departureVelocity =
        get_state_at_epoch(trajectory, compute_node_epoch(0), integrator, spacecraft, ImpulseSide::BEFORE).get_velocity();
    const VelocityVector arrivalVelocity =
        get_state_at_epoch(trajectory, compute_node_epoch(nSubsegments), integrator, spacecraft, ImpulseSide::AFTER).get_velocity();

    // Nodes where the seed itself has a gap keep the seed's own impulse there: the arcs either side are separate pieces
    // and the velocity jump between them is not a burn
    std::vector<bool> isDefectNode(nSubsegments + 1, false);
    for (const Defect& defect : trajectory.get_defects()) {
        if (defect.position <= DEFECT_POSITION_THRESHOLD && defect.velocity <= DEFECT_VELOCITY_THRESHOLD) { continue; }
        for (std::size_t node = 1; node < nSubsegments; ++node) {
            if (trajectory.find_boundary_at_epoch(compute_node_epoch(node)) == defect.boundary) {
                isDefectNode[node] = true;
            }
        }
    }

    // Elsewhere each node's burn is the jump from the arriving arc's velocity to the leaving arc's
    const auto compute_node_burn = [&](std::size_t node) {
        if (isDefectNode[node]) { return DeltaV(get_impulse_delta_v_at_epoch(trajectory, compute_node_epoch(node))); }
        const VelocityVector& before = node == 0 ? departureVelocity : arrivingVelocities[node - 1];
        const VelocityVector& after  = node == nSubsegments ? arrivalVelocity : leavingVelocities[node];
        return DeltaV(VelocityVector(after - before));
    };

    TrajectorySettings settings{
        .segmentSettings = {}, .initialBurn = compute_node_burn(0), .finalBurn = compute_node_burn(nSubsegments), .segBurns = {}
    };
    for (std::size_t ii = 0; ii < nSegments; ++ii) {
        const std::size_t first = ii * nSubsegmentsPerSegment;
        const std::size_t last  = first + nSubsegmentsPerSegment;

        // Forward seeds are the pre-burn state at the first node, backward seeds the post-burn state at the last node,
        // both on the Lambert arcs, so applying the node's burn lands exactly on the neighbouring arc
        const astro::State seed =
            is_segment_forward(ii) ?
                astro::State{ astro::Cartesian<astro::frames::primary>(
                                  leavingPositions[first],
                                  VelocityVector(leavingVelocities[first] - compute_node_burn(first).get_delta_v())
                              ),
                              compute_node_epoch(first) } :
                astro::State{ astro::Cartesian<astro::frames::primary>(
                                  arrivingPositions[last - 1],
                                  VelocityVector(arrivingVelocities[last - 1] + compute_node_burn(last).get_delta_v())
                              ),
                              compute_node_epoch(last) };

        // Nodes first and last belong to the trajectory (departure, junction or arrival); the rest are internal
        std::vector<DeltaV> internalBurns;
        for (std::size_t node = first + 1; node < last; ++node) {
            internalBurns.push_back(compute_node_burn(node));
        }
        settings.segmentSettings.push_back(
            SegmentSettings{ .nSubsegments = nSubsegmentsPerSegment,
                             .isForward    = is_segment_forward(ii),
                             .duration     = nodeSpacing * static_cast<double>(nSubsegmentsPerSegment),
                             .subsegBurns  = std::move(internalBurns),
                             .seedState    = State(seed) }
        );
        if (ii + 1 < nSegments) { settings.segBurns.push_back(compute_node_burn(last)); }
    }
    return Trajectory(settings);
}

} // namespace sims_flanagan
} // namespace hermes
} // namespace astrea
