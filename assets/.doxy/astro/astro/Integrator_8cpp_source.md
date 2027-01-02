

# File Integrator.cpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**propagation**](dir_55ae0edd352c6621ebfa1115f28a0fff.md) **>** [**numerical**](dir_89452d20321c19f5539a283cd906a79c.md) **>** [**Integrator.cpp**](Integrator_8cpp.md)

[Go to the documentation of this file](Integrator_8cpp.md)


```C++
/*
 * The GNU Lesser General Public License (LGPL)
 *
 * Copyright (c) 2025-2026 Jay Iuliano
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 */

#include <astro/propagation/numerical/Integrator.hpp>

#include <ctime>
#include <fstream>
#include <iostream>
#include <math.h>
#include <vector>

#include <mp-units/math.h>
#include <mp-units/systems/si.h>

#include <math/math.hpp>
#include <units/units.hpp>

#include <astro/platforms/Vehicle.hpp>
#include <astro/propagation/equations_of_motion/TwoBody.hpp>
#include <astro/propagation/event_detection/Event.hpp>
#include <astro/propagation/event_detection/EventDetector.hpp>
#include <astro/state/StateHistory.hpp>
#include <astro/state/orbital_elements.hpp>
#include <astro/state/orbital_elements/OrbitalElements.hpp>
#include <astro/time/Interval.hpp>
#include <astro/types/typedefs.hpp>

using namespace mp_units;
using mp_units::si::unit_symbols::ms;
using mp_units::si::unit_symbols::s;

namespace astrea {
namespace astro {

Integrator::Integrator(const Integrator& other) :
    RungeKuttaIntegrator(other)
{
    copy_settings_from(other);
    _eom = other._eom ? other._eom->clone() : nullptr;
}

Integrator::Integrator(Integrator&& other) noexcept :
    RungeKuttaIntegrator(other)
{
    copy_settings_from(other);
    _eom = std::move(other._eom);
}

Integrator& Integrator::operator=(const Integrator& other)
{
    if (this != &other) {
        RungeKuttaIntegrator::operator=(other);
        copy_settings_from(other);
        _eom = other._eom ? other._eom->clone() : nullptr;
    }
    return *this;
}

Integrator& Integrator::operator=(Integrator&& other)
{
    if (this != &other) {
        RungeKuttaIntegrator::operator=(other);
        copy_settings_from(other);
        _eom = std::move(other._eom);
    }
    return *this;
}

void Integrator::copy_settings_from(const Integrator& other)
{
    _store         = other._store;
    _eventDetector = other._eventDetector;
    _schedule      = other._schedule;
    _stepWatchers  = other._stepWatchers;
    _propagateStm  = other._propagateStm;
}

StateHistory Integrator::propagate(const State& state0, const Date& endEpoch, Vehicle vehicle)
{
    const Time propTime = endEpoch - state0.get_epoch();
    return propagate(state0, propTime, vehicle);
}

StateHistory Integrator::propagate(const State& state0, const Time& propTime, Vehicle vehicle)
{
    setup();

    if (_schedule.get_scheduled_dates().empty()) { return propagate_impl(state0, propTime, vehicle); }

    // Erase anything in the schedule that is outside the propagation interval
    const Date finalEpoch            = state0.get_epoch() + propTime;
    std::vector<Date> scheduledDates = _schedule.get_scheduled_dates();
    for (auto it = scheduledDates.rbegin(); it != scheduledDates.rend();) {
        if (*it < state0.get_epoch() || *it > finalEpoch) {
            it = decltype(it)(scheduledDates.erase(std::next(it).base()));
        }
        else {
            ++it;
        }
    }

    // Propagate in segments between scheduled dates, triggering events at each scheduled date
    StateHistory fullStateHistory;
    State state = state0;
    for (std::size_t ii = 0; ii < scheduledDates.size(); ++ii) {
        const Date nextEpoch            = scheduledDates[ii];
        const Time timeToNextEpoch      = nextEpoch - state.get_epoch();
        const StateHistory stateHistory = propagate_impl(state, timeToNextEpoch, vehicle);

        // Merge state history
        fullStateHistory.insert(stateHistory);

        // Trigger events at the scheduled date
        State stateAtEvent = stateHistory.get_state_at(nextEpoch);
        _schedule.trigger_scheduled_events(nextEpoch, timeToNextEpoch, stateAtEvent, vehicle);

        // Update initial state for next propagation segment
        state = stateAtEvent;
    }
    return fullStateHistory;
}

State Integrator::propagate_no_storage(const State& state0, const Time& propTime, Vehicle vehicle)
{
    // Restore storage afterwards so later propagate() calls on this integrator still record the history
    _store             = false;
    const State result = propagate(state0, propTime, vehicle).last();
    _store             = true;
    return result;
}

State Integrator::propagate_no_storage(const State& state0, const Date& endEpoch, Vehicle vehicle)
{
    return propagate_no_storage(state0, endEpoch - state0.get_epoch(), vehicle);
}

void Integrator::set_schedule(const Schedule& schedule) { _schedule = schedule; }

void Integrator::clear() { _schedule.clear(); }

void Integrator::add_event(const Event& event) { _eventDetector.add_event(event); }

void Integrator::add_events(const std::vector<Event>& events)
{
    for (const auto& event : events) {
        add_event(event);
    }
}

void Integrator::clear_events() { _eventDetector.clear_events(); }

StateHistory Integrator::propagate_impl(const State& state0, const Time& propTime, Vehicle vehicle)
{
    const bool forwardTime = (propTime > 0.0 * s);

    State state = state0.convert_to_set(_eom->get_expected_set_id());
    if (_propagateStm) { state.initialize_stm(); }

    // Backward propagation visits epochs in decreasing order, so prepend to keep the history sorted by epoch
    _history = StateHistory();
    if (_store) { record(state, forwardTime); }

    integrate(state, propTime, vehicle);

    // Always store last state, even on failure to get last valid state
    record(state, forwardTime);

    if (!_eventDetector.get_events().empty()) { _history.set_event_times(_eventDetector.get_event_times(_epoch0)); }

    return std::move(_history);
}

void Integrator::setup()
{
    if (!_eom) { _eom = std::make_unique<TwoBody>(); };
    reset_stepper();
}

void Integrator::record(const State& state, bool isForward)
{
    if (isForward) { _history.fast_append(state); }
    else {
        _history.fast_prepend(state);
    }
}

StatePartial Integrator::evaluate_rate(const Time& time, const State& state, Vehicle& vehicle)
{
    count_evaluation();

    // TODO: Figure out how to get rid of this copy
    State stateTemp = state;
    stateTemp.set_epoch(_epoch0 + time);

    return _eom->operator()(stateTemp, vehicle);
}

Unitless Integrator::compute_max_error(const State& stateNew, const State& stateError) const
{
    using std::abs;
    using std::isinf;
    using std::isnan;

    Unitless maxError           = 0.0 * astrea::detail::unitless;
    const auto stateErrorScaled = stateError.force_to_double_vector();
    const auto stateNewScaled   = stateNew.force_to_double_vector();
    for (std::size_t ii = 0; ii < stateErrorScaled.size(); ++ii) {
        const auto err = abs(stateErrorScaled[ii]) / (_ABS_TOL + abs(stateNewScaled[ii]) * _REL_TOL);
        if (err > maxError) { maxError = err; }

        // Catch NaN/Inf values and unreasonably large error estimates
        if (isinf(stateNewScaled[ii]) || isnan(stateNewScaled[ii]) || isinf(stateErrorScaled[ii]) ||
            isnan(stateErrorScaled[ii]) || abs(stateErrorScaled[ii]) > 1.0e6 * astrea::detail::unitless) {
            /* 1e6 is arbitrily chosen but is a safe bet for orbital calculations.
               If the step is legitimate, but just very large, this will just force
               it to lower the step slightly and try again without killing the run */
            maxError = 2.0 * astrea::detail::unitless; // Force step failure
        }
    }

    return maxError;
}

StepEventOutcome Integrator::check_events(Time& time, State& state, Vehicle& vehicle)
{
    const EventDetectionResult result = _eventDetector.detect_and_trigger_events(time, state, vehicle);
    if (!result.isTerminal && result.eventTriggered && _store) {
        // Events may modify the state, so replace the last recorded state with the modified one
        _history.pop_back();
        _history.insert(state);
    }
    return { .isTerminal = result.isTerminal, .eventTriggered = result.eventTriggered };
}

bool Integrator::is_valid(const Time& time, const State& state) const
{
    if (isinf(abs(time)) || isnan(abs(time))) { return false; }
    for (const auto& x : state.force_to_double_vector()) {
        if (isinf(abs(x)) || isnan(abs(x))) { return false; }
    }
    return true;
}

void Integrator::on_step(const Time& time, const State& state, const Vehicle& vehicle, bool isForward)
{
    for (const auto& watcher : _stepWatchers) {
        watcher(time, state, vehicle);
    }
    if (_store) { record(state, isForward); }
}

void Integrator::add_step_watcher(const StepWatcher& watcher) { _stepWatchers.push_back(watcher); }

void Integrator::clear_watchers() { _stepWatchers.clear(); }

} // namespace astro
} // namespace astrea
```


