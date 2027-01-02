

# Struct astrea::astro::ThrustInterval



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**ThrustInterval**](structastrea_1_1astro_1_1ThrustInterval.md)



_A window of constant thrust acceleration with a constant direction in the local orbital frame._ [More...](#detailed-description)

* `#include <ThrustProfile.hpp>`





















## Public Attributes

| Type | Name |
| ---: | :--- |
|  Acceleration | [**acceleration**](#variable-acceleration)  <br>_Thrust acceleration magnitude (thrust divided by mass)._  |
|  [**Direction**](namespaceastrea_1_1astro.md#typedef-direction)&lt; frames::dynamic::ric &gt; | [**direction**](#variable-direction)  <br>_Unit thrust direction in the local RIC frame._  |
|  [**Date**](classastrea_1_1astro_1_1Date.md) | [**end**](#variable-end)  <br>_When thrusting stops._  |
|  [**Date**](classastrea_1_1astro_1_1Date.md) | [**start**](#variable-start)  <br>_When thrusting starts._  |












































## Detailed Description


The direction is fixed in the radial/in-track/cross-track frame of the instantaneous state, so it turns with the orbit. 


    
## Public Attributes Documentation




### variable acceleration 

_Thrust acceleration magnitude (thrust divided by mass)._ 
```C++
Acceleration astrea::astro::ThrustInterval::acceleration;
```




<hr>



### variable direction 

_Unit thrust direction in the local RIC frame._ 
```C++
Direction<frames::dynamic::ric> astrea::astro::ThrustInterval::direction;
```




<hr>



### variable end 

_When thrusting stops._ 
```C++
Date astrea::astro::ThrustInterval::end;
```




<hr>



### variable start 

_When thrusting starts._ 
```C++
Date astrea::astro::ThrustInterval::start;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/platforms/vehicles/ThrustProfile.hpp`

