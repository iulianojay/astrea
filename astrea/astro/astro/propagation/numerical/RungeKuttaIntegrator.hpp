/**
 * @file RungeKuttaIntegrator.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Adaptive Runge-Kutta stepping shared by every astro integrator
 * @date 2026-12-30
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

#include <array>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>

#include <mp-units/math.h>
#include <mp-units/systems/si.h>

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/propagation/numerical/butcher_tableau.hpp>
#include <astro/time/Date.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {

/**
 * @brief Enumeration for different Runge-Kutta stepper methods.
 */
enum class StepMethod : EnumType {
    RK45,  //!< Traditional Runge-Kutta 4(5)th order 6 stage method
    RKF45, //!< Runge-Kutta-Fehlberg 4(5)th order 6 stage method
    RKF78, //!< Runge-Kutta-Fehlberg 7(8)th order 13 stage method
    DOP45, //!< Dormand-Prince Runge-Kutta 4(5)th 7-6 stage method. This is the method Matlab's ode45 uses
    DOP78, //!< Dormand-Prince Runge-Kutta 7(8)th 13-12 stage method.
};

/**
 * @brief Settings shared by every integrator
 */
struct IntegratorSettings {
    Unitless absTol       = 1.0e-13;                              //!< Absolute tolerance for the integrator
    Unitless relTol       = 1.0e-13;                              //!< Relative tolerance for the integrator
    int itMax             = 10000;                                //!< Maximum number of iterations for the integrator
    StepMethod stepMethod = StepMethod::RKF78;                    //!< Step method for the integrator
    Time initialTimeStep  = 1.0 * mp_units::si::unit_symbols::s;  //!< Initial timestep for the integrator
    bool useFixedStep     = false;                                //!< Flag to indicate whether to use a fixed timestep
    Time fixedTimeStep    = 30.0 * mp_units::si::unit_symbols::s; //!< Fixed timestep to use if useFixedStep is true
    bool propagateStm     = false; //!< Flag to indicate whether to propagate the State Transition Matrix (STM)
};

/**
 * @brief What an integrator's event hook reports before each step
 */
struct StepEventOutcome {
    bool isTerminal;     //!< Stop integrating
    bool eventTriggered; //!< An event changed the integrated value
};

/**
 * @brief Adaptive (or fixed-step) explicit Runge-Kutta integration of a strongly-typed value
 *
 * Holds the Butcher tableaus, the stage evaluations (reusing the last stage of Dormand-Prince methods), the embedded
 * error estimate, the PI step-size controller and the integration loop. What is integrated, and how its derivative and
 * error are measured, comes from the derived integrator through these hooks (CRTP, so every call is static):
 *
 *   - Rate evaluate_rate(const Time& time, const Value& value, Vehicle& vehicle)
 *   - Unitless compute_max_error(const Value& newValue, const Value& error) const
 *       (scaled so that 1 is the tolerance; return more than 1 to force a step failure)
 *   - bool is_valid(const Time& time, const Value& value) const
 *   - StepEventOutcome check_events(Time& time, Value& value, Vehicle& vehicle)
 *   - void on_step(const Time& time, const Value& value, const Vehicle& vehicle, bool isForward)
 *
 * Value must carry its epoch (get_epoch/set_epoch), be default constructible, support value + value, value * Unitless,
 * and Rate * Time -> Value and Value / Time -> Rate.
 *
 * @tparam Derived The derived integrator
 * @tparam Value The integrated value
 * @tparam Rate The time derivative of the value
 */
template <class Derived, class Value, class Rate>
class RungeKuttaIntegrator {
  public:
    /**
     * @brief Default constructor
     */
    RungeKuttaIntegrator() = default;

    /**
     * @brief Construct from settings
     *
     * @param settings The tolerances, iteration limit, step method and step sizes
     */
    explicit RungeKuttaIntegrator(const IntegratorSettings& settings) :
        _ABS_TOL(settings.absTol),
        _REL_TOL(settings.relTol),
        _MAX_ITER(static_cast<unsigned long>(settings.itMax)),
        _timeStepInitial(settings.initialTimeStep),
        _stepMethod(settings.stepMethod),
        _useFixedStep(settings.useFixedStep),
        _fixedTimeStep(settings.fixedTimeStep)
    {
    }

    /**
     * @brief Set the absolute tolerance
     *
     * @param absTol The absolute tolerance
     * @throws std::invalid_argument If it is not positive
     */
    void set_abs_tol(const Unitless& absTol)
    {
        if (absTol <= 0.0) {
            throw std::invalid_argument("Integration Error: Absolute tolerance must be positive and non-zero.");
        }
        _ABS_TOL = absTol;
    }

    /**
     * @brief Set the relative tolerance
     *
     * @param relTol The relative tolerance
     * @throws std::invalid_argument If it is not positive
     */
    void set_rel_tol(const Unitless& relTol)
    {
        if (relTol <= 0.0) {
            throw std::invalid_argument("Integration Error: Relative tolerance must be positive and non-zero.");
        }
        _REL_TOL = relTol;
    }

    /**
     * @brief Set the maximum number of steps
     *
     * @param itMax The maximum number of steps
     * @throws std::invalid_argument If it is not positive
     */
    void set_max_iter(const int& itMax)
    {
        if (itMax <= 0) {
            throw std::invalid_argument("Integration Error: Maximum iterations must be positive and non-zero.");
        }
        _MAX_ITER = static_cast<unsigned long>(itMax);
    }

    /**
     * @brief Set the step method
     *
     * @param stepMethod The Runge-Kutta method
     */
    void set_step_method(const StepMethod& stepMethod) { _stepMethod = stepMethod; }

    /**
     * @brief Set the initial step of variable-step integration
     *
     * @param dt0 The initial step
     */
    void set_initial_timestep(const Time& dt0) { _timeStepInitial = dt0; }

    /**
     * @brief Switch fixed-step integration on or off
     *
     * @param onOff Whether to use a fixed step
     */
    void switch_fixed_timestep(const bool& onOff) { _useFixedStep = onOff; }

    /**
     * @brief Switch fixed-step integration on or off and set the fixed step
     *
     * @param onOff Whether to use a fixed step
     * @param fixedTimeStep The fixed step
     */
    void switch_fixed_timestep(const bool& onOff, const Time& fixedTimeStep)
    {
        _useFixedStep  = onOff;
        _fixedTimeStep = fixedTimeStep;
    }

    /**
     * @brief Set the fixed step
     *
     * @param fixedTimeStep The fixed step
     */
    void set_timestep(const Time& fixedTimeStep) { _fixedTimeStep = fixedTimeStep; }

    /**
     * @brief Get the number of derivative evaluations in the last integration
     *
     * @return int The number of evaluations
     */
    int n_func_evals() { return _functionEvaluations; }

  protected:
    /**
     * @brief Restart the counters and load the step method's Butcher tableau
     *
     * @throws std::invalid_argument If the step method is unknown
     */
    void reset_stepper()
    {
        _functionEvaluations = 0;
        _iteration           = 0;
        setup_butcher_tableau();
    }

    /**
     * @brief Count one derivative evaluation
     */
    void count_evaluation() { ++_functionEvaluations; }

    /**
     * @brief Integrate a value over a span, calling the derived hooks
     *
     * The value is updated in place to the last valid value reached (the final time unless integration failed or a
     * terminal event stopped it).
     *
     * @param value The value to integrate, at the start epoch on entry
     * @param propTime The span to integrate over (negative to integrate backward)
     * @param vehicle The vehicle passed to the derivative and event hooks
     */
    void integrate(Value& value, const Time& propTime, Vehicle& vehicle)
    {
        using mp_units::si::unit_symbols::s;

        Time time     = 0.0 * s;
        Time timeStep = _useFixedStep ? _fixedTimeStep : _timeStepInitial;
        // Clamp the step magnitude to the span; the sign is applied below for backward propagation
        if (timeStep > mp_units::abs(propTime)) { timeStep = mp_units::abs(propTime); }

        const bool forwardTime = (propTime > 0.0 * s);
        if (!forwardTime) { timeStep = -timeStep; }

        _epoch0 = value.get_epoch();

        while (_iteration < _MAX_ITER) {
            const StepEventOutcome eventOutcome = derived().check_events(time, value, vehicle);
            if (eventOutcome.isTerminal) {
                std::cerr << "Warning: Terminal conditions detected.";
                break;
            }

            if (!derived().is_valid(time, value)) {
                std::cerr << "Integration Error: Invalid state or time (NaN or Inf). \n\n";
                break;
            }

            bool interiorStepFailure = false;
            if (_useFixedStep) { take_fixed_step(time, timeStep, value, vehicle); }
            else {
                // Loop to find a step size that meets tolerance
                _variableStepIteration = 0;
                while (_variableStepIteration < _MAX_VAR_STEP_ITER) {
                    const bool stepSuccess = try_step(time, timeStep, value, vehicle);

                    if (time + timeStep == time) {
                        std::cerr << "Integration Error: Stepsize underflow. \n\n";
                        interiorStepFailure = true;
                        break;
                    }
                    if (stepSuccess) { break; }
                    ++_variableStepIteration;
                }

                if (_variableStepIteration >= _MAX_VAR_STEP_ITER) {
                    std::cerr
                        << "Integration Error: Max iterations exceeded. Unable to find stepsize within tolerance. \n\n";
                    interiorStepFailure = true;
                    break;
                }
            }
            if (interiorStepFailure) { break; }

            derived().on_step(time, value, vehicle, forwardTime);

            // Ensure the last step lands exactly on the final time
            if ((forwardTime && time + timeStep > propTime && time < propTime) ||
                (!forwardTime && time + timeStep < propTime && time > propTime)) {
                timeStep = propTime - time;
            }
            else if (time == propTime) {
                break;
            }

            ++_iteration;
        }
    }

    Unitless _ABS_TOL = 1.0e-13; //!< Absolute tolerance for the integrator
    Unitless _REL_TOL = 1.0e-13; //!< Relative tolerance for the integrator

    static constexpr Unitless _EPSILON{ 0.8 * mp_units::one }; //!< Relative local step error tolerance usually 0.8 or 0.9.
    static constexpr Unitless _MIN_ERROR_TO_CATCH{ 2.0e-4 * mp_units::one }; //!< If maximum error is less than this,
    static constexpr Unitless _MIN_ERROR_STEP_FACTOR{ 5.0 * mp_units::one }; //!< Increase step by this factor
    static constexpr Unitless _MIN_REL_STEP_SIZE{ 0.2 * mp_units::one }; //!< If the step size decreases by more than this
                                                                         //!< factor, reduce the relative step size to this value
    static constexpr unsigned _MAX_VAR_STEP_ITER = 1000; //!< Max iterations for step sizing loop -> jj shouldn't get above ~10

    unsigned long _iteration        = 0;   //!< Outer loop iteration count
    unsigned _variableStepIteration = 0;   //!< Inner loop iteration count
    unsigned long _MAX_ITER         = 1e8; //!< Maximum number of iterations for the integrator

    int _functionEvaluations = 0; //!< Number of function evaluations during integration

    Time _timeStepPrevious; //!< Previous time step used in the integration
    Date _epoch0;           //!< Initial epoch for the propagation

    Unitless _maxErrorPrevious; //!< Maximum error from the previous step

    std::size_t _nStages{};                    //!< Number of stages in the Butcher tableau for the current step method
    static const std::size_t _MAX_STAGES = 13; //!< Maximum number of stages in the Butcher tableau
    std::array<std::array<Unitless, _MAX_STAGES>, _MAX_STAGES> _a = {}; //!< Coefficients for the Butcher tableau
    std::array<Unitless, _MAX_STAGES> _b                          = {}; //!< Weights for the Butcher tableau
    std::array<Unitless, _MAX_STAGES> _bhat                       = {}; //!< Modified weights for the Butcher tableau
    std::array<Unitless, _MAX_STAGES> _db = {}; //!< Derivative of the weights for the Butcher tableau
    std::array<Unitless, _MAX_STAGES> _c  = {}; //!< Nodes for the Butcher tableau

    std::array<Value, _MAX_STAGES> _kMatrix = {}; //!< Matrix of intermediate steps for the Runge-Kutta method
    Rate _YFinalPrevious;                         //!< Previous final derivative for the Dormand-Prince method

    Time _timeStepInitial = 60.0 * astrea::detail::time_unit; //!< Initial time step for the integrator

    StepMethod _stepMethod = StepMethod::DOP45; //!< Step method to use for the integration (default is Dormand-Prince RK4(5))

    bool _useFixedStep  = false;                           //!< Flag to indicate if a fixed step size should be used
    Time _fixedTimeStep = 1.0 * astrea::detail::time_unit; //!< Fixed time step size to use if fixed step is enabled

  private:
    /**
     * @brief Get the derived integrator
     *
     * @return Derived& The derived integrator
     */
    Derived& derived() { return static_cast<Derived&>(*this); }

    /**
     * @brief Load a method's Butcher tableau
     *
     * @param nStages The number of stages
     * @param a The stage coefficients, row-major nStages x nStages
     * @param b The solution weights
     * @param bhat The embedded solution weights
     * @param c The stage nodes
     */
    void load_tableau(std::size_t nStages, const double* a, const double* b, const double* bhat, const double* c)
    {
        _nStages = nStages;
        for (std::size_t ii = 0; ii < _nStages; ++ii) {
            for (std::size_t jj = 0; jj < _nStages; ++jj) {
                _a[ii][jj] = a[ii * nStages + jj];
            }
            _b[ii]    = b[ii];
            _bhat[ii] = bhat[ii];
            _db[ii]   = _b[ii] - _bhat[ii];
            _c[ii]    = c[ii];
        }
    }

    /**
     * @brief Load the step method's Butcher tableau
     *
     * @throws std::invalid_argument If the step method is unknown
     */
    void setup_butcher_tableau()
    {
        switch (_stepMethod) {
            case (StepMethod::RK45): load_tableau(RK45::nStages, &RK45::a[0][0], RK45::b, RK45::bhat, RK45::c); break;
            case (StepMethod::RKF45):
                load_tableau(RKF45::nStages, &RKF45::a[0][0], RKF45::b, RKF45::bhat, RKF45::c);
                break;
            case (StepMethod::RKF78):
                load_tableau(RKF78::nStages, &RKF78::a[0][0], RKF78::b, RKF78::bhat, RKF78::c);
                break;
            case (StepMethod::DOP45):
                load_tableau(DOP45::nStages, &DOP45::a[0][0], DOP45::b, DOP45::bhat, DOP45::c);
                break;
            case (StepMethod::DOP78):
                load_tableau(DOP78::nStages, &DOP78::a[0][0], DOP78::b, DOP78::bhat, DOP78::c);
                break;
            default:
                throw std::invalid_argument(
                    "Integration Error: Stepping method not found. Options are {RK45, RKF45, "
                    "RKF78, DOP45, DOP78}."
                );
        }
    }

    /**
     * @brief Check whether the step method reuses its last stage as the next step's first (Dormand-Prince)
     *
     * @return true For Dormand-Prince methods
     */
    bool is_first_same_as_last() const { return _stepMethod == StepMethod::DOP45 || _stepMethod == StepMethod::DOP78; }

    /**
     * @brief Take one Runge-Kutta step (any RK, RKF or DOP tableau)
     *
     * @param time The time since the start
     * @param timeStep The step
     * @param value The value at the start of the step
     * @param vehicle The vehicle passed to the derivative hook
     * @return std::pair<Value, Value> The value at the end of the step and the embedded error estimate
     */
    std::pair<Value, Value> take_step(const Time& time, const Time& timeStep, const Value& value, Vehicle& vehicle)
    {
        // ki = timeStep * f(time + c[i] * timeStep, value + sum_(j < i) a[i][j] kj)
        for (std::size_t iStage = 0; iStage < _nStages; ++iStage) {
            Value valuePlusKi = value;
            for (std::size_t jStage = 0; jStage < iStage; ++jStage) {
                valuePlusKi += _kMatrix[jStage] * _a[iStage][jStage];
            }

            Rate rate;
            if (iStage == 0 && is_first_same_as_last() && _iteration != 0) { rate = _YFinalPrevious; }
            else {
                rate = derived().evaluate_rate(time + _c[iStage] * timeStep, valuePlusKi, vehicle);
            }
            _kMatrix[iStage] = rate * timeStep;
        }

        Value valueNew   = value + _kMatrix[0] * _b[0];
        Value valueError = _kMatrix[0] * _db[0];
        for (std::size_t iStage = 1; iStage < _nStages; ++iStage) {
            valueNew += _kMatrix[iStage] * _b[iStage];
            valueError += _kMatrix[iStage] * _db[iStage];
        }
        return { valueNew, valueError };
    }

    /**
     * @brief Try a variable step, accepting it if the error is within tolerance
     *
     * @param time The time since the start (advanced on success)
     * @param timeStep The step (resized for the next attempt or step)
     * @param value The value (advanced on success)
     * @param vehicle The vehicle passed to the derivative hook
     * @return true If the step was accepted
     */
    bool try_step(Time& time, Time& timeStep, Value& value, Vehicle& vehicle)
    {
        const auto [valueNew, valueError] = take_step(time, timeStep, value, vehicle);
        const Unitless maxError           = derived().compute_max_error(valueNew, valueError);
        return check_error(maxError, valueNew, time, timeStep, value);
    }

    /**
     * @brief Take a fixed step without error control
     *
     * @param time The time since the start (advanced)
     * @param timeStep The step
     * @param value The value (advanced)
     * @param vehicle The vehicle passed to the derivative hook
     */
    void take_fixed_step(Time& time, Time& timeStep, Value& value, Vehicle& vehicle)
    {
        const auto [valueNew, valueError] = take_step(time, timeStep, value, vehicle);
        time += timeStep;
        value = valueNew;
        value.set_epoch(_epoch0 + time);
        store_final_func_eval(timeStep);
    }

    /**
     * @brief Keep the last stage's derivative for Dormand-Prince methods
     *
     * @param timeStep The step just taken
     */
    void store_final_func_eval(const Time& timeStep)
    {
        if (is_first_same_as_last()) { _YFinalPrevious = _kMatrix[_nStages - 1] / timeStep; }
    }

    /**
     * @brief Compute the PI-controlled step scale factor
     *
     * @param maxError The scaled error of the step
     * @return Unitless The factor to scale the step by
     */
    Unitless get_relative_step_size(const Unitless& maxError) const
    {
        using mp_units::pow;
        if (maxError == 0.0 || (_iteration > 0 && _maxErrorPrevious == 0.0)) { return 1.0 * astrea::detail::unitless; }

        // Ignore the PI controller on the first iteration or if the error is large
        const bool ignorePiController = (_iteration == 0 || maxError > 1.0 * astrea::detail::unitless);
        const bool isFourthOrderMethod =
            (_stepMethod == StepMethod::DOP45 || _stepMethod == StepMethod::RKF45 || _stepMethod == StepMethod::RK45);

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

    /**
     * @brief Accept or reject a step and resize the step
     *
     * @param maxError The scaled error of the step
     * @param valueNew The value at the end of the step
     * @param time The time since the start (advanced on success)
     * @param timeStep The step (resized)
     * @param value The value (advanced on success)
     * @return true If the step was accepted
     */
    bool check_error(const Unitless& maxError, const Value& valueNew, Time& time, Time& timeStep, Value& value)
    {
        const Unitless relativeStepSize = get_relative_step_size(maxError);
        if (maxError <= 1.0) {
            time += timeStep;
            value = valueNew;
            value.set_epoch(_epoch0 + time);

            store_final_func_eval(timeStep);

            _timeStepPrevious = timeStep;
            _maxErrorPrevious = maxError;

            if (_iteration == 0) {
                timeStep *= (maxError < _MIN_ERROR_TO_CATCH) ? _MIN_ERROR_STEP_FACTOR : relativeStepSize;
            }
            else {
                timeStep *= relativeStepSize;
            }
            return true;
        }

        // Error is too large: shrink the step, but not too fast
        timeStep *= (relativeStepSize < _MIN_REL_STEP_SIZE) ? _MIN_REL_STEP_SIZE : relativeStepSize;
        return false;
    }
};

} // namespace astro
} // namespace astrea
