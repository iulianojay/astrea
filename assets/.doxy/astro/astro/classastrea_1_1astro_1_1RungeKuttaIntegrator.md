

# Class astrea::astro::RungeKuttaIntegrator

**template &lt;class Derived, class Value, class Rate&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**RungeKuttaIntegrator**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md)



_Adaptive (or fixed-step) explicit Runge-Kutta integration of a strongly-typed value._ [More...](#detailed-description)

* `#include <RungeKuttaIntegrator.hpp>`





































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**RungeKuttaIntegrator**](#function-rungekuttaintegrator-12) () = default<br>_Default constructor._  |
|   | [**RungeKuttaIntegrator**](#function-rungekuttaintegrator-22) (const [**IntegratorSettings**](structastrea_1_1astro_1_1IntegratorSettings.md) & settings) <br>_Construct from settings._  |
|  int | [**n\_func\_evals**](#function-n_func_evals) () <br>_Get the number of derivative evaluations in the last integration._  |
|  void | [**set\_abs\_tol**](#function-set_abs_tol) (const Unitless & absTol) <br>_Set the absolute tolerance._  |
|  void | [**set\_initial\_timestep**](#function-set_initial_timestep) (const Time & dt0) <br>_Set the initial step of variable-step integration._  |
|  void | [**set\_max\_iter**](#function-set_max_iter) (const int & itMax) <br>_Set the maximum number of steps._  |
|  void | [**set\_rel\_tol**](#function-set_rel_tol) (const Unitless & relTol) <br>_Set the relative tolerance._  |
|  void | [**set\_step\_method**](#function-set_step_method) (const [**StepMethod**](namespaceastrea_1_1astro.md#enum-stepmethod) & stepMethod) <br>_Set the step method._  |
|  void | [**set\_timestep**](#function-set_timestep) (const Time & fixedTimeStep) <br>_Set the fixed step._  |
|  void | [**switch\_fixed\_timestep**](#function-switch_fixed_timestep-12) (const bool & onOff) <br>_Switch fixed-step integration on or off._  |
|  void | [**switch\_fixed\_timestep**](#function-switch_fixed_timestep-22) (const bool & onOff, const Time & fixedTimeStep) <br>_Switch fixed-step integration on or off and set the fixed step._  |








## Protected Attributes

| Type | Name |
| ---: | :--- |
|  Unitless | [**\_ABS\_TOL**](#variable-_abs_tol)   = `1.0e-13`<br>_Absolute tolerance for the integrator._  |
|  unsigned long | [**\_MAX\_ITER**](#variable-_max_iter)   = `1e8`<br>_Maximum number of iterations for the integrator._  |
|  Unitless | [**\_REL\_TOL**](#variable-_rel_tol)   = `1.0e-13`<br>_Relative tolerance for the integrator._  |
|  Rate | [**\_YFinalPrevious**](#variable-_yfinalprevious)  <br>_Previous final derivative for the Dormand-Prince method._  |
|  std::array&lt; std::array&lt; Unitless, [**\_MAX\_STAGES**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_max_stages) &gt;, [**\_MAX\_STAGES**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_max_stages) &gt; | [**\_a**](#variable-_a)   = `{}`<br>_Coefficients for the Butcher tableau._  |
|  std::array&lt; Unitless, [**\_MAX\_STAGES**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_max_stages) &gt; | [**\_b**](#variable-_b)   = `{}`<br>_Weights for the Butcher tableau._  |
|  std::array&lt; Unitless, [**\_MAX\_STAGES**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_max_stages) &gt; | [**\_bhat**](#variable-_bhat)   = `{}`<br>_Modified weights for the Butcher tableau._  |
|  std::array&lt; Unitless, [**\_MAX\_STAGES**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_max_stages) &gt; | [**\_c**](#variable-_c)   = `{}`<br>_Nodes for the Butcher tableau._  |
|  std::array&lt; Unitless, [**\_MAX\_STAGES**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_max_stages) &gt; | [**\_db**](#variable-_db)   = `{}`<br>_Derivative of the weights for the Butcher tableau._  |
|  [**Date**](classastrea_1_1astro_1_1Date.md) | [**\_epoch0**](#variable-_epoch0)  <br>_Initial epoch for the propagation._  |
|  Time | [**\_fixedTimeStep**](#variable-_fixedtimestep)   = `1.0 \* astrea::detail::time\_unit`<br>_Fixed time step size to use if fixed step is enabled._  |
|  int | [**\_functionEvaluations**](#variable-_functionevaluations)   = `0`<br>_Number of function evaluations during integration._  |
|  unsigned long | [**\_iteration**](#variable-_iteration)   = `0`<br>_Outer loop iteration count._  |
|  std::array&lt; Value, [**\_MAX\_STAGES**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_max_stages) &gt; | [**\_kMatrix**](#variable-_kmatrix)   = `{}`<br>_Matrix of intermediate steps for the Runge-Kutta method._  |
|  Unitless | [**\_maxErrorPrevious**](#variable-_maxerrorprevious)  <br>_Maximum error from the previous step._  |
|  std::size\_t | [**\_nStages**](#variable-_nstages)   = `{}`<br>_Number of stages in the Butcher tableau for the current step method._  |
|  [**StepMethod**](namespaceastrea_1_1astro.md#enum-stepmethod) | [**\_stepMethod**](#variable-_stepmethod)   = `StepMethod::DOP45`<br>_Step method to use for the integration (default is Dormand-Prince RK4(5))._  |
|  Time | [**\_timeStepInitial**](#variable-_timestepinitial)   = `60.0 \* astrea::detail::time\_unit`<br>_Initial time step for the integrator._  |
|  Time | [**\_timeStepPrevious**](#variable-_timestepprevious)  <br>_Previous time step used in the integration._  |
|  bool | [**\_useFixedStep**](#variable-_usefixedstep)   = `false`<br>_Flag to indicate if a fixed step size should be used._  |
|  unsigned | [**\_variableStepIteration**](#variable-_variablestepiteration)   = `0`<br>_Inner loop iteration count._  |


## Protected Static Attributes

| Type | Name |
| ---: | :--- |
|  Unitless | [**\_EPSILON**](#variable-_epsilon)   = `{ 0.8 \* mp\_units::one }`<br>_Relative local step error tolerance usually 0.8 or 0.9._  |
|  const std::size\_t | [**\_MAX\_STAGES**](#variable-_max_stages)   = `13`<br>_Maximum number of stages in the Butcher tableau._  |
|  unsigned | [**\_MAX\_VAR\_STEP\_ITER**](#variable-_max_var_step_iter)   = `1000`<br>_Max iterations for step sizing loop -&gt; jj shouldn't get above ~10._  |
|  Unitless | [**\_MIN\_ERROR\_STEP\_FACTOR**](#variable-_min_error_step_factor)   = `{ 5.0 \* mp\_units::one }`<br>_Increase step by this factor._  |
|  Unitless | [**\_MIN\_ERROR\_TO\_CATCH**](#variable-_min_error_to_catch)   = `{ 2.0e-4 \* mp\_units::one }`<br>_If maximum error is less than this,._  |
|  Unitless | [**\_MIN\_REL\_STEP\_SIZE**](#variable-_min_rel_step_size)   = `{ 0.2 \* mp\_units::one }`<br> |














## Protected Functions

| Type | Name |
| ---: | :--- |
|  void | [**count\_evaluation**](#function-count_evaluation) () <br>_Count one derivative evaluation._  |
|  void | [**integrate**](#function-integrate) (Value & value, const Time & propTime, [**Vehicle**](classastrea_1_1astro_1_1Vehicle.md) & vehicle) <br>_Integrate a value over a span, calling the derived hooks._  |
|  void | [**reset\_stepper**](#function-reset_stepper) () <br>_Restart the counters and load the step method's Butcher tableau._  |




## Detailed Description


Holds the Butcher tableaus, the stage evaluations (reusing the last stage of Dormand-Prince methods), the embedded error estimate, the PI step-size controller and the integration loop. What is integrated, and how its derivative and error are measured, comes from the derived integrator through these hooks (CRTP, so every call is static):



* Rate evaluate\_rate(const Time& time, const Value& value, Vehicle& vehicle)
* Unitless compute\_max\_error(const Value& newValue, const Value& error) const (scaled so that 1 is the tolerance; return more than 1 to force a step failure)
* bool is\_valid(const Time& time, const Value& value) const
* [**StepEventOutcome**](structastrea_1_1astro_1_1StepEventOutcome.md) check\_events(Time& time, Value& value, Vehicle& vehicle)
* void on\_step(const Time& time, const Value& value, const Vehicle& vehicle, bool isForward)




Value must carry its epoch (get\_epoch/set\_epoch), be default constructible, support value + value, value \* Unitless, and Rate \* Time -&gt; Value and Value / Time -&gt; Rate.




**Template parameters:**


* `Derived` The derived integrator 
* `Value` The integrated value 
* `Rate` The time derivative of the value 




    
## Public Functions Documentation




### function RungeKuttaIntegrator [1/2]

_Default constructor._ 
```C++
astrea::astro::RungeKuttaIntegrator::RungeKuttaIntegrator () = default
```




<hr>



### function RungeKuttaIntegrator [2/2]

_Construct from settings._ 
```C++
inline explicit astrea::astro::RungeKuttaIntegrator::RungeKuttaIntegrator (
    const IntegratorSettings & settings
) 
```





**Parameters:**


* `settings` The tolerances, iteration limit, step method and step sizes 




        

<hr>



### function n\_func\_evals 

_Get the number of derivative evaluations in the last integration._ 
```C++
inline int astrea::astro::RungeKuttaIntegrator::n_func_evals () 
```





**Returns:**

int The number of evaluations 





        

<hr>



### function set\_abs\_tol 

_Set the absolute tolerance._ 
```C++
inline void astrea::astro::RungeKuttaIntegrator::set_abs_tol (
    const Unitless & absTol
) 
```





**Parameters:**


* `absTol` The absolute tolerance 



**Exception:**


* `std::invalid_argument` If it is not positive 




        

<hr>



### function set\_initial\_timestep 

_Set the initial step of variable-step integration._ 
```C++
inline void astrea::astro::RungeKuttaIntegrator::set_initial_timestep (
    const Time & dt0
) 
```





**Parameters:**


* `dt0` The initial step 




        

<hr>



### function set\_max\_iter 

_Set the maximum number of steps._ 
```C++
inline void astrea::astro::RungeKuttaIntegrator::set_max_iter (
    const int & itMax
) 
```





**Parameters:**


* `itMax` The maximum number of steps 



**Exception:**


* `std::invalid_argument` If it is not positive 




        

<hr>



### function set\_rel\_tol 

_Set the relative tolerance._ 
```C++
inline void astrea::astro::RungeKuttaIntegrator::set_rel_tol (
    const Unitless & relTol
) 
```





**Parameters:**


* `relTol` The relative tolerance 



**Exception:**


* `std::invalid_argument` If it is not positive 




        

<hr>



### function set\_step\_method 

_Set the step method._ 
```C++
inline void astrea::astro::RungeKuttaIntegrator::set_step_method (
    const StepMethod & stepMethod
) 
```





**Parameters:**


* `stepMethod` The Runge-Kutta method 




        

<hr>



### function set\_timestep 

_Set the fixed step._ 
```C++
inline void astrea::astro::RungeKuttaIntegrator::set_timestep (
    const Time & fixedTimeStep
) 
```





**Parameters:**


* `fixedTimeStep` The fixed step 




        

<hr>



### function switch\_fixed\_timestep [1/2]

_Switch fixed-step integration on or off._ 
```C++
inline void astrea::astro::RungeKuttaIntegrator::switch_fixed_timestep (
    const bool & onOff
) 
```





**Parameters:**


* `onOff` Whether to use a fixed step 




        

<hr>



### function switch\_fixed\_timestep [2/2]

_Switch fixed-step integration on or off and set the fixed step._ 
```C++
inline void astrea::astro::RungeKuttaIntegrator::switch_fixed_timestep (
    const bool & onOff,
    const Time & fixedTimeStep
) 
```





**Parameters:**


* `onOff` Whether to use a fixed step 
* `fixedTimeStep` The fixed step 




        

<hr>
## Protected Attributes Documentation




### variable \_ABS\_TOL 

_Absolute tolerance for the integrator._ 
```C++
Unitless astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_ABS_TOL;
```




<hr>



### variable \_MAX\_ITER 

_Maximum number of iterations for the integrator._ 
```C++
unsigned long astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_MAX_ITER;
```




<hr>



### variable \_REL\_TOL 

_Relative tolerance for the integrator._ 
```C++
Unitless astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_REL_TOL;
```




<hr>



### variable \_YFinalPrevious 

_Previous final derivative for the Dormand-Prince method._ 
```C++
Rate astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_YFinalPrevious;
```




<hr>



### variable \_a 

_Coefficients for the Butcher tableau._ 
```C++
std::array<std::array<Unitless, _MAX_STAGES>, _MAX_STAGES> astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_a;
```




<hr>



### variable \_b 

_Weights for the Butcher tableau._ 
```C++
std::array<Unitless, _MAX_STAGES> astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_b;
```




<hr>



### variable \_bhat 

_Modified weights for the Butcher tableau._ 
```C++
std::array<Unitless, _MAX_STAGES> astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_bhat;
```




<hr>



### variable \_c 

_Nodes for the Butcher tableau._ 
```C++
std::array<Unitless, _MAX_STAGES> astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_c;
```




<hr>



### variable \_db 

_Derivative of the weights for the Butcher tableau._ 
```C++
std::array<Unitless, _MAX_STAGES> astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_db;
```




<hr>



### variable \_epoch0 

_Initial epoch for the propagation._ 
```C++
Date astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_epoch0;
```




<hr>



### variable \_fixedTimeStep 

_Fixed time step size to use if fixed step is enabled._ 
```C++
Time astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_fixedTimeStep;
```




<hr>



### variable \_functionEvaluations 

_Number of function evaluations during integration._ 
```C++
int astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_functionEvaluations;
```




<hr>



### variable \_iteration 

_Outer loop iteration count._ 
```C++
unsigned long astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_iteration;
```




<hr>



### variable \_kMatrix 

_Matrix of intermediate steps for the Runge-Kutta method._ 
```C++
std::array<Value, _MAX_STAGES> astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_kMatrix;
```




<hr>



### variable \_maxErrorPrevious 

_Maximum error from the previous step._ 
```C++
Unitless astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_maxErrorPrevious;
```




<hr>



### variable \_nStages 

_Number of stages in the Butcher tableau for the current step method._ 
```C++
std::size_t astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_nStages;
```




<hr>



### variable \_stepMethod 

_Step method to use for the integration (default is Dormand-Prince RK4(5))._ 
```C++
StepMethod astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_stepMethod;
```




<hr>



### variable \_timeStepInitial 

_Initial time step for the integrator._ 
```C++
Time astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_timeStepInitial;
```




<hr>



### variable \_timeStepPrevious 

_Previous time step used in the integration._ 
```C++
Time astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_timeStepPrevious;
```




<hr>



### variable \_useFixedStep 

_Flag to indicate if a fixed step size should be used._ 
```C++
bool astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_useFixedStep;
```




<hr>



### variable \_variableStepIteration 

_Inner loop iteration count._ 
```C++
unsigned astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_variableStepIteration;
```




<hr>
## Protected Static Attributes Documentation




### variable \_EPSILON 

_Relative local step error tolerance usually 0.8 or 0.9._ 
```C++
Unitless astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_EPSILON;
```




<hr>



### variable \_MAX\_STAGES 

_Maximum number of stages in the Butcher tableau._ 
```C++
const std::size_t astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_MAX_STAGES;
```




<hr>



### variable \_MAX\_VAR\_STEP\_ITER 

_Max iterations for step sizing loop -&gt; jj shouldn't get above ~10._ 
```C++
unsigned astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_MAX_VAR_STEP_ITER;
```




<hr>



### variable \_MIN\_ERROR\_STEP\_FACTOR 

_Increase step by this factor._ 
```C++
Unitless astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_MIN_ERROR_STEP_FACTOR;
```




<hr>



### variable \_MIN\_ERROR\_TO\_CATCH 

_If maximum error is less than this,._ 
```C++
Unitless astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_MIN_ERROR_TO_CATCH;
```




<hr>



### variable \_MIN\_REL\_STEP\_SIZE 

```C++
Unitless astrea::astro::RungeKuttaIntegrator< Derived, Value, Rate >::_MIN_REL_STEP_SIZE;
```



If the step size decreases by more than this factor, reduce the relative step size to this value 


        

<hr>
## Protected Functions Documentation




### function count\_evaluation 

_Count one derivative evaluation._ 
```C++
inline void astrea::astro::RungeKuttaIntegrator::count_evaluation () 
```




<hr>



### function integrate 

_Integrate a value over a span, calling the derived hooks._ 
```C++
inline void astrea::astro::RungeKuttaIntegrator::integrate (
    Value & value,
    const Time & propTime,
    Vehicle & vehicle
) 
```



The value is updated in place to the last valid value reached (the final time unless integration failed or a terminal event stopped it).




**Parameters:**


* `value` The value to integrate, at the start epoch on entry 
* `propTime` The span to integrate over (negative to integrate backward) 
* `vehicle` The vehicle passed to the derivative and event hooks 




        

<hr>



### function reset\_stepper 

_Restart the counters and load the step method's Butcher tableau._ 
```C++
inline void astrea::astro::RungeKuttaIntegrator::reset_stepper () 
```





**Exception:**


* `std::invalid_argument` If the step method is unknown 




        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/propagation/numerical/RungeKuttaIntegrator.hpp`

