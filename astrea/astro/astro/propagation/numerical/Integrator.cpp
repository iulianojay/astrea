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
#include <astro/propagation/numerical/butcher_tableau.hpp>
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

Integrator::Integrator(const Integrator& other)
{
    copy_settings_from(other);
    _eom = other._eom ? other._eom->clone() : nullptr;
}

Integrator::Integrator(Integrator&& other) noexcept
{
    copy_settings_from(other);
    _eom = std::move(other._eom);
}

Integrator& Integrator::operator=(const Integrator& other)
{
    if (this != &other) {
        copy_settings_from(other);
        _eom = other._eom ? other._eom->clone() : nullptr;
    }
    return *this;
}

Integrator& Integrator::operator=(Integrator&& other)
{
    if (this != &other) {
        copy_settings_from(other);
        _eom = std::move(other._eom);
    }
    return *this;
}

void Integrator::copy_settings_from(const Integrator& other)
{
    _ABS_TOL = other._ABS_TOL;
    _REL_TOL = other._REL_TOL;

    _iteration             = other._iteration;
    _variableStepIteration = other._variableStepIteration;
    _MAX_ITER              = other._MAX_ITER;

    _functionEvaluations = other._functionEvaluations;

    _timeStepPrevious = other._timeStepPrevious;
    _epoch0           = other._epoch0;

    _maxErrorPrevious = other._maxErrorPrevious;

    _nStages = other._nStages;
    _a       = other._a;
    _b       = other._b;
    _bhat    = other._bhat;
    _db      = other._db;
    _c       = other._c;

    _kMatrix        = other._kMatrix;
    _YFinalPrevious = other._YFinalPrevious;

    _timeStepInitial = other._timeStepInitial;

    _store = other._store;

    _stepMethod = other._stepMethod;

    _useFixedStep  = other._useFixedStep;
    _fixedTimeStep = other._fixedTimeStep;

    _eventDetector = other._eventDetector;
    _schedule      = other._schedule;
    _stepWatchers  = other._stepWatchers;

    _propagateStm = other._propagateStm;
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
    // Time
    Time time     = 0.0 * s;
    Time timeStep = (_useFixedStep) ? _fixedTimeStep : _timeStepInitial;
    // Clamp the step magnitude to the span; the sign is applied below for backward propagation
    if (timeStep > abs(propTime)) { timeStep = abs(propTime); }

    const bool forwardTime = (propTime > 0.0 * s);
    if (!forwardTime) { timeStep = -timeStep; }

    // State
    _epoch0     = state0.get_epoch();
    State state = state0.convert_to_set(_eom->get_expected_set_id());

    // STM
    if (_propagateStm) { state.initialize_stm(); }

    // Fruit Loop
    // Backward propagation visits epochs in decreasing order, so prepend to keep the history sorted by epoch
    StateHistory stateHistory;
    if (_store) {
        if (forwardTime) { stateHistory.fast_append(state); }
        else {
            stateHistory.fast_prepend(state);
        }
    }
    while (_iteration < _MAX_ITER) {

        // Check for event
        const EventDetectionResult eventResult = check_event(time, state, vehicle);
        if (eventResult.isTerminal) {
            std::cerr << "Warning: Terminal conditions detected.";
            break;
        }
        if (eventResult.eventTriggered && _store) {
            // Even triggers may modify the state so remove the last state from the history and replace it with the modified state
            stateHistory.pop_back();
            stateHistory.insert(state);
        }

        // Make sure state and time are valid
        if (!validate_state_and_time(time, state)) {
            std::cerr << "Integration Error: Invalid state or time (NaN or Inf). \n\n";
            break;
        }

        // Step
        bool interiorStepFailure = false;
        if (_useFixedStep) {
            // Step without error correction
            // I think an interesting choice would allow the user to use the fixed timestep but the
            // Integrator would use variable stepper to each fixed timestep. This would give the
            // desired output with the ensured accuracy of the variable stepper
            take_fixed_step(time, timeStep, state, vehicle);
        }
        else { // Variable time step
            // Loop to find step size that meets tolerance
            _variableStepIteration = 0;
            while (_variableStepIteration < _MAX_VAR_STEP_ITER) {
                // Try to step
                const bool stepSuccess = try_step(time, timeStep, state, vehicle);

                // Catch underflow
                if (time + timeStep == time) {
                    std::cerr << "Integration Error: Stepsize underflow. \n\n";
                    interiorStepFailure = true;
                    break;
                }

                // Break if step succeeded
                if (stepSuccess) { break; }

                // Inner Loop Iteration
                ++_variableStepIteration;
            }

            // Exceeded max inner loop iterations
            if (_variableStepIteration >= _MAX_VAR_STEP_ITER) {
                std::cerr
                    << "Integration Error: Max iterations exceeded. Unable to find stepsize within tolerance. \n\n";
                interiorStepFailure = true;
                break;
            }
        }
        if (interiorStepFailure) { break; }

        // Successful event
        watch_step(time, state, vehicle);
        if (_store) {
            if (forwardTime) { stateHistory.fast_append(state); }
            else {
                stateHistory.fast_prepend(state);
            }
        }

        // Ensure last step goes to exact final time
        if ((forwardTime && time + timeStep > propTime && time < propTime) ||
            (!forwardTime && time + timeStep < propTime && time > propTime)) {
            timeStep = propTime - time;
        }
        // Break if final time is reached
        else if (time == propTime) {
            break;
        }

        // Step iteration
        ++_iteration;
    }

    // Always store last state, even on failure to get last valid state
    if (forwardTime) { stateHistory.fast_append(state); }
    else {
        stateHistory.fast_prepend(state);
    }

    // Store event times
    if (!_eventDetector.get_events().empty()) { stateHistory.set_event_times(_eventDetector.get_event_times(_epoch0)); }

    return stateHistory;
}

void Integrator::setup()
{
    if (!_eom) { _eom = std::make_unique<TwoBody>(); };

    // Ensure counts restart
    _functionEvaluations = 0;
    _iteration           = 0;

    // Setup stepper
    setup_butcher_tableau();
}


void Integrator::setup_butcher_tableau()
{
    // Get Butcher Tableau
    switch (_stepMethod) {

        case (StepMethod::RK45): {

            _nStages = RK45::nStages;
            for (std::size_t ii = 0; ii < _nStages; ++ii) {
                for (std::size_t jj = 0; jj < _nStages; ++jj) {
                    _a[ii][jj] = RK45::a[ii][jj];
                }
                _b[ii]    = RK45::b[ii];
                _bhat[ii] = RK45::bhat[ii];
                _db[ii]   = _b[ii] - _bhat[ii];
                _c[ii]    = RK45::c[ii];
            }
            break;
        }
        case (StepMethod::RKF45): {

            _nStages = RKF45::nStages;
            for (std::size_t ii = 0; ii < _nStages; ++ii) {
                for (std::size_t jj = 0; jj < _nStages; ++jj) {
                    _a[ii][jj] = RKF45::a[ii][jj];
                }
                _b[ii]    = RKF45::b[ii];
                _bhat[ii] = RKF45::bhat[ii];
                _db[ii]   = _b[ii] - _bhat[ii];
                _c[ii]    = RKF45::c[ii];
            }
            break;
        }
        case (StepMethod::RKF78): {

            _nStages = RKF78::nStages;
            for (std::size_t ii = 0; ii < _nStages; ++ii) {
                for (std::size_t jj = 0; jj < _nStages; ++jj) {
                    _a[ii][jj] = RKF78::a[ii][jj];
                }
                _b[ii]    = RKF78::b[ii];
                _bhat[ii] = RKF78::bhat[ii];
                _db[ii]   = _b[ii] - _bhat[ii];
                _c[ii]    = RKF78::c[ii];
            }
            break;
        }
        case (StepMethod::DOP45): {

            _nStages = DOP45::nStages;
            for (std::size_t ii = 0; ii < _nStages; ++ii) {
                for (std::size_t jj = 0; jj < _nStages; ++jj) {
                    _a[ii][jj] = DOP45::a[ii][jj];
                }
                _b[ii]    = DOP45::b[ii];
                _bhat[ii] = DOP45::bhat[ii];
                _db[ii]   = _b[ii] - _bhat[ii];
                _c[ii]    = DOP45::c[ii];
            }
            break;
        }
        case (StepMethod::DOP78): {

            _nStages = DOP78::nStages;
            for (std::size_t ii = 0; ii < _nStages; ++ii) {
                for (std::size_t jj = 0; jj < _nStages; ++jj) {
                    _a[ii][jj] = DOP78::a[ii][jj];
                }
                _b[ii]    = DOP78::b[ii];
                _bhat[ii] = DOP78::bhat[ii];
                _db[ii]   = _b[ii] - _bhat[ii];
                _c[ii]    = DOP78::c[ii];
            }
            break;
        }
        default:
            throw std::invalid_argument(
                "Integration Error: Stepping method not found. Options are {RK45, RKF45, "
                "RKF78, DOP45, DOP78}."
            );
    }
}

StatePartial Integrator::find_state_derivative(const Time& time, const State& state, Vehicle& vehicle)
{
    // Count fevals
    ++_functionEvaluations;

    // Ask eom object to evaluate
    // TODO: Figure out how to get rid of this copy
    State stateTemp = state;
    stateTemp.set_epoch(_epoch0 + time);

    return _eom->operator()(stateTemp, vehicle);
}

// This is a generic form of an rk step method. Works for any rk, rkf, or dop method.
std::pair<State, State> Integrator::take_step(const Time& time, const Time& timeStep, const State& state, Vehicle& vehicle)
{
    // Find k values: ki = timeStep*find_state_derivative(time + c[i]*stepSize, state + sum_(j=0)^(i-1) k_j a[i][j])
    for (std::size_t iStage = 0; iStage < _nStages; ++iStage) {
        // Calculate intermediate state for current stage (except stage 0)
        State statePlusKi = state;
        if (iStage > 0) {
            for (std::size_t jStage = 0; jStage < iStage; ++jStage) {
                statePlusKi += _kMatrix[jStage] * _a[iStage][jStage];
            }
        }

        // Find derivative at the intermediate state
        StatePartial partial;
        if (iStage == 0) {
            if (_stepMethod == StepMethod::RK45 || _stepMethod == StepMethod::RKF45 || _stepMethod == StepMethod::RKF78) {
                partial = find_state_derivative(time, statePlusKi, vehicle);
            }
            else if (_stepMethod == StepMethod::DOP45 || _stepMethod == StepMethod::DOP78) {
                if (_iteration == 0) { partial = find_state_derivative(time, statePlusKi, vehicle); }
                else {
                    partial = _YFinalPrevious;
                }
            }
        }
        else {
            partial = find_state_derivative(time + _c[iStage] * timeStep, statePlusKi, vehicle);
        }

        // Store k value
        _kMatrix[iStage] = partial * timeStep;
    }

    // Get new state and state error
    State stateNew   = state + _kMatrix[0] * _b[0];
    State stateError = _kMatrix[0] * _db[0];
    for (std::size_t iStage = 1; iStage < _nStages; ++iStage) {
        stateNew += _kMatrix[iStage] * _b[iStage];
        stateError += _kMatrix[iStage] * _db[iStage];
    }

    return { stateNew, stateError };
}

Unitless Integrator::find_max_error(const State& stateNew, const State& stateError) const
{
    using std::abs;
    using std::isinf;
    using std::isnan;

    // Find max error from step
    Unitless maxError           = 0.0 * astrea::detail::unitless;
    const auto stateErrorScaled = stateError.force_to_double_vector();
    const auto stateNewScaled   = stateNew.force_to_double_vector();
    for (std::size_t ii = 0; ii < stateErrorScaled.size(); ++ii) {
        // Error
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

// This is a generic form of an rk step method. Works for any rk, rkf, or dop method.
bool Integrator::try_step(Time& time, Time& timeStep, State& state, Vehicle& vehicle)
{
    // Take step
    const auto [stateNew, stateError] = take_step(time, timeStep, state, vehicle);

    // Find max error
    const auto maxError = find_max_error(stateNew, stateError);

    // Check error of step
    return check_error(maxError, stateNew, stateError, time, timeStep, state);
}


void Integrator::take_fixed_step(Time& time, Time& timeStep, State& state, Vehicle& vehicle)
{
    // Take step
    const auto [stateNew, stateError] = take_step(time, timeStep, state, vehicle);

    time += timeStep;
    state = stateNew;
    state.set_epoch(_epoch0 + time);

    // Store final function eval for Dormand-Prince methods
    store_final_func_eval(timeStep);
}

void Integrator::store_final_func_eval(const Time& timeStep)
{
    // Store final function eval for Dormand-Prince methods
    if (_stepMethod == StepMethod::DOP45 || _stepMethod == StepMethod::DOP78) {
        _YFinalPrevious = _kMatrix[_nStages - 1] / timeStep;
    }
}

Unitless Integrator::get_relative_step_size(const Unitless& maxError) const
{
    // stupid function for stupid people

    // Don't scale if error is zero
    if (maxError == 0.0 || (_iteration > 0 && _maxErrorPrevious == 0.0)) { return 1.0 * astrea::detail::unitless; }

    // Ignore pi controller on first iteration or if error is large
    const bool ignorePiController = (_iteration == 0 || maxError > 1.0 * astrea::detail::unitless);
    const bool isFourthOrderMethod =
        (_stepMethod == StepMethod::DOP45 || _stepMethod == StepMethod::RKF45 || _stepMethod == StepMethod::RK45);

    // Get controller value
    Unitless relativeTimeStep{};
    if (isFourthOrderMethod) {
        relativeTimeStep = pow<1, 5>(_EPSILON / maxError);
        if (!ignorePiController) { relativeTimeStep *= pow<7, 50>(maxError / _maxErrorPrevious); }
    }
    else {
        relativeTimeStep = pow<1, 8>(_EPSILON / maxError);
        if (!ignorePiController) { relativeTimeStep *= pow<7, 80>(maxError / _maxErrorPrevious); }
    }
    return relativeTimeStep;
}

bool Integrator::check_error(const Unitless& maxError, const State& stateNew, const State& stateError, Time& time, Time& timeStep, State& state)
{
    const Unitless relativeStepSize = get_relative_step_size(maxError);
    if (maxError <= 1.0) { // Step succeeded
        // Step
        time += timeStep;
        state = stateNew;
        state.set_epoch(_epoch0 + time);

        store_final_func_eval(timeStep);

        // Store step and error
        _timeStepPrevious = timeStep;
        _maxErrorPrevious = maxError;

        // Get new step after stepping time
        if (_iteration == 0) {
            timeStep *= (maxError < _MIN_ERROR_TO_CATCH) ? _MIN_ERROR_STEP_FACTOR : relativeStepSize;
        }
        else {
            // New step size
            timeStep *= relativeStepSize;
        }

        // Go to next step
        return true;
    }

    // Error is too large. Truncate stepsize
    // Keep step from getting too small too fast
    timeStep *= (relativeStepSize < _MIN_REL_STEP_SIZE) ? _MIN_REL_STEP_SIZE : relativeStepSize;

    return false;
}

EventDetectionResult Integrator::check_event(Time& time, State& state, Vehicle& vehicle)
{
    return _eventDetector.detect_and_trigger_events(time, state, vehicle);
}

bool Integrator::validate_state_and_time(const Time& time, const State& state) const
{
    if (isinf(abs(time)) || isnan(abs(time))) { return false; }
    for (const auto& x : state.force_to_double_vector()) {
        if (isinf(abs(x)) || isnan(abs(x))) { return false; }
    }
    return true;
}

void Integrator::watch_step(const Time& time, const State& state, const Vehicle& vehicle) const
{
    for (const auto& watcher : _stepWatchers) {
        watcher(time, state, vehicle);
    }
}


// Integrator Properties
void Integrator::add_step_watcher(const StepWatcher& watcher) { _stepWatchers.push_back(watcher); }

void Integrator::clear_watchers() { _stepWatchers.clear(); }

void Integrator::set_abs_tol(const Unitless& absTol)
{
    if (absTol <= 0.0) {
        throw std::invalid_argument("Integration Error: Absolute tolerance must be positive and non-zero.");
    }
    _ABS_TOL = absTol;
}

void Integrator::set_rel_tol(const Unitless& relTol)
{
    if (relTol <= 0.0) {
        throw std::invalid_argument("Integration Error: Relative tolerance must be positive and non-zero.");
    }
    _REL_TOL = relTol;
}

void Integrator::set_max_iter(const int& itMax)
{
    if (itMax <= 0) {
        throw std::invalid_argument("Integration Error: Maximum iterations must be positive and non-zero.");
    }
    _MAX_ITER = itMax;
}

void Integrator::set_initial_timestep(const Time& dt0) { _timeStepInitial = dt0; }

void Integrator::switch_fixed_timestep(const bool& onOff) { _useFixedStep = onOff; }

void Integrator::switch_fixed_timestep(const bool& onOff, const Time& fixedTimeStep)
{
    _useFixedStep  = onOff;
    _fixedTimeStep = fixedTimeStep;
}

void Integrator::set_timestep(const Time& fixedTimeStep) { _fixedTimeStep = fixedTimeStep; }

void Integrator::set_step_method(const StepMethod& stepMethod) { _stepMethod = stepMethod; }

} // namespace astro
} // namespace astrea