

# File RungeKuttaIntegrator.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**propagation**](dir_55ae0edd352c6621ebfa1115f28a0fff.md) **>** [**numerical**](dir_89452d20321c19f5539a283cd906a79c.md) **>** [**RungeKuttaIntegrator.hpp**](RungeKuttaIntegrator_8hpp.md)

[Go to the documentation of this file](RungeKuttaIntegrator_8hpp.md)


```C++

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

enum class StepMethod : EnumType {
    RK45,  
    RKF45, 
    RKF78, 
    DOP45, 
    DOP78, 
};

struct IntegratorSettings {
    Unitless absTol       = 1.0e-13;                              
    Unitless relTol       = 1.0e-13;                              
    int itMax             = 10000;                                
    StepMethod stepMethod = StepMethod::RKF78;                    
    Time initialTimeStep  = 1.0 * mp_units::si::unit_symbols::s;  
    bool useFixedStep     = false;                                
    Time fixedTimeStep    = 30.0 * mp_units::si::unit_symbols::s; 
    bool propagateStm     = false; 
};

struct StepEventOutcome {
    bool isTerminal;     
    bool eventTriggered; 
};

template <class Derived, class Value, class Rate>
class RungeKuttaIntegrator {
  public:
    RungeKuttaIntegrator() = default;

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

    void set_abs_tol(const Unitless& absTol)
    {
        if (absTol <= 0.0) {
            throw std::invalid_argument("Integration Error: Absolute tolerance must be positive and non-zero.");
        }
        _ABS_TOL = absTol;
    }

    void set_rel_tol(const Unitless& relTol)
    {
        if (relTol <= 0.0) {
            throw std::invalid_argument("Integration Error: Relative tolerance must be positive and non-zero.");
        }
        _REL_TOL = relTol;
    }

    void set_max_iter(const int& itMax)
    {
        if (itMax <= 0) {
            throw std::invalid_argument("Integration Error: Maximum iterations must be positive and non-zero.");
        }
        _MAX_ITER = static_cast<unsigned long>(itMax);
    }

    void set_step_method(const StepMethod& stepMethod) { _stepMethod = stepMethod; }

    void set_initial_timestep(const Time& dt0) { _timeStepInitial = dt0; }

    void switch_fixed_timestep(const bool& onOff) { _useFixedStep = onOff; }

    void switch_fixed_timestep(const bool& onOff, const Time& fixedTimeStep)
    {
        _useFixedStep  = onOff;
        _fixedTimeStep = fixedTimeStep;
    }

    void set_timestep(const Time& fixedTimeStep) { _fixedTimeStep = fixedTimeStep; }

    int n_func_evals() { return _functionEvaluations; }

  protected:
    void reset_stepper()
    {
        _functionEvaluations = 0;
        _iteration           = 0;
        setup_butcher_tableau();
    }

    void count_evaluation() { ++_functionEvaluations; }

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

    Unitless _ABS_TOL = 1.0e-13; 
    Unitless _REL_TOL = 1.0e-13; 

    static constexpr Unitless _EPSILON{ 0.8 * mp_units::one }; 
    static constexpr Unitless _MIN_ERROR_TO_CATCH{ 2.0e-4 * mp_units::one }; 
    static constexpr Unitless _MIN_ERROR_STEP_FACTOR{ 5.0 * mp_units::one }; 
    static constexpr Unitless _MIN_REL_STEP_SIZE{ 0.2 * mp_units::one }; 
    static constexpr unsigned _MAX_VAR_STEP_ITER = 1000; 

    unsigned long _iteration        = 0;   
    unsigned _variableStepIteration = 0;   
    unsigned long _MAX_ITER         = 1e8; 

    int _functionEvaluations = 0; 

    Time _timeStepPrevious; 
    Date _epoch0;           

    Unitless _maxErrorPrevious; 

    std::size_t _nStages{};                    
    static const std::size_t _MAX_STAGES = 13; 
    std::array<std::array<Unitless, _MAX_STAGES>, _MAX_STAGES> _a = {}; 
    std::array<Unitless, _MAX_STAGES> _b                          = {}; 
    std::array<Unitless, _MAX_STAGES> _bhat                       = {}; 
    std::array<Unitless, _MAX_STAGES> _db = {}; 
    std::array<Unitless, _MAX_STAGES> _c  = {}; 

    std::array<Value, _MAX_STAGES> _kMatrix = {}; 
    Rate _YFinalPrevious;                         

    Time _timeStepInitial = 60.0 * astrea::detail::time_unit; 

    StepMethod _stepMethod = StepMethod::DOP45; 

    bool _useFixedStep  = false;                           
    Time _fixedTimeStep = 1.0 * astrea::detail::time_unit; 

  private:
    Derived& derived() { return static_cast<Derived&>(*this); }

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

    bool is_first_same_as_last() const { return _stepMethod == StepMethod::DOP45 || _stepMethod == StepMethod::DOP78; }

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

    bool try_step(Time& time, Time& timeStep, Value& value, Vehicle& vehicle)
    {
        const auto [valueNew, valueError] = take_step(time, timeStep, value, vehicle);
        const Unitless maxError           = derived().compute_max_error(valueNew, valueError);
        return check_error(maxError, valueNew, time, timeStep, value);
    }

    void take_fixed_step(Time& time, Time& timeStep, Value& value, Vehicle& vehicle)
    {
        const auto [valueNew, valueError] = take_step(time, timeStep, value, vehicle);
        time += timeStep;
        value = valueNew;
        value.set_epoch(_epoch0 + time);
        store_final_func_eval(timeStep);
    }

    void store_final_func_eval(const Time& timeStep)
    {
        if (is_first_same_as_last()) { _YFinalPrevious = _kMatrix[_nStages - 1] / timeStep; }
    }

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
```


