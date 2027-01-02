

# Class astrea::astro::Integrator



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**Integrator**](classastrea_1_1astro_1_1Integrator.md)



[_**Integrator**_](classastrea_1_1astro_1_1Integrator.md) _class for numerical propagation of orbital mechanics problems._[More...](#detailed-description)

* `#include <Integrator.hpp>`



Inherits the following classes: [astrea::astro::RungeKuttaIntegrator](classastrea_1_1astro_1_1RungeKuttaIntegrator.md)






















































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**Integrator**](#function-integrator-14) () = default<br>_Default constructor for the_ [_**Integrator**_](classastrea_1_1astro_1_1Integrator.md) _class._ |
|   | [**Integrator**](#function-integrator-24) (const [**IntegratorSettings**](structastrea_1_1astro_1_1IntegratorSettings.md) & settings) <br>_Constructor for the_ [_**Integrator**_](classastrea_1_1astro_1_1Integrator.md) _class that takes an_[_**IntegratorSettings**_](structastrea_1_1astro_1_1IntegratorSettings.md) _struct._ |
|   | [**Integrator**](#function-integrator-34) (const Integrator & other) <br>_Copy constructor; deep-copies the equations of motion via_ [_**EquationsOfMotion::clone()**_](classastrea_1_1astro_1_1EquationsOfMotion.md#function-clone) _._ |
|   | [**Integrator**](#function-integrator-44) (Integrator && other) noexcept<br>_Move constructor; takes ownership of other's equations of motion and copies everything else._  |
|  void | [**add\_event**](#function-add_event) (const [**Event**](classastrea_1_1astro_1_1Event.md) & event) <br>_Add an event to the integrator's event detector._  |
|  void | [**add\_events**](#function-add_events) (const std::vector&lt; [**Event**](classastrea_1_1astro_1_1Event.md) &gt; & events) <br>_Add multiple events to the integrator's event detector._  |
|  void | [**add\_step\_watcher**](#function-add_step_watcher) (const [**StepWatcher**](structastrea_1_1astro_1_1StepWatcher.md) & watcher) <br>_Add a step watcher function to be called at each step of the integration._  |
|  void | [**clear**](#function-clear) () <br>_Clear the schedule of events, removing all scheduled events from the integrator._  |
|  void | [**clear\_events**](#function-clear_events) () <br>_Clear all events from the integrator's event detector._  |
|  void | [**clear\_watchers**](#function-clear_watchers) () <br>_Clear all step watchers from the integrator._  |
|  [**Integrator**](classastrea_1_1astro_1_1Integrator.md#function-integrator-14) & | [**operator=**](#function-operator) (const [**Integrator**](classastrea_1_1astro_1_1Integrator.md#function-integrator-14) & other) <br>_Copy-assignment operator; deep-copies the equations of motion via_ [_**EquationsOfMotion::clone()**_](classastrea_1_1astro_1_1EquationsOfMotion.md#function-clone) _._ |
|  [**Integrator**](classastrea_1_1astro_1_1Integrator.md#function-integrator-14) & | [**operator=**](#function-operator_1) ([**Integrator**](classastrea_1_1astro_1_1Integrator.md#function-integrator-14) && other) <br>_Move-assignment operator; takes ownership of other's equations of motion and copies everything else._  |
|  [**StateHistory**](classastrea_1_1astro_1_1StateHistory.md) | [**propagate**](#function-propagate-12) (const [**State**](classastrea_1_1astro_1_1State.md) & state0, const Time & propTime, [**Vehicle**](classastrea_1_1astro_1_1Vehicle.md) vehicle) <br>_Propagate the state of a vehicle over a specified time interval using the given equations of motion._  |
|  [**StateHistory**](classastrea_1_1astro_1_1StateHistory.md) | [**propagate**](#function-propagate-22) (const [**State**](classastrea_1_1astro_1_1State.md) & state0, const [**Date**](classastrea_1_1astro_1_1Date.md) & endEpoch, [**Vehicle**](classastrea_1_1astro_1_1Vehicle.md) vehicle) <br>_Propagate the state of a vehicle from its current epoch to a specified end epoch using the given equations of motion._  |
|  [**State**](classastrea_1_1astro_1_1State.md) | [**propagate\_no\_storage**](#function-propagate_no_storage-12) (const [**State**](classastrea_1_1astro_1_1State.md) & state0, const Time & propTime, [**Vehicle**](classastrea_1_1astro_1_1Vehicle.md) vehicle) <br>_Propagate the state of a vehicle over a specified time interval without storing the state history._  |
|  [**State**](classastrea_1_1astro_1_1State.md) | [**propagate\_no\_storage**](#function-propagate_no_storage-22) (const [**State**](classastrea_1_1astro_1_1State.md) & state0, const [**Date**](classastrea_1_1astro_1_1Date.md) & endEpoch, [**Vehicle**](classastrea_1_1astro_1_1Vehicle.md) vehicle) <br>_Propagate the state of a vehicle from its current epoch to a specified end epoch without storing the state history._  |
|  void | [**set\_equations\_of\_motion**](#function-set_equations_of_motion) (const T & eom) <br>_Set the equations of motion to be used for propagation._  |
|  void | [**set\_schedule**](#function-set_schedule) (const [**Schedule**](classastrea_1_1astro_1_1Schedule.md) & schedule) <br>_Set the schedule of events to be tracked during propagation._  |
|   | [**~Integrator**](#function-integrator) () = default<br>_Default destructor for the_ [_**Integrator**_](classastrea_1_1astro_1_1Integrator.md) _class._ |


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


Integrates a [**State**](classastrea_1_1astro_1_1State.md) with the Runge-Kutta stepping of [**RungeKuttaIntegrator**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md), adding the equations of motion, vehicle, event detection, scheduled events, step watchers and state transition matrix propagation. 


    
## Public Functions Documentation




### function Integrator [1/4]

_Default constructor for the_ [_**Integrator**_](classastrea_1_1astro_1_1Integrator.md) _class._
```C++
astrea::astro::Integrator::Integrator () = default
```




<hr>



### function Integrator [2/4]

_Constructor for the_ [_**Integrator**_](classastrea_1_1astro_1_1Integrator.md) _class that takes an_[_**IntegratorSettings**_](structastrea_1_1astro_1_1IntegratorSettings.md) _struct._
```C++
inline astrea::astro::Integrator::Integrator (
    const IntegratorSettings & settings
) 
```





**Parameters:**


* `settings` The settings to configure the integrator. 




        

<hr>



### function Integrator [3/4]

_Copy constructor; deep-copies the equations of motion via_ [_**EquationsOfMotion::clone()**_](classastrea_1_1astro_1_1EquationsOfMotion.md#function-clone) _._
```C++
astrea::astro::Integrator::Integrator (
    const Integrator & other
) 
```



Copies the tolerances, step settings, Butcher tableau, run counters, events, schedule, step watchers and STM flag. An integrator without equations of motion copies to one without equations of motion.




**Parameters:**


* `other` The integrator to copy 




        

<hr>



### function Integrator [4/4]

_Move constructor; takes ownership of other's equations of motion and copies everything else._ 
```C++
astrea::astro::Integrator::Integrator (
    Integrator && other
) noexcept
```





**Parameters:**


* `other` The integrator to move from; it is left without equations of motion 




        

<hr>



### function add\_event 

_Add an event to the integrator's event detector._ 
```C++
void astrea::astro::Integrator::add_event (
    const Event & event
) 
```





**Parameters:**


* `event` The [**Event**](classastrea_1_1astro_1_1Event.md) object to be added to the integrator's event detector. 




        

<hr>



### function add\_events 

_Add multiple events to the integrator's event detector._ 
```C++
void astrea::astro::Integrator::add_events (
    const std::vector< Event > & events
) 
```





**Parameters:**


* `events` A vector of [**Event**](classastrea_1_1astro_1_1Event.md) objects to be added to the integrator's event detector. 




        

<hr>



### function add\_step\_watcher 

_Add a step watcher function to be called at each step of the integration._ 
```C++
void astrea::astro::Integrator::add_step_watcher (
    const StepWatcher & watcher
) 
```





**Parameters:**


* `watcher` The [**StepWatcher**](structastrea_1_1astro_1_1StepWatcher.md) function to be added.



**Note:**

: beware - callbacks are slow 





        

<hr>



### function clear 

_Clear the schedule of events, removing all scheduled events from the integrator._ 
```C++
void astrea::astro::Integrator::clear () 
```




<hr>



### function clear\_events 

_Clear all events from the integrator's event detector._ 
```C++
void astrea::astro::Integrator::clear_events () 
```




<hr>



### function clear\_watchers 

_Clear all step watchers from the integrator._ 
```C++
void astrea::astro::Integrator::clear_watchers () 
```




<hr>



### function operator= 

_Copy-assignment operator; deep-copies the equations of motion via_ [_**EquationsOfMotion::clone()**_](classastrea_1_1astro_1_1EquationsOfMotion.md#function-clone) _._
```C++
Integrator & astrea::astro::Integrator::operator= (
    const Integrator & other
) 
```





**Parameters:**


* `other` The integrator to copy 



**Returns:**

[**Integrator**](classastrea_1_1astro_1_1Integrator.md)& A reference to this integrator 





        

<hr>



### function operator= 

_Move-assignment operator; takes ownership of other's equations of motion and copies everything else._ 
```C++
Integrator & astrea::astro::Integrator::operator= (
    Integrator && other
) 
```





**Parameters:**


* `other` The integrator to move from; it is left without equations of motion 



**Returns:**

[**Integrator**](classastrea_1_1astro_1_1Integrator.md)& A reference to this integrator 





        

<hr>



### function propagate [1/2]

_Propagate the state of a vehicle over a specified time interval using the given equations of motion._ 
```C++
StateHistory astrea::astro::Integrator::propagate (
    const State & state0,
    const Time & propTime,
    Vehicle vehicle
) 
```





**Parameters:**


* `state0` The initial state from which to start propagation. 
* `propTime` The total propagation time after the initial state epoch. 
* `vehicle` The vehicle whose state is to be propagated. 



**Returns:**

[**StateHistory**](classastrea_1_1astro_1_1StateHistory.md) The history of the vehicle's state over the propagated interval. 





        

<hr>



### function propagate [2/2]

_Propagate the state of a vehicle from its current epoch to a specified end epoch using the given equations of motion._ 
```C++
StateHistory astrea::astro::Integrator::propagate (
    const State & state0,
    const Date & endEpoch,
    Vehicle vehicle
) 
```





**Parameters:**


* `state0` The initial state from which to start propagation. 
* `endEpoch` The final epoch (end time) for the propagation. 
* `vehicle` The vehicle whose state is to be propagated. 



**Returns:**

[**StateHistory**](classastrea_1_1astro_1_1StateHistory.md) The history of the vehicle's state over the propagated interval. 





        

<hr>



### function propagate\_no\_storage [1/2]

_Propagate the state of a vehicle over a specified time interval without storing the state history._ 
```C++
State astrea::astro::Integrator::propagate_no_storage (
    const State & state0,
    const Time & propTime,
    Vehicle vehicle
) 
```



Storage is disabled only for this call and re-enabled afterwards. A negative propTime propagates backward in time.




**Parameters:**


* `state0` The initial state from which to start propagation. 
* `propTime` The total propagation time after the initial state epoch (negative to propagate backward). 
* `vehicle` The vehicle whose state is to be propagated. 



**Returns:**

[**State**](classastrea_1_1astro_1_1State.md) The final state of the vehicle at the end of the propagation interval. 




**Exception:**


* `std::invalid_argument` If the configured stepping method is not recognized. 




        

<hr>



### function propagate\_no\_storage [2/2]

_Propagate the state of a vehicle from its current epoch to a specified end epoch without storing the state history._ 
```C++
State astrea::astro::Integrator::propagate_no_storage (
    const State & state0,
    const Date & endEpoch,
    Vehicle vehicle
) 
```





**Parameters:**


* `state0` The initial state from which to start propagation. 
* `endEpoch` The final epoch (end time) for the propagation. 
* `vehicle` The vehicle whose state is to be propagated. 



**Returns:**

[**State**](classastrea_1_1astro_1_1State.md) The final state of the vehicle at the end of the propagation interval. 





        

<hr>



### function set\_equations\_of\_motion 

_Set the equations of motion to be used for propagation._ 
```C++
template<typename T>
inline void astrea::astro::Integrator::set_equations_of_motion (
    const T & eom
) 
```





**Parameters:**


* `eom` The [**EquationsOfMotion**](classastrea_1_1astro_1_1EquationsOfMotion.md) object to be used for propagation. 




        

<hr>



### function set\_schedule 

_Set the schedule of events to be tracked during propagation._ 
```C++
void astrea::astro::Integrator::set_schedule (
    const Schedule & schedule
) 
```





**Parameters:**


* `schedule` The [**Schedule**](classastrea_1_1astro_1_1Schedule.md) object containing the events to be tracked. 




        

<hr>



### function ~Integrator 

_Default destructor for the_ [_**Integrator**_](classastrea_1_1astro_1_1Integrator.md) _class._
```C++
astrea::astro::Integrator::~Integrator () = default
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/propagation/numerical/Integrator.hpp`

