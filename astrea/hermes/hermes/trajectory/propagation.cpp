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
#include <optional>
#include <stdexcept>

namespace astrea {
namespace hermes {

using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::ms;
using mp_units::si::unit_symbols::s;

namespace {

// Arcs and windows shorter than this are not propagated
const Time NEGLIGIBLE_DURATION = 1.0 * ms;

/**
 * @brief A stretch of an arc with constant thrust (or none)
 */
struct ConstantThrustWindow {
    astro::Date start;                             //!< When the window starts
    astro::Date end;                               //!< When the window ends
    std::optional<astro::ThrustInterval> interval; //!< The thrust over the window, if any
};

/**
 * @brief Split an arc at its thrust-interval edges so every window has one constant thrust or none
 *
 * Coast gaps shorter than NEGLIGIBLE_DURATION (before, between or after the intervals) are dropped.
 *
 * @param arc The arc to split; its thrust profile must lie within it
 * @return std::vector<ConstantThrustWindow> The windows, in increasing time order
 */
std::vector<ConstantThrustWindow> build_constant_thrust_windows(const Arc& arc)
{
    std::vector<ConstantThrustWindow> windows;
    astro::Date cursor = arc.get_start();
    for (const auto& interval : arc.thrustProfile.get_intervals()) {
        if (interval.start - cursor > NEGLIGIBLE_DURATION) {
            windows.push_back({ cursor, interval.start, std::nullopt });
        }
        windows.push_back({ interval.start, interval.end, interval });
        cursor = interval.end;
    }

    if (arc.get_end() - cursor > NEGLIGIBLE_DURATION) { windows.push_back({ cursor, arc.get_end(), std::nullopt }); }
    return windows;
}

/**
 * @brief Build the vehicle to fly over one constant-thrust window
 *
 * @param window The window to fly
 * @param spacecraft The spacecraft providing every physical property
 * @return astro::Vehicle The bare spacecraft for a coast window, or a ProfiledThrustVehicle flying the window's single
 * interval for a thrust window
 */
astro::Vehicle build_window_vehicle(const ConstantThrustWindow& window, const astro::Spacecraft& spacecraft)
{
    if (!window.interval) { return astro::Vehicle(spacecraft); }
    return astro::Vehicle(astro::ProfiledThrustVehicle(spacecraft, astro::ThrustProfile({ *window.interval })));
}

/**
 * @brief Propagate an arc from its seed side to an epoch within it, one constant-thrust window at a time
 *
 * Forward arcs are propagated from their initial state, backward arcs from their final state (visiting the windows in
 * reverse). Propagating window by window keeps integrator steps from straddling a thrust discontinuity. Steps shorter
 * than NEGLIGIBLE_DURATION are skipped.
 *
 * @param arc The arc to propagate
 * @param epoch The epoch to stop at; it should lie within the arc
 * @param integrator The integrator (and equations of motion) used for propagation
 * @param spacecraft The spacecraft flown along the arc
 * @param history If not null, every propagated state (including the seed) is inserted into this history
 * @return astro::State The state reached at the epoch
 */
astro::State propagate_arc_to_epoch(
    const Arc& arc,
    const astro::Date& epoch,
    astro::Integrator& integrator,
    const astro::Spacecraft& spacecraft,
    astro::StateHistory* history = nullptr
)
{
    const bool forward = arc.direction == PropagationDirection::FORWARD;
    auto windows       = build_constant_thrust_windows(arc);
    if (!forward) { std::reverse(windows.begin(), windows.end()); }

    astro::State state = forward ? arc.initialState : arc.finalState;
    if (history) { history->insert(state); }

    for (const auto& window : windows) {
        // Stop at the requested epoch, which may fall inside this window
        const astro::Date windowFar = forward ? window.end : window.start;
        const bool lastWindow = forward ? (epoch - window.end <= Time::zero()) : (window.start - epoch <= Time::zero());
        const astro::Date target = lastWindow ? epoch : windowFar;
        const Time dt            = target - state.get_epoch();

        if (mp_units::abs(dt) >= NEGLIGIBLE_DURATION) {
            const astro::Vehicle vehicle = build_window_vehicle(window, spacecraft);
            if (history) {
                const astro::StateHistory windowHistory = integrator.propagate(state, dt, vehicle);
                history->insert(windowHistory);
                // Histories are sorted by epoch, so the far end of a backward window is its first state
                state = forward ? windowHistory.last() : windowHistory.first();
            }
            else {
                state = integrator.propagate_no_storage(state, dt, vehicle);
            }
        }
        if (lastWindow) { break; }
    }
    return state;
}

} // namespace

astro::State
    get_state_at_epoch(const Trajectory& trajectory, const astro::Date& epoch, astro::Integrator& integrator, const astro::Spacecraft& spacecraft, ImpulseSide side)
{
    const auto& arcs = trajectory.get_arcs();

    // Boundary states are stored, so return them directly (no propagation, no ambiguity about the impulse side)
    if (const auto boundary = trajectory.find_boundary_at_epoch(epoch)) {
        if (side == ImpulseSide::BEFORE) {
            return (*boundary > 0) ? arcs[*boundary - 1].finalState : trajectory.get_initial_state();
        }
        return (*boundary < arcs.size()) ? arcs[*boundary].initialState : trajectory.get_final_state();
    }

    for (const auto& arc : arcs) {
        if (epoch - arc.get_start() > Time::zero() && arc.get_end() - epoch > Time::zero()) {
            return propagate_arc_to_epoch(arc, epoch, integrator, spacecraft);
        }
    }
    throw std::out_of_range("Epoch is outside the trajectory.");
}

std::vector<astro::StateHistory>
    propagate_all_arcs(const Trajectory& trajectory, astro::Integrator& integrator, const astro::Spacecraft& spacecraft)
{
    std::vector<astro::StateHistory> histories;
    for (const auto& arc : trajectory.get_arcs()) {
        astro::StateHistory history;
        const bool forward = arc.direction == PropagationDirection::FORWARD;
        propagate_arc_to_epoch(arc, forward ? arc.get_end() : arc.get_start(), integrator, spacecraft, &history);
        histories.push_back(std::move(history));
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

RoundTripReport check_round_trip(const Trajectory& trajectory, astro::Integrator& integrator, const astro::Spacecraft& spacecraft)
{
    RoundTripReport report{ .arcs = {}, .defects = trajectory.get_defects() };

    const auto& arcs = trajectory.get_arcs();
    for (std::size_t ii = 0; ii < arcs.size(); ++ii) {
        const Arc& arc             = arcs[ii];
        const bool forward         = arc.direction == PropagationDirection::FORWARD;
        const astro::State& farEnd = forward ? arc.finalState : arc.initialState;
        const astro::State reached = propagate_arc_to_epoch(arc, farEnd.get_epoch(), integrator, spacecraft);
        report.arcs.push_back(
            ArcResidual{ .arc      = ii,
                         .position = (reached.get_position() - farEnd.get_position()).norm(),
                         .velocity = (reached.get_velocity() - farEnd.get_velocity()).norm() }
        );
    }
    return report;
}

Time snap_duration_to_date_resolution(const astro::Date& start, const Time& duration)
{
    return (start + duration) - start;
}

} // namespace hermes
} // namespace astrea
