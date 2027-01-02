/**
 * @file Integrator.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Numerical integrator for orbital mechanics propagation
 * @date 2025-08-02
 *
 * @copyright Copyright (c) 2025-2026 Jay Iuliano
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

#include <optional>
#include <vector>

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/propagation/equations_of_motion/EquationsOfMotion.hpp>
#include <astro/propagation/event_detection/EventDetector.hpp>
#include <astro/propagation/event_detection/Schedule.hpp>
#include <astro/propagation/numerical/RungeKuttaIntegrator.hpp>
#include <astro/propagation/numerical/StepWatcher.hpp>
#include <astro/state/State.hpp>
#include <astro/state/StateHistory.hpp>
#include <astro/time/Interval.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {

/**
 * @brief Integrator class for numerical propagation of orbital mechanics problems.
 *
 * Integrates a State with the Runge-Kutta stepping of RungeKuttaIntegrator, adding the equations of motion, vehicle,
 * event detection, scheduled events, step watchers and state transition matrix propagation.
 */
class Integrator : public RungeKuttaIntegrator<Integrator, State, StatePartial> {

    friend class RungeKuttaIntegrator<Integrator, State, StatePartial>;

  public:
    /**
     * @brief Default constructor for the Integrator class.
     */
    Integrator() = default;

    /**
     * @brief Constructor for the Integrator class that takes an IntegratorSettings struct.
     *
     * @param settings The settings to configure the integrator.
     */
    Integrator(const IntegratorSettings& settings) :
        RungeKuttaIntegrator(settings),
        _propagateStm(settings.propagateStm)
    {
    }

    /**
     * @brief Default destructor for the Integrator class.
     */
    ~Integrator() = default;

    /**
     * @brief Copy constructor; deep-copies the equations of motion via EquationsOfMotion::clone()
     *
     * Copies the tolerances, step settings, Butcher tableau, run counters, events, schedule, step watchers and STM
     * flag. An integrator without equations of motion copies to one without equations of motion.
     *
     * @param other The integrator to copy
     */
    Integrator(const Integrator& other);

    /**
     * @brief Move constructor; takes ownership of other's equations of motion and copies everything else
     *
     * @param other The integrator to move from; it is left without equations of motion
     */
    Integrator(Integrator&& other) noexcept;

    /**
     * @brief Copy-assignment operator; deep-copies the equations of motion via EquationsOfMotion::clone()
     *
     * @param other The integrator to copy
     * @return Integrator& A reference to this integrator
     */
    Integrator& operator=(const Integrator& other);

    /**
     * @brief Move-assignment operator; takes ownership of other's equations of motion and copies everything else
     *
     * @param other The integrator to move from; it is left without equations of motion
     * @return Integrator& A reference to this integrator
     */
    Integrator& operator=(Integrator&& other);

    /**
     * @brief Propagate the state of a vehicle over a specified time interval using the given equations of motion.
     *
     * @param state0 The initial state from which to start propagation.
     * @param propTime The total propagation time after the initial state epoch.
     * @param vehicle The vehicle whose state is to be propagated.
     * @return StateHistory The history of the vehicle's state over the propagated interval.
     */
    StateHistory propagate(const State& state0, const Time& propTime, Vehicle vehicle);

    /**
     * @brief Propagate the state of a vehicle from its current epoch to a specified end epoch using the given equations of motion.
     *
     * @param state0 The initial state from which to start propagation.
     * @param endEpoch The final epoch (end time) for the propagation.
     * @param vehicle The vehicle whose state is to be propagated.
     * @return StateHistory The history of the vehicle's state over the propagated interval.
     */
    StateHistory propagate(const State& state0, const Date& endEpoch, Vehicle vehicle);

    /**
     * @brief Propagate the state of a vehicle over a specified time interval without storing the state history.
     *
     * Storage is disabled only for this call and re-enabled afterwards. A negative propTime propagates backward in time.
     *
     * @param state0 The initial state from which to start propagation.
     * @param propTime The total propagation time after the initial state epoch (negative to propagate backward).
     * @param vehicle The vehicle whose state is to be propagated.
     * @return State The final state of the vehicle at the end of the propagation interval.
     * @throws std::invalid_argument If the configured stepping method is not recognized.
     */
    State propagate_no_storage(const State& state0, const Time& propTime, Vehicle vehicle);

    /**
     * @brief Propagate the state of a vehicle from its current epoch to a specified end epoch without storing the state history.
     *
     * @param state0 The initial state from which to start propagation.
     * @param endEpoch The final epoch (end time) for the propagation.
     * @param vehicle The vehicle whose state is to be propagated.
     * @return State The final state of the vehicle at the end of the propagation interval.
     */
    State propagate_no_storage(const State& state0, const Date& endEpoch, Vehicle vehicle);

    /**
     * @brief Set the schedule of events to be tracked during propagation.
     *
     * @param schedule The Schedule object containing the events to be tracked.
     */
    void set_schedule(const Schedule& schedule);

    /**
     * @brief Clear the schedule of events, removing all scheduled events from the integrator.
     */
    void clear();

    /**
     * @brief Add an event to the integrator's event detector.
     *
     * @param event The Event object to be added to the integrator's event detector.
     */
    void add_event(const Event& event);

    /**
     * @brief Add multiple events to the integrator's event detector.
     *
     * @param events A vector of Event objects to be added to the integrator's event detector.
     */
    void add_events(const std::vector<Event>& events);

    /**
     * @brief Clear all events from the integrator's event detector.
     */
    void clear_events();

    /**
     * @brief Set the equations of motion to be used for propagation.
     *
     * @param eom The EquationsOfMotion object to be used for propagation.
     */
    template <typename T>
        requires(std::derived_from<T, EquationsOfMotion>)
    void set_equations_of_motion(const T& eom)
    {
        _eom = std::make_unique<T>(eom);
    }

    /**
     * @brief Add a step watcher function to be called at each step of the integration.
     *
     * @param watcher The StepWatcher function to be added.
     *
     * @note: beware - callbacks are slow
     */
    void add_step_watcher(const StepWatcher& watcher);

    /**
     * @brief Clear all step watchers from the integrator.
     */
    void clear_watchers();

  private:
    /**
     * @brief Copy the integrator-specific settings and run variables, except the equations of motion
     *
     * @param other The integrator to copy from
     */
    void copy_settings_from(const Integrator& other);

    bool _store = true;                      //!< Flag to control whether to store the state history during propagation
    std::unique_ptr<EquationsOfMotion> _eom; //!< Equations of motion to use for the integration

    EventDetector _eventDetector;           //!< Detects and triggers events between steps
    Schedule _schedule;                     //!< Events triggered at scheduled epochs
    std::vector<StepWatcher> _stepWatchers; //!< Callbacks run after every step

    bool _propagateStm = false; //!< Flag to indicate if the state transition matrix (STM) should be propagated along with the state

    StateHistory _history; //!< The history being recorded by the current propagation

    /**
     * @brief Propagate the state of a vehicle over a time interval, without handling scheduled events.
     *
     * Supports forward (positive propTime) and backward (negative propTime) propagation; the returned history is
     * always ordered by increasing epoch. The final state is always stored, even if the iteration limit is reached.
     *
     * @param state0 The initial state from which to start propagation.
     * @param propTime The propagation time interval (negative to propagate backward).
     * @param vehicle The vehicle whose state is to be propagated.
     * @return StateHistory The history of the vehicle's state over the propagated interval (only the final state if
     * storage is disabled).
     */
    StateHistory propagate_impl(const State& state0, const Time& propTime, Vehicle vehicle);

    /**
     * @brief Set up the main integration loop: default equations of motion, counters and Butcher tableau
     */
    void setup();

    /**
     * @brief Add a state to the history being recorded, in epoch order
     *
     * @param state The state to record
     * @param isForward Whether propagation runs forward in time (append) or backward (prepend)
     */
    void record(const State& state, bool isForward);

    /**
     * @brief Find the state derivative at a given time using the equations of motion (RungeKuttaIntegrator hook).
     *
     * @param time The time since the start of the propagation.
     * @param state The current state of the vehicle.
     * @param vehicle The vehicle whose state is being evaluated.
     * @return StatePartial The derivative of the state with respect to time.
     */
    StatePartial evaluate_rate(const Time& time, const State& state, Vehicle& vehicle);

    /**
     * @brief Find the largest tolerance-scaled error of a step (RungeKuttaIntegrator hook).
     *
     * @param stateNew The new state after the step.
     * @param stateError The embedded error estimate of the step.
     * @return Unitless The maximum scaled error (2 when any component is not finite or is unreasonably large).
     */
    Unitless compute_max_error(const State& stateNew, const State& stateError) const;

    /**
     * @brief Validate the current state and time to ensure they are not NaN or infinite (RungeKuttaIntegrator hook).
     *
     * @param time The current time in the integration.
     * @param state The current state of the vehicle.
     * @return true If the state and time are valid.
     */
    bool is_valid(const Time& time, const State& state) const;

    /**
     * @brief Detect and trigger events before a step, replacing the recorded state if an event changed it
     * (RungeKuttaIntegrator hook).
     *
     * @param time The current time in the integration.
     * @param state The current state of the vehicle.
     * @param vehicle The vehicle whose state is being integrated.
     * @return StepEventOutcome Whether a terminal event occurred or an event was triggered.
     */
    StepEventOutcome check_events(Time& time, State& state, Vehicle& vehicle);

    /**
     * @brief Run the step watchers and record an accepted step (RungeKuttaIntegrator hook).
     *
     * @param time The current time in the integration.
     * @param state The state after the step.
     * @param vehicle The vehicle whose state is being integrated.
     * @param isForward Whether propagation runs forward in time.
     */
    void on_step(const Time& time, const State& state, const Vehicle& vehicle, bool isForward);
};

} // namespace astro
} // namespace astrea
