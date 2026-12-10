

# Struct astrea::trace::SensorFrameDirection



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**trace**](namespaceastrea_1_1trace.md) **>** [**SensorFrameDirection**](structastrea_1_1trace_1_1SensorFrameDirection.md)



_Direction of a target in a sensor's own axes._ [More...](#detailed-description)

* `#include <FieldOfView.hpp>`





















## Public Attributes

| Type | Name |
| ---: | :--- |
|  Unitless | [**alongTrack**](#variable-alongtrack)  <br>_Component along the along-track axis._  |
|  Unitless | [**boresight**](#variable-boresight)  <br>_Component along the boresight._  |
|  Unitless | [**crossTrack**](#variable-crosstrack)  <br>_Component along the cross-track axis._  |












































## Detailed Description


The components are the projections of the unit target direction onto the sensor's along-track axis, its cross-track axis (boresight x along-track) and its boresight. Being projections, they do not depend on the frame the sensor and target vectors were expressed in. 


    
## Public Attributes Documentation




### variable alongTrack 

_Component along the along-track axis._ 
```C++
Unitless astrea::trace::SensorFrameDirection::alongTrack;
```




<hr>



### variable boresight 

_Component along the boresight._ 
```C++
Unitless astrea::trace::SensorFrameDirection::boresight;
```




<hr>



### variable crossTrack 

_Component along the cross-track axis._ 
```C++
Unitless astrea::trace::SensorFrameDirection::crossTrack;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/trace/trace/platforms/sensors/fov/FieldOfView.hpp`

