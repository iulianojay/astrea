

# Struct astrea::astro::IntegratorSettings



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**IntegratorSettings**](structastrea_1_1astro_1_1IntegratorSettings.md)



_Settings shared by every integrator._ 

* `#include <RungeKuttaIntegrator.hpp>`





















## Public Attributes

| Type | Name |
| ---: | :--- |
|  Unitless | [**absTol**](#variable-abstol)   = `1.0e-13`<br>_Absolute tolerance for the integrator._  |
|  Time | [**fixedTimeStep**](#variable-fixedtimestep)   = `30.0 \* mp\_units::si::unit\_symbols::s`<br>_Fixed timestep to use if useFixedStep is true._  |
|  Time | [**initialTimeStep**](#variable-initialtimestep)   = `1.0 \* mp\_units::si::unit\_symbols::s`<br>_Initial timestep for the integrator._  |
|  int | [**itMax**](#variable-itmax)   = `10000`<br>_Maximum number of iterations for the integrator._  |
|  bool | [**propagateStm**](#variable-propagatestm)   = `false`<br>_Flag to indicate whether to propagate the_ [_**State**_](classastrea_1_1astro_1_1State.md) _Transition Matrix (STM)._ |
|  Unitless | [**relTol**](#variable-reltol)   = `1.0e-13`<br>_Relative tolerance for the integrator._  |
|  [**StepMethod**](namespaceastrea_1_1astro.md#enum-stepmethod) | [**stepMethod**](#variable-stepmethod)   = `StepMethod::RKF78`<br>_Step method for the integrator._  |
|  bool | [**useFixedStep**](#variable-usefixedstep)   = `false`<br>_Flag to indicate whether to use a fixed timestep._  |












































## Public Attributes Documentation




### variable absTol 

_Absolute tolerance for the integrator._ 
```C++
Unitless astrea::astro::IntegratorSettings::absTol;
```




<hr>



### variable fixedTimeStep 

_Fixed timestep to use if useFixedStep is true._ 
```C++
Time astrea::astro::IntegratorSettings::fixedTimeStep;
```




<hr>



### variable initialTimeStep 

_Initial timestep for the integrator._ 
```C++
Time astrea::astro::IntegratorSettings::initialTimeStep;
```




<hr>



### variable itMax 

_Maximum number of iterations for the integrator._ 
```C++
int astrea::astro::IntegratorSettings::itMax;
```




<hr>



### variable propagateStm 

_Flag to indicate whether to propagate the_ [_**State**_](classastrea_1_1astro_1_1State.md) _Transition Matrix (STM)._
```C++
bool astrea::astro::IntegratorSettings::propagateStm;
```




<hr>



### variable relTol 

_Relative tolerance for the integrator._ 
```C++
Unitless astrea::astro::IntegratorSettings::relTol;
```




<hr>



### variable stepMethod 

_Step method for the integrator._ 
```C++
StepMethod astrea::astro::IntegratorSettings::stepMethod;
```




<hr>



### variable useFixedStep 

_Flag to indicate whether to use a fixed timestep._ 
```C++
bool astrea::astro::IntegratorSettings::useFixedStep;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/propagation/numerical/RungeKuttaIntegrator.hpp`

