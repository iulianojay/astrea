

# Struct astrea::astro::UT1Clock



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**UT1Clock**](structastrea_1_1astro_1_1UT1Clock.md)



_A clock implementation for Universal Time (UT1)._ [More...](#detailed-description)

* `#include <UT1Clock.hpp>`

















## Public Types

| Type | Name |
| ---: | :--- |
| typedef std::chrono::duration&lt; [**rep**](structastrea_1_1astro_1_1UT1Clock.md#typedef-rep), [**period**](structastrea_1_1astro_1_1UT1Clock.md#typedef-period) &gt; | [**duration**](#typedef-duration)  <br>_The duration type, representing time in seconds._  |
| typedef std::ratio&lt; 1 &gt; | [**period**](#typedef-period)  <br>_The period type, seconds._  |
| typedef double | [**rep**](#typedef-rep)  <br>_The representation type, a double for sub-second precision._  |
| typedef std::chrono::time\_point&lt; [**UT1Clock**](structastrea_1_1astro_1_1UT1Clock.md) &gt; | [**time\_point**](#typedef-time_point)  <br>_The time point type for UT1, using_ [_**UT1Clock**_](structastrea_1_1astro_1_1UT1Clock.md) _._ |






## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  bool | [**is\_steady**](#variable-is_steady)   = `false`<br>_UT1 follows Earth's irregular rotation._  |
















## Public Static Functions

| Type | Name |
| ---: | :--- |
|  auto | [**from\_sys**](#function-from_sys) (std::chrono::sys\_time&lt; Duration &gt; const & timePoint) noexcept<br>_Converts a system time point to a UT1 time point._  |
|  [**time\_point**](structastrea_1_1astro_1_1UT1Clock.md#typedef-time_point) | [**now**](#function-now) () noexcept<br>_Gets the current time point in UT1 format._  |
|  auto | [**to\_sys**](#function-to_sys) ([**UniversalDateTime**](namespaceastrea_1_1astro.md#typedef-universaldatetime)&lt; Duration &gt; const & timePoint) noexcept<br>_Converts a UT1 time point to a system time point._  |
|  [**duration**](structastrea_1_1astro_1_1UT1Clock.md#typedef-duration) | [**ut1\_minus\_utc**](#function-ut1_minus_utc) (const std::chrono::sys\_time&lt; [**duration**](structastrea_1_1astro_1_1UT1Clock.md#typedef-duration) &gt; & utc) <br>_Get UT1 - UTC at a given UTC instant._  |


























## Detailed Description


UT1 is the time scale defined by Earth's rotation angle, and is the argument of sidereal time. It departs from UTC by the measured UT1 - UTC (kept within +/-0.9 s by leap seconds), taken from the Earth Orientation Parameters.


Time points count seconds since 1970-01-01 00:00:00 on the UT1 scale, sharing the system clock epoch so that a UT1 time point read on the system clock epoch gives the Julian date on the UT1 scale. 


    
## Public Types Documentation




### typedef duration 

_The duration type, representing time in seconds._ 
```C++
using astrea::astro::UT1Clock::duration =  std::chrono::duration<rep, period>;
```




<hr>



### typedef period 

_The period type, seconds._ 
```C++
using astrea::astro::UT1Clock::period =  std::ratio<1>;
```




<hr>



### typedef rep 

_The representation type, a double for sub-second precision._ 
```C++
using astrea::astro::UT1Clock::rep =  double;
```




<hr>



### typedef time\_point 

_The time point type for UT1, using_ [_**UT1Clock**_](structastrea_1_1astro_1_1UT1Clock.md) _._
```C++
using astrea::astro::UT1Clock::time_point =  std::chrono::time_point<UT1Clock>;
```




<hr>
## Public Static Attributes Documentation




### variable is\_steady 

_UT1 follows Earth's irregular rotation._ 
```C++
bool astrea::astro::UT1Clock::is_steady;
```




<hr>
## Public Static Functions Documentation




### function from\_sys 

_Converts a system time point to a UT1 time point._ 
```C++
template<class Duration>
static inline auto astrea::astro::UT1Clock::from_sys (
    std::chrono::sys_time< Duration > const & timePoint
) noexcept
```





**Template parameters:**


* `Duration` The duration type of the system time point. 



**Parameters:**


* `timePoint` The system time point to convert. 



**Returns:**

[**UniversalDateTime&lt;UT1Clock::duration&gt;**](namespaceastrea_1_1astro.md#typedef-universaldatetime) The converted UT1 time point. 





        

<hr>



### function now 

_Gets the current time point in UT1 format._ 
```C++
static inline time_point astrea::astro::UT1Clock::now () noexcept
```





**Returns:**

[**UT1Clock::time\_point**](structastrea_1_1astro_1_1UT1Clock.md#typedef-time_point) The current time point in UT1 format. 





        

<hr>



### function to\_sys 

_Converts a UT1 time point to a system time point._ 
```C++
template<class Duration>
static inline auto astrea::astro::UT1Clock::to_sys (
    UniversalDateTime < Duration > const & timePoint
) noexcept
```



UT1 - UTC is a function of UTC, so it is evaluated at an estimate of UTC and refined once. UT1 - UTC changes by a few milliseconds per day, so a single refinement is exact to well below a nanosecond.




**Template parameters:**


* `Duration` The duration type of the UT1 time point. 



**Parameters:**


* `timePoint` The UT1 time point to convert. 



**Returns:**

std::chrono::sys\_time&lt;UT1Clock::duration&gt; The converted system time point. 





        

<hr>



### function ut1\_minus\_utc 

_Get UT1 - UTC at a given UTC instant._ 
```C++
static duration astrea::astro::UT1Clock::ut1_minus_utc (
    const std::chrono::sys_time< duration > & utc
) 
```



TAI - UT1 is interpolated from the Earth Orientation Parameters rather than UT1 - UTC since it is continuous across leap seconds. TAI - UTC comes from the leap-second table.




**Parameters:**


* `utc` The UTC instant. 



**Returns:**

duration UT1 - UTC at the given instant.




**Note:**

Instants outside the range of available Earth Orientation Parameters data use the nearest tabulated TAI - UT1. 




**Note:**

TAI - UTC is only exact from 1972 onward, when UTC adopted integer leap seconds. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/time/clocks/UT1Clock.hpp`

