

# Struct astrea::trace::SensorPointing



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**trace**](namespaceastrea_1_1trace.md) **>** [**SensorPointing**](structastrea_1_1trace_1_1SensorPointing.md)



_Earth-fixed pointing of a sensor at a single timestep._ [More...](#detailed-description)

* `#include <typedefs.hpp>`





















## Public Attributes

| Type | Name |
| ---: | :--- |
|  [**EcefRadiusVec**](namespaceastrea_1_1trace.md#typedef-ecefradiusvec) | [**alongTrack**](#variable-alongtrack)  <br>_In-track direction of the parent platform._  |
|  [**EcefRadiusVec**](namespaceastrea_1_1trace.md#typedef-ecefradiusvec) | [**boresight**](#variable-boresight)  <br>_Boresight direction._  |












































## Detailed Description


Stored in the Earth-fixed frame so the per-pair inner loop can compare it directly against Earth-fixed relative vectors without rotating every pair at every timestep. The along-track axis fixes the orientation of non-axisymmetric fields of view about the boresight. 


    
## Public Attributes Documentation




### variable alongTrack 

_In-track direction of the parent platform._ 
```C++
EcefRadiusVec astrea::trace::SensorPointing::alongTrack;
```




<hr>



### variable boresight 

_Boresight direction._ 
```C++
EcefRadiusVec astrea::trace::SensorPointing::boresight;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/trace/trace/types/typedefs.hpp`

