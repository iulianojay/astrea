

# Struct astrea::astro::ThrustArc



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**ThrustArc**](structastrea_1_1astro_1_1ThrustArc.md)



_A constant-acceleration thrust arc centred on a point of the orbit._ [More...](#detailed-description)

* `#include <ArcThrustVehicle.hpp>`





















## Public Attributes

| Type | Name |
| ---: | :--- |
|  Acceleration | [**acceleration**](#variable-acceleration)  <br>_Thrust acceleration magnitude (thrust divided by mass)._  |
|  [**ArcCentre**](namespaceastrea_1_1astro.md#enum-arccentre) | [**centre**](#variable-centre)  <br>_Where the arc is centred._  |
|  [**Direction**](namespaceastrea_1_1astro.md#typedef-direction)&lt; frames::dynamic::ric &gt; | [**direction**](#variable-direction)  <br>_Unit thrust direction in the local RIC frame._  |
|  Angle | [**halfWidth**](#variable-halfwidth)  <br>_Half the arc's angular extent._  |












































## Detailed Description


The arc is on while the orbit position (argument of latitude for nodes and antinodes, true anomaly for apses) is within the half-width of its centre. A half-width of 180 deg or more thrusts over the whole orbit. 


    
## Public Attributes Documentation




### variable acceleration 

_Thrust acceleration magnitude (thrust divided by mass)._ 
```C++
Acceleration astrea::astro::ThrustArc::acceleration;
```




<hr>



### variable centre 

_Where the arc is centred._ 
```C++
ArcCentre astrea::astro::ThrustArc::centre;
```




<hr>



### variable direction 

_Unit thrust direction in the local RIC frame._ 
```C++
Direction<frames::dynamic::ric> astrea::astro::ThrustArc::direction;
```




<hr>



### variable halfWidth 

_Half the arc's angular extent._ 
```C++
Angle astrea::astro::ThrustArc::halfWidth;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/platforms/vehicles/ArcThrustVehicle.hpp`

