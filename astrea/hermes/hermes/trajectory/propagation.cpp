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

#include <hermes/trajectory/propagation.hpp>

#include <algorithm>
#include <stdexcept>

namespace astrea {
namespace hermes {

using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::ms;
using mp_units::si::unit_symbols::s;

namespace {

// Arcs shorter than this are not propagated
const Time NEGLIGIBLE_DURATION = 1.0 * ms;

void require_ballistic_arc(const Arc& arc)
{
    if (arc.control != ArcControl::BALLISTIC) { throw std::invalid_argument("Only ballistic arcs can be propagated."); }
}

// Propagates an arc from its seed side to the given epoch
astro::State propagate_arc_to_epoch(const Arc& arc, const astro::Date& epoch, astro::Integrator& integrator, astro::Vehicle& vehicle)
{
    require_ballistic_arc(arc);
    const bool forward       = arc.direction == PropagationDirection::FORWARD;
    const astro::State& seed = forward ? arc.initialState : arc.finalState;
    const Time dt            = epoch - seed.get_epoch();
    if (mp_units::abs(dt) < NEGLIGIBLE_DURATION) { return seed; }
    return integrator.propagate_no_storage(seed, dt, vehicle);
}

} // namespace

astro::State
    get_state_at_epoch(const Trajectory& trajectory, const astro::Date& epoch, astro::Integrator& integrator, astro::Vehicle& vehicle, ImpulseSide side)
{
    const auto& arcs = trajectory.get_arcs();
    if (const auto boundary = trajectory.find_boundary_at_epoch(epoch)) {
        if (side == ImpulseSide::BEFORE) {
            return (*boundary > 0) ? arcs[*boundary - 1].finalState : trajectory.get_initial_state();
        }
        return (*boundary < arcs.size()) ? arcs[*boundary].initialState : trajectory.get_final_state();
    }
    for (const auto& arc : arcs) {
        if (epoch - arc.get_start() > Time::zero() && arc.get_end() - epoch > Time::zero()) {
            return propagate_arc_to_epoch(arc, epoch, integrator, vehicle);
        }
    }
    throw std::out_of_range("Epoch is outside the trajectory.");
}

std::vector<astro::StateHistory> propagate_all_arcs(const Trajectory& trajectory, astro::Integrator& integrator, astro::Vehicle& vehicle)
{
    std::vector<astro::StateHistory> histories;
    for (const auto& arc : trajectory.get_arcs()) {
        require_ballistic_arc(arc);
        const bool forward = arc.direction == PropagationDirection::FORWARD;
        if (arc.get_duration() < NEGLIGIBLE_DURATION) {
            astro::StateHistory history;
            history.insert(forward ? arc.initialState : arc.finalState);
            histories.push_back(history);
            continue;
        }
        histories.push_back(
            forward ? integrator.propagate(arc.initialState, arc.get_duration(), vehicle) :
                      integrator.propagate(arc.finalState, -arc.get_duration(), vehicle)
        );
    }
    return histories;
}

Distance RoundTripReport::get_max_position_error() const
{
    Distance worst = 0.0 * km;
    for (const auto& residual : arcs) {
        worst = std::max(worst, residual.position);
    }
    for (const auto& defect : defects) {
        worst = std::max(worst, defect.position);
    }
    return worst;
}

Velocity RoundTripReport::get_max_velocity_error() const
{
    Velocity worst = 0.0 * km / s;
    for (const auto& residual : arcs) {
        worst = std::max(worst, residual.velocity);
    }
    for (const auto& defect : defects) {
        worst = std::max(worst, defect.velocity);
    }
    return worst;
}

RoundTripReport check_round_trip(const Trajectory& trajectory, astro::Integrator& integrator, astro::Vehicle& vehicle)
{
    RoundTripReport report{ .arcs = {}, .defects = trajectory.get_defects() };
    const auto& arcs = trajectory.get_arcs();
    for (std::size_t ii = 0; ii < arcs.size(); ++ii) {
        const Arc& arc             = arcs[ii];
        const bool forward         = arc.direction == PropagationDirection::FORWARD;
        const astro::State& farEnd = forward ? arc.finalState : arc.initialState;
        const astro::State reached = propagate_arc_to_epoch(arc, farEnd.get_epoch(), integrator, vehicle);
        report.arcs.push_back(
            ArcResidual{ .arc      = ii,
                         .position = (reached.get_position() - farEnd.get_position()).norm(),
                         .velocity = (reached.get_velocity() - farEnd.get_velocity()).norm() }
        );
    }
    return report;
}

} // namespace hermes
} // namespace astrea
