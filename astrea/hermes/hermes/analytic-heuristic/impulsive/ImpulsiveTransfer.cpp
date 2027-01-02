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

#include <hermes/analytic-heuristic/impulsive/ImpulsiveTransfer.hpp>

#include <algorithm>
#include <cmath>
#include <format>
#include <stdexcept>
#include <utility>


namespace astrea {
namespace hermes {
namespace impulsive {

using mp_units::one;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::ms;
using mp_units::si::unit_symbols::s;

namespace {

//! Coasts this short are treated as instantaneous (they match the shared trajectory's boundary tolerance)
const Time MIN_ARC_DURATION = 1.0 * ms;

/**
 * @brief Propagate a coast analytically (two-body) from its initial state
 *
 * @param coast The coast to propagate
 * @param dt The time since the start of the coast
 * @param mu The gravitational parameter of the central body
 * @return astro::Cartesian<astro::frames::primary> The state dt after the start of the coast
 * @throws std::invalid_argument If the coast does not start on a closed orbit
 */
astro::Cartesian<astro::frames::primary> compute_coast_state_after(const CoastArc& coast, const Time& dt, const GravParam& mu)
{
    const Conic conic        = Conic::build_from_state(coast.initialState, mu);
    const Angle startAnomaly = conic.compute_true_anomaly_of_direction(coast.initialState.get_position().direction());
    return conic.compute_state_at_true_anomaly(conic.compute_true_anomaly_after_time(startAnomaly, dt));
}

} // namespace

std::string describe_burn(const ImpulsiveBurn& burn)
{
    std::string description = to_string(burn.purpose);
    if (burn.limitedByMaxDeltaV) { description += " (limited)"; }
    return description;
}

std::string to_string(BurnPurpose purpose)
{
    switch (purpose) {
        case BurnPurpose::SHAPE_CHANGE: return "shape change";
        case BurnPurpose::PLANE_CHANGE: return "plane change";
        case BurnPurpose::SHAPE_AND_PLANE_CHANGE: return "shape and plane change";
        case BurnPurpose::PHASING_ENTRY: return "phasing entry";
        case BurnPurpose::PHASING_EXIT: return "phasing exit";
    }
    return "unknown";
}

ImpulsiveTransfer::ImpulsiveTransfer(std::string name, const GravParam& mu, std::vector<CoastArc> coasts, std::vector<ImpulsiveBurn> burns) :
    _name(std::move(name)),
    _mu(mu),
    _coasts(std::move(coasts)),
    _burns(std::move(burns))
{
    if (_coasts.size() != _burns.size() + 1) {
        throw std::invalid_argument("An impulsive transfer needs exactly one more coast than burns.");
    }
}

Velocity ImpulsiveTransfer::get_total_delta_v() const
{
    Velocity total = 0.0 * km / s;
    for (const auto& burn : _burns) {
        total += burn.deltaV.norm();
    }
    return total;
}

Time ImpulsiveTransfer::get_duration() const
{
    Time total = Time::zero();
    for (const auto& coast : _coasts) {
        total += coast.duration;
    }
    return total;
}

astro::State ImpulsiveTransfer::get_initial_state() const
{
    return astro::State{ _coasts.front().initialState, _coasts.front().start };
}

astro::State ImpulsiveTransfer::get_final_state() const
{
    const CoastArc& last = _coasts.back();
    return astro::State{ compute_coast_state_after(last, last.duration, _mu), last.start + last.duration };
}

astro::StateHistory ImpulsiveTransfer::sample_states(const Time& step) const
{
    if (step <= Time::zero()) { throw std::invalid_argument("Sampling step must be positive."); }


    astro::StateHistory history;
    for (const auto& coast : _coasts) {
        // Number of whole steps along the coast; the end of the coast is always included
        const auto nSteps = static_cast<std::size_t>(std::ceil((coast.duration / step).numerical_value_in(one)));
        for (std::size_t ii = 0; ii <= nSteps; ++ii) {
            const Time dt = std::min(step * static_cast<double>(ii), coast.duration);
            history.insert(astro::State{ compute_coast_state_after(coast, dt, _mu), coast.start + dt });
        }
    }
    return history;
}

hermes::Trajectory ImpulsiveTransfer::convert_to_trajectory() const
{
    // Instantaneous coasts become arc boundaries rather than zero-length arcs
    std::vector<Arc> arcs;
    for (const auto& coast : _coasts) {
        if (coast.duration <= MIN_ARC_DURATION) { continue; }
        arcs.push_back(
            Arc{ .initialState = astro::State{ coast.initialState, coast.start },
                 .finalState = astro::State{ compute_coast_state_after(coast, coast.duration, _mu), coast.start + coast.duration },
                 .control   = ArcControl::BALLISTIC,
                 .segment   = arcs.size(),
                 .direction = PropagationDirection::FORWARD }
        );
    }
    if (arcs.empty()) { throw std::invalid_argument("Transfer has no coast long enough to form an arc."); }

    // Burns with no coast between them happen at the same place and time, so they share one impulse
    std::vector<Impulse> impulses;
    for (const auto& burn : _burns) {
        const bool sameBoundary = !impulses.empty() && mp_units::abs(burn.epoch - impulses.back().epoch) <= MIN_ARC_DURATION;
        if (sameBoundary) {
            impulses.back().deltaV += burn.deltaV;
            impulses.back().label += " + " + describe_burn(burn);
        }
        else {
            impulses.push_back(Impulse{ .epoch = burn.epoch, .deltaV = burn.deltaV, .label = describe_burn(burn) });
        }
    }
    return hermes::Trajectory(std::move(arcs), std::move(impulses), { .source = "impulsive", .description = _name });
}

} // namespace impulsive
} // namespace hermes
} // namespace astrea
