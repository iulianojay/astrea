

# Struct astrea::astro::StepEventOutcome



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**StepEventOutcome**](structastrea_1_1astro_1_1StepEventOutcome.md)



_What an integrator's event hook reports before each step._ 

* `#include <RungeKuttaIntegrator.hpp>`





















## Public Attributes

| Type | Name |
| ---: | :--- |
|  bool | [**eventTriggered**](#variable-eventtriggered)  <br>_An event changed the integrated value._  |
|  bool | [**isTerminal**](#variable-isterminal)  <br>_Stop integrating._  |












































## Public Attributes Documentation




### variable eventTriggered 

_An event changed the integrated value._ 
```C++
bool astrea::astro::StepEventOutcome::eventTriggered;
```




<hr>



### variable isTerminal 

_Stop integrating._ 
```C++
bool astrea::astro::StepEventOutcome::isTerminal;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/propagation/numerical/RungeKuttaIntegrator.hpp`

