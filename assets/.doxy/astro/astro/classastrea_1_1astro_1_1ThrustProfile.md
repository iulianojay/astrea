

# Class astrea::astro::ThrustProfile



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**ThrustProfile**](classastrea_1_1astro_1_1ThrustProfile.md)



_A time-ordered set of non-overlapping constant-thrust intervals; no thrust outside them._ 

* `#include <ThrustProfile.hpp>`





































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ThrustProfile**](#function-thrustprofile-12) () = default<br>_Construct an empty profile that never thrusts._  |
|   | [**ThrustProfile**](#function-thrustprofile-22) (std::vector&lt; [**ThrustInterval**](structastrea_1_1astro_1_1ThrustInterval.md) &gt; intervals) <br>_Construct a profile from its intervals._  |
|  std::optional&lt; [**ThrustInterval**](structastrea_1_1astro_1_1ThrustInterval.md) &gt; | [**find\_interval\_at\_epoch**](#function-find_interval_at_epoch) (const [**Date**](classastrea_1_1astro_1_1Date.md) & epoch) const<br>_Find the interval containing an epoch._  |
|  [**AccelerationVector**](namespaceastrea_1_1astro.md#typedef-accelerationvector)&lt; frames::dynamic::ric &gt; | [**get\_acceleration\_at\_epoch**](#function-get_acceleration_at_epoch) (const [**Date**](classastrea_1_1astro_1_1Date.md) & epoch) const<br>_Get the thrust acceleration in the local RIC frame at an epoch._  |
|  const std::vector&lt; [**ThrustInterval**](structastrea_1_1astro_1_1ThrustInterval.md) &gt; & | [**get\_intervals**](#function-get_intervals) () const<br>_Get the intervals, sorted by start epoch._  |
|  Velocity | [**get\_total\_delta\_v**](#function-get_total_delta_v) () const<br>_Get the delta-v delivered by the whole profile._  |
|  bool | [**is\_empty**](#function-is_empty) () const<br>_Check whether the profile has no intervals._  |




























## Public Functions Documentation




### function ThrustProfile [1/2]

_Construct an empty profile that never thrusts._ 
```C++
astrea::astro::ThrustProfile::ThrustProfile () = default
```




<hr>



### function ThrustProfile [2/2]

_Construct a profile from its intervals._ 
```C++
explicit astrea::astro::ThrustProfile::ThrustProfile (
    std::vector< ThrustInterval > intervals
) 
```



Intervals are sorted by start epoch before validation. Intervals may touch (one ending exactly when the next starts) but not overlap.




**Parameters:**


* `intervals` The thrust intervals, in any order 



**Exception:**


* `std::invalid_argument` If an interval ends before it starts, has a negative acceleration, or has a direction whose norm differs from one by more than 1e-9, or if any two intervals overlap 




        

<hr>



### function find\_interval\_at\_epoch 

_Find the interval containing an epoch._ 
```C++
std::optional< ThrustInterval > astrea::astro::ThrustProfile::find_interval_at_epoch (
    const Date & epoch
) const
```



Start and end epochs are inclusive; when two intervals share an edge, the earlier interval is returned.




**Parameters:**


* `epoch` The epoch to look up 



**Returns:**

std::optional&lt;ThrustInterval&gt; The interval containing the epoch, or std::nullopt if there is none 





        

<hr>



### function get\_acceleration\_at\_epoch 

_Get the thrust acceleration in the local RIC frame at an epoch._ 
```C++
AccelerationVector < frames::dynamic::ric > astrea::astro::ThrustProfile::get_acceleration_at_epoch (
    const Date & epoch
) const
```





**Parameters:**


* `epoch` The epoch at which to evaluate the profile 



**Returns:**

[**AccelerationVector&lt;frames::dynamic::ric&gt;**](namespaceastrea_1_1astro.md#typedef-accelerationvector) The thrust acceleration in the local RIC frame, or a zero vector if the epoch is outside every interval 





        

<hr>



### function get\_intervals 

_Get the intervals, sorted by start epoch._ 
```C++
inline const std::vector< ThrustInterval > & astrea::astro::ThrustProfile::get_intervals () const
```





**Returns:**

const std::vector&lt;ThrustInterval&gt;& The intervals, sorted by start epoch 





        

<hr>



### function get\_total\_delta\_v 

_Get the delta-v delivered by the whole profile._ 
```C++
Velocity astrea::astro::ThrustProfile::get_total_delta_v () const
```



Computed as the sum of acceleration magnitude times duration over all intervals; mass depletion is ignored.




**Returns:**

Velocity The total delta-v of the profile 





        

<hr>



### function is\_empty 

_Check whether the profile has no intervals._ 
```C++
inline bool astrea::astro::ThrustProfile::is_empty () const
```





**Returns:**

bool True if the profile has no intervals (never thrusts) 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/platforms/vehicles/ThrustProfile.hpp`

