

# Class astrea::astro::MeanElementIntegrator



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**MeanElementIntegrator**](classastrea_1_1astro_1_1MeanElementIntegrator.md)



_Integrates mean (orbit-averaged) element sets with averaged equations of motion._ [More...](#detailed-description)

* `#include <MeanElementIntegrator.hpp>`



Inherits the following classes: [astrea::astro::RungeKuttaIntegrator](classastrea_1_1astro_1_1RungeKuttaIntegrator.md)






















































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**MeanElementIntegrator**](#function-meanelementintegrator-14) () <br>_Construct a new_ [_**MeanElementIntegrator**_](classastrea_1_1astro_1_1MeanElementIntegrator.md) _with tolerances and steps suited to averaged dynamics._ |
|   | [**MeanElementIntegrator**](#function-meanelementintegrator-24) (const [**IntegratorSettings**](structastrea_1_1astro_1_1IntegratorSettings.md) & settings) <br>_Construct a new_ [_**MeanElementIntegrator**_](classastrea_1_1astro_1_1MeanElementIntegrator.md) _from settings (propagateStm is ignored)._ |
|   | [**MeanElementIntegrator**](#function-meanelementintegrator-34) (const MeanElementIntegrator & other) <br>_Copy constructor; deep-copies the equations of motion._  |
|   | [**MeanElementIntegrator**](#function-meanelementintegrator-44) (MeanElementIntegrator && other) noexcept<br>_Move constructor._  |
|  [**MeanElementIntegrator**](classastrea_1_1astro_1_1MeanElementIntegrator.md#function-meanelementintegrator-14) & | [**operator=**](#function-operator) (const [**MeanElementIntegrator**](classastrea_1_1astro_1_1MeanElementIntegrator.md#function-meanelementintegrator-14) & other) <br>_Copy-assignment operator; deep-copies the equations of motion._  |
|  [**MeanElementIntegrator**](classastrea_1_1astro_1_1MeanElementIntegrator.md#function-meanelementintegrator-14) & | [**operator=**](#function-operator_1) ([**MeanElementIntegrator**](classastrea_1_1astro_1_1MeanElementIntegrator.md#function-meanelementintegrator-14) && other) noexcept<br>_Move-assignment operator._  |
|  [**MeanElementHistory**](classastrea_1_1astro_1_1MeanElementHistory.md) | [**propagate**](#function-propagate-12) (const [**MeanElementSet**](classastrea_1_1astro_1_1MeanElementSet.md) & set0, const Time & propTime, [**Vehicle**](classastrea_1_1astro_1_1Vehicle.md) vehicle) <br>_Integrate a mean element set over a span._  |
|  [**MeanElementHistory**](classastrea_1_1astro_1_1MeanElementHistory.md) | [**propagate**](#function-propagate-22) (const [**MeanElementSet**](classastrea_1_1astro_1_1MeanElementSet.md) & set0, const [**Date**](classastrea_1_1astro_1_1Date.md) & endEpoch, [**Vehicle**](classastrea_1_1astro_1_1Vehicle.md) vehicle) <br>_Integrate a mean element set to an epoch._  |
|  [**MeanElementSet**](classastrea_1_1astro_1_1MeanElementSet.md) | [**propagate\_no\_storage**](#function-propagate_no_storage) (const [**MeanElementSet**](classastrea_1_1astro_1_1MeanElementSet.md) & set0, const Time & propTime, [**Vehicle**](classastrea_1_1astro_1_1Vehicle.md) vehicle) <br>_Integrate a mean element set over a span, keeping only the final set._  |
|  void | [**set\_equations\_of\_motion**](#function-set_equations_of_motion) (const T & eom) <br>_Set the averaged equations of motion._  |
|   | [**~MeanElementIntegrator**](#function-meanelementintegrator) () = default<br>_Destroy the_ [_**MeanElementIntegrator**_](classastrea_1_1astro_1_1MeanElementIntegrator.md) _._ |


## Public Functions inherited from astrea::astro::RungeKuttaIntegrator

See [astrea::astro::RungeKuttaIntegrator](classastrea_1_1astro_1_1RungeKuttaIntegrator.md)

| Type | Name |
| ---: | :--- |
|   | [**RungeKuttaIntegrator**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#function-rungekuttaintegrator-12) () = default<br>_Default constructor._  |
|   | [**RungeKuttaIntegrator**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#function-rungekuttaintegrator-22) (const [**IntegratorSettings**](structastrea_1_1astro_1_1IntegratorSettings.md) & settings) <br>_Construct from settings._  |
|  int | [**n\_func\_evals**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#function-n_func_evals) () <br>_Get the number of derivative evaluations in the last integration._  |
|  void | [**set\_abs\_tol**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#function-set_abs_tol) (const Unitless & absTol) <br>_Set the absolute tolerance._  |
|  void | [**set\_initial\_timestep**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#function-set_initial_timestep) (const Time & dt0) <br>_Set the initial step of variable-step integration._  |
|  void | [**set\_max\_iter**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#function-set_max_iter) (const int & itMax) <br>_Set the maximum number of steps._  |
|  void | [**set\_rel\_tol**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#function-set_rel_tol) (const Unitless & relTol) <br>_Set the relative tolerance._  |
|  void | [**set\_step\_method**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#function-set_step_method) (const [**StepMethod**](namespaceastrea_1_1astro.md#enum-stepmethod) & stepMethod) <br>_Set the step method._  |
|  void | [**set\_timestep**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#function-set_timestep) (const Time & fixedTimeStep) <br>_Set the fixed step._  |
|  void | [**switch\_fixed\_timestep**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#function-switch_fixed_timestep-12) (const bool & onOff) <br>_Switch fixed-step integration on or off._  |
|  void | [**switch\_fixed\_timestep**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#function-switch_fixed_timestep-22) (const bool & onOff, const Time & fixedTimeStep) <br>_Switch fixed-step integration on or off and set the fixed step._  |
















## Protected Attributes inherited from astrea::astro::RungeKuttaIntegrator

See [astrea::astro::RungeKuttaIntegrator](classastrea_1_1astro_1_1RungeKuttaIntegrator.md)

| Type | Name |
| ---: | :--- |
|  Unitless | [**\_ABS\_TOL**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_abs_tol)   = `1.0e-13`<br>_Absolute tolerance for the integrator._  |
|  unsigned long | [**\_MAX\_ITER**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_max_iter)   = `1e8`<br>_Maximum number of iterations for the integrator._  |
|  Unitless | [**\_REL\_TOL**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_rel_tol)   = `1.0e-13`<br>_Relative tolerance for the integrator._  |
|  Rate | [**\_YFinalPrevious**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_yfinalprevious)  <br>_Previous final derivative for the Dormand-Prince method._  |
|  std::array&lt; std::array&lt; Unitless, [**\_MAX\_STAGES**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_max_stages) &gt;, [**\_MAX\_STAGES**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_max_stages) &gt; | [**\_a**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_a)   = `{}`<br>_Coefficients for the Butcher tableau._  |
|  std::array&lt; Unitless, [**\_MAX\_STAGES**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_max_stages) &gt; | [**\_b**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_b)   = `{}`<br>_Weights for the Butcher tableau._  |
|  std::array&lt; Unitless, [**\_MAX\_STAGES**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_max_stages) &gt; | [**\_bhat**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_bhat)   = `{}`<br>_Modified weights for the Butcher tableau._  |
|  std::array&lt; Unitless, [**\_MAX\_STAGES**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_max_stages) &gt; | [**\_c**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_c)   = `{}`<br>_Nodes for the Butcher tableau._  |
|  std::array&lt; Unitless, [**\_MAX\_STAGES**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_max_stages) &gt; | [**\_db**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_db)   = `{}`<br>_Derivative of the weights for the Butcher tableau._  |
|  [**Date**](classastrea_1_1astro_1_1Date.md) | [**\_epoch0**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_epoch0)  <br>_Initial epoch for the propagation._  |
|  Time | [**\_fixedTimeStep**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_fixedtimestep)   = `1.0 \* astrea::detail::time\_unit`<br>_Fixed time step size to use if fixed step is enabled._  |
|  int | [**\_functionEvaluations**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_functionevaluations)   = `0`<br>_Number of function evaluations during integration._  |
|  unsigned long | [**\_iteration**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_iteration)   = `0`<br>_Outer loop iteration count._  |
|  std::array&lt; Value, [**\_MAX\_STAGES**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_max_stages) &gt; | [**\_kMatrix**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_kmatrix)   = `{}`<br>_Matrix of intermediate steps for the Runge-Kutta method._  |
|  Unitless | [**\_maxErrorPrevious**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_maxerrorprevious)  <br>_Maximum error from the previous step._  |
|  std::size\_t | [**\_nStages**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_nstages)   = `{}`<br>_Number of stages in the Butcher tableau for the current step method._  |
|  [**StepMethod**](namespaceastrea_1_1astro.md#enum-stepmethod) | [**\_stepMethod**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_stepmethod)   = `StepMethod::DOP45`<br>_Step method to use for the integration (default is Dormand-Prince RK4(5))._  |
|  Time | [**\_timeStepInitial**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_timestepinitial)   = `60.0 \* astrea::detail::time\_unit`<br>_Initial time step for the integrator._  |
|  Time | [**\_timeStepPrevious**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_timestepprevious)  <br>_Previous time step used in the integration._  |
|  bool | [**\_useFixedStep**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_usefixedstep)   = `false`<br>_Flag to indicate if a fixed step size should be used._  |
|  unsigned | [**\_variableStepIteration**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_variablestepiteration)   = `0`<br>_Inner loop iteration count._  |




## Protected Static Attributes inherited from astrea::astro::RungeKuttaIntegrator

See [astrea::astro::RungeKuttaIntegrator](classastrea_1_1astro_1_1RungeKuttaIntegrator.md)

| Type | Name |
| ---: | :--- |
|  Unitless | [**\_EPSILON**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_epsilon)   = `{ 0.8 \* mp\_units::one }`<br>_Relative local step error tolerance usually 0.8 or 0.9._  |
|  const std::size\_t | [**\_MAX\_STAGES**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_max_stages)   = `13`<br>_Maximum number of stages in the Butcher tableau._  |
|  unsigned | [**\_MAX\_VAR\_STEP\_ITER**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_max_var_step_iter)   = `1000`<br>_Max iterations for step sizing loop -&gt; jj shouldn't get above ~10._  |
|  Unitless | [**\_MIN\_ERROR\_STEP\_FACTOR**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_min_error_step_factor)   = `{ 5.0 \* mp\_units::one }`<br>_Increase step by this factor._  |
|  Unitless | [**\_MIN\_ERROR\_TO\_CATCH**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_min_error_to_catch)   = `{ 2.0e-4 \* mp\_units::one }`<br>_If maximum error is less than this,._  |
|  Unitless | [**\_MIN\_REL\_STEP\_SIZE**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#variable-_min_rel_step_size)   = `{ 0.2 \* mp\_units::one }`<br> |




























## Protected Functions inherited from astrea::astro::RungeKuttaIntegrator

See [astrea::astro::RungeKuttaIntegrator](classastrea_1_1astro_1_1RungeKuttaIntegrator.md)

| Type | Name |
| ---: | :--- |
|  void | [**count\_evaluation**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#function-count_evaluation) () <br>_Count one derivative evaluation._  |
|  void | [**integrate**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#function-integrate) (Value & value, const Time & propTime, [**Vehicle**](classastrea_1_1astro_1_1Vehicle.md) & vehicle) <br>_Integrate a value over a span, calling the derived hooks._  |
|  void | [**reset\_stepper**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md#function-reset_stepper) () <br>_Restart the counters and load the step method's Butcher tableau._  |






## Detailed Description


The mean-element counterpart of [**Integrator**](classastrea_1_1astro_1_1Integrator.md): the same Runge-Kutta methods, step control and settings, applied to a [**MeanElementSet**](classastrea_1_1astro_1_1MeanElementSet.md) whose rates come from [**AveragedEquationsOfMotion**](classastrea_1_1astro_1_1AveragedEquationsOfMotion.md). Averaged rates vary slowly, so steps of hours to days are typical. The step error is scaled per element: the semimajor axis relative to itself, h, k, p and q against one, and the (unwrapped, ever-growing) mean longitude against a full turn. 


    
## Public Functions Documentation




### function MeanElementIntegrator [1/4]

_Construct a new_ [_**MeanElementIntegrator**_](classastrea_1_1astro_1_1MeanElementIntegrator.md) _with tolerances and steps suited to averaged dynamics._
```C++
astrea::astro::MeanElementIntegrator::MeanElementIntegrator () 
```



Defaults to DOP45, absolute and relative tolerances of 1e-10 and an initial step of one hour. 


        

<hr>



### function MeanElementIntegrator [2/4]

_Construct a new_ [_**MeanElementIntegrator**_](classastrea_1_1astro_1_1MeanElementIntegrator.md) _from settings (propagateStm is ignored)._
```C++
explicit astrea::astro::MeanElementIntegrator::MeanElementIntegrator (
    const IntegratorSettings & settings
) 
```





**Parameters:**


* `settings` The tolerances, iteration limit, step method and step sizes 




        

<hr>



### function MeanElementIntegrator [3/4]

_Copy constructor; deep-copies the equations of motion._ 
```C++
astrea::astro::MeanElementIntegrator::MeanElementIntegrator (
    const MeanElementIntegrator & other
) 
```





**Parameters:**


* `other` The integrator to copy 




        

<hr>



### function MeanElementIntegrator [4/4]

_Move constructor._ 
```C++
astrea::astro::MeanElementIntegrator::MeanElementIntegrator (
    MeanElementIntegrator && other
) noexcept
```





**Parameters:**


* `other` The integrator to move from 




        

<hr>



### function operator= 

_Copy-assignment operator; deep-copies the equations of motion._ 
```C++
MeanElementIntegrator & astrea::astro::MeanElementIntegrator::operator= (
    const MeanElementIntegrator & other
) 
```





**Parameters:**


* `other` The integrator to copy 



**Returns:**

[**MeanElementIntegrator**](classastrea_1_1astro_1_1MeanElementIntegrator.md)& This integrator 





        

<hr>



### function operator= 

_Move-assignment operator._ 
```C++
MeanElementIntegrator & astrea::astro::MeanElementIntegrator::operator= (
    MeanElementIntegrator && other
) noexcept
```





**Parameters:**


* `other` The integrator to move from 



**Returns:**

[**MeanElementIntegrator**](classastrea_1_1astro_1_1MeanElementIntegrator.md)& This integrator 





        

<hr>



### function propagate [1/2]

_Integrate a mean element set over a span._ 
```C++
MeanElementHistory astrea::astro::MeanElementIntegrator::propagate (
    const MeanElementSet & set0,
    const Time & propTime,
    Vehicle vehicle
) 
```





**Parameters:**


* `set0` The initial set 
* `propTime` The span (negative to integrate backward) 
* `vehicle` The vehicle passed to the averaged equations of motion 



**Returns:**

[**MeanElementHistory**](classastrea_1_1astro_1_1MeanElementHistory.md) Every accepted step, in increasing epoch order 




**Exception:**


* `std::logic_error` If no equations of motion are set 




        

<hr>



### function propagate [2/2]

_Integrate a mean element set to an epoch._ 
```C++
MeanElementHistory astrea::astro::MeanElementIntegrator::propagate (
    const MeanElementSet & set0,
    const Date & endEpoch,
    Vehicle vehicle
) 
```





**Parameters:**


* `set0` The initial set 
* `endEpoch` The final epoch 
* `vehicle` The vehicle passed to the averaged equations of motion 



**Returns:**

[**MeanElementHistory**](classastrea_1_1astro_1_1MeanElementHistory.md) Every accepted step, in increasing epoch order 




**Exception:**


* `std::logic_error` If no equations of motion are set 




        

<hr>



### function propagate\_no\_storage 

_Integrate a mean element set over a span, keeping only the final set._ 
```C++
MeanElementSet astrea::astro::MeanElementIntegrator::propagate_no_storage (
    const MeanElementSet & set0,
    const Time & propTime,
    Vehicle vehicle
) 
```





**Parameters:**


* `set0` The initial set 
* `propTime` The span (negative to integrate backward) 
* `vehicle` The vehicle passed to the averaged equations of motion 



**Returns:**

[**MeanElementSet**](classastrea_1_1astro_1_1MeanElementSet.md) The final set 




**Exception:**


* `std::logic_error` If no equations of motion are set 




        

<hr>



### function set\_equations\_of\_motion 

_Set the averaged equations of motion._ 
```C++
template<typename T>
inline void astrea::astro::MeanElementIntegrator::set_equations_of_motion (
    const T & eom
) 
```





**Template parameters:**


* `T` The averaged equations of motion type 



**Parameters:**


* `eom` The averaged equations of motion 




        

<hr>



### function ~MeanElementIntegrator 

_Destroy the_ [_**MeanElementIntegrator**_](classastrea_1_1astro_1_1MeanElementIntegrator.md) _._
```C++
astrea::astro::MeanElementIntegrator::~MeanElementIntegrator () = default
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/propagation/numerical/MeanElementIntegrator.hpp`

