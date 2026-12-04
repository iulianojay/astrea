

# Struct astrea::astro::BarycentricDynamicalTimeClock



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**BarycentricDynamicalTimeClock**](structastrea_1_1astro_1_1BarycentricDynamicalTimeClock.md)



_A clock implementation for Barycentric Dynamical Time (TDB)._ [More...](#detailed-description)

* `#include <BarycentricDynamicalTimeClock.hpp>`

















## Public Types

| Type | Name |
| ---: | :--- |
| typedef std::chrono::duration&lt; [**rep**](structastrea_1_1astro_1_1BarycentricDynamicalTimeClock.md#typedef-rep), [**period**](structastrea_1_1astro_1_1BarycentricDynamicalTimeClock.md#typedef-period) &gt; | [**duration**](#typedef-duration)  <br>_The duration type, representing time in seconds._  |
| typedef std::ratio&lt; 1 &gt; | [**period**](#typedef-period)  <br>_The period type, seconds._  |
| typedef double | [**rep**](#typedef-rep)  <br>_The representation type, a double for sub-second precision._  |
| typedef std::chrono::time\_point&lt; [**BarycentricDynamicalTimeClock**](structastrea_1_1astro_1_1BarycentricDynamicalTimeClock.md) &gt; | [**time\_point**](#typedef-time_point)  <br>_The time point type for TDB, using_ [_**BarycentricDynamicalTimeClock**_](structastrea_1_1astro_1_1BarycentricDynamicalTimeClock.md) _._ |






## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  bool | [**is\_steady**](#variable-is_steady)   = `false`<br>_TDB is not a steady clock; it is anchored to TAI._  |
















## Public Static Functions

| Type | Name |
| ---: | :--- |
|  auto | [**from\_sys**](#function-from_sys) (std::chrono::sys\_time&lt; Duration &gt; const & timePoint) noexcept<br>_Converts a system time point to a Barycentric Dynamical Time time point._  |
|  [**time\_point**](structastrea_1_1astro_1_1BarycentricDynamicalTimeClock.md#typedef-time_point) | [**now**](#function-now) () noexcept<br>_Gets the current time point in Barycentric Dynamical Time format._  |
|  auto | [**to\_sys**](#function-to_sys) ([**BarycentricDynamicalTimePoint**](namespaceastrea_1_1astro.md#typedef-barycentricdynamicaltimepoint)&lt; Duration &gt; const & timePoint) noexcept<br>_Converts a Barycentric Dynamical Time time point to a system time point._  |


























## Detailed Description


Barycentric Dynamical Time is the independent time argument of barycentric ephemerides. It differs from Terrestrial Time (TT) only by periodic terms caused by the eccentricity of Earth's orbit, the largest of which is ~1.66 ms. This clock uses the two leading periodic terms, which agree with the full series to ~30 us. 


    
## Public Types Documentation




### typedef duration 

_The duration type, representing time in seconds._ 
```C++
using astrea::astro::BarycentricDynamicalTimeClock::duration =  std::chrono::duration<rep, period>;
```




<hr>



### typedef period 

_The period type, seconds._ 
```C++
using astrea::astro::BarycentricDynamicalTimeClock::period =  std::ratio<1>;
```




<hr>



### typedef rep 

_The representation type, a double for sub-second precision._ 
```C++
using astrea::astro::BarycentricDynamicalTimeClock::rep =  double;
```




<hr>



### typedef time\_point 

_The time point type for TDB, using_ [_**BarycentricDynamicalTimeClock**_](structastrea_1_1astro_1_1BarycentricDynamicalTimeClock.md) _._
```C++
using astrea::astro::BarycentricDynamicalTimeClock::time_point =  std::chrono::time_point<BarycentricDynamicalTimeClock>;
```




<hr>
## Public Static Attributes Documentation




### variable is\_steady 

_TDB is not a steady clock; it is anchored to TAI._ 
```C++
bool astrea::astro::BarycentricDynamicalTimeClock::is_steady;
```




<hr>
## Public Static Functions Documentation




### function from\_sys 

_Converts a system time point to a Barycentric Dynamical Time time point._ 
```C++
template<class Duration>
static inline auto astrea::astro::BarycentricDynamicalTimeClock::from_sys (
    std::chrono::sys_time< Duration > const & timePoint
) noexcept
```



The conversion route is: UTC → TT → TDB




**Template parameters:**


* `Duration` The duration type of the system time point. 



**Parameters:**


* `timePoint` The system time point to convert. 



**Returns:**

[**BarycentricDynamicalTimePoint**](namespaceastrea_1_1astro.md#typedef-barycentricdynamicaltimepoint) The converted TDB time point.


[https://ntrs.nasa.gov/api/citations/20220014814/downloads/NASA](https://ntrs.nasa.gov/api/citations/20220014814/downloads/NASA)%20TP%2020220014814%20final.pdf 


        

<hr>



### function now 

_Gets the current time point in Barycentric Dynamical Time format._ 
```C++
static inline time_point astrea::astro::BarycentricDynamicalTimeClock::now () noexcept
```





**Returns:**

[**BarycentricDynamicalTimeClock::time\_point**](structastrea_1_1astro_1_1BarycentricDynamicalTimeClock.md#typedef-time_point) The current time point in TDB format. 





        

<hr>



### function to\_sys 

_Converts a Barycentric Dynamical Time time point to a system time point._ 
```C++
template<class Duration>
static inline auto astrea::astro::BarycentricDynamicalTimeClock::to_sys (
    BarycentricDynamicalTimePoint < Duration > const & timePoint
) noexcept
```



The conversion route is: TDB → TT → UTC. The periodic terms are evaluated at TDB rather than TT, which changes them by less than a nanosecond.




**Template parameters:**


* `Duration` The duration type of the TDB time point. 



**Parameters:**


* `timePoint` The TDB time point to convert. 



**Returns:**

std::chrono::sys\_time&lt;std::chrono::tai\_clock::duration&gt; The converted system time point.


[https://ntrs.nasa.gov/api/citations/20220014814/downloads/NASA](https://ntrs.nasa.gov/api/citations/20220014814/downloads/NASA)%20TP%2020220014814%20final.pdf 


        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/time/clocks/BarycentricDynamicalTimeClock.hpp`

