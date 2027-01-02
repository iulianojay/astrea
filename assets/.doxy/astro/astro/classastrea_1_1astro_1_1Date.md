

# Class astrea::astro::Date



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**Date**](classastrea_1_1astro_1_1Date.md)



_Class representing a date in the astrea astro library._ [More...](#detailed-description)

* `#include <Date.hpp>`

















## Public Types

| Type | Name |
| ---: | :--- |
| typedef std::chrono::duration&lt; std::int64\_t, std::nano &gt; | [**DurationSinceJ2000**](#typedef-durationsincej2000)  <br>_The exact storage of a date: integer nanoseconds since J2000._  |




















## Public Functions

| Type | Name |
| ---: | :--- |
|  constexpr | [**Date**](#function-date-12) (const [**JulianDate**](namespaceastrea_1_1astro.md#typedef-juliandate) & jdate=J2000) <br>_Construct a_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object from a_[_**JulianDate**_](namespaceastrea_1_1astro.md#typedef-juliandate) _._ |
|   | [**Date**](#function-date-22) (const std::string & epoch, const std::string & format="%Y-%m-%d %H:%M:%S") <br>_Construct a_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object from a_[_**JulianDate**_](namespaceastrea_1_1astro.md#typedef-juliandate) _._ |
|  Angle | [**body\_sidereal\_time**](#function-body_sidereal_time) () const<br>_Get the equivalent of GMST for an arbitrary celestial body._  |
|  int | [**day\_of\_year**](#function-day_of_year) () const<br>_Get the day of the year for this_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object._ |
|  std::string | [**epoch**](#function-epoch) () const<br>_Get the epoch of this_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object as a string._ |
|  Angle | [**gmst**](#function-gmst) () const<br>_Get the Greenwich Mean Sidereal Time (GMST) for this_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _around Earth._ |
|  std::chrono::time\_point&lt; std::chrono::gps\_clock &gt; | [**gps**](#function-gps) () const<br>_Get the_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _in GPS clock format._ |
|  std::chrono::time\_point&lt; Clock\_T &gt; | [**in\_clock**](#function-in_clock) () const<br>_Get the_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _in a specified clock format._ |
|  [**JulianDate**](namespaceastrea_1_1astro.md#typedef-juliandate) | [**jd**](#function-jd) () const<br>_Get the Julian date representation of this_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object._ |
|  double | [**jdn**](#function-jdn) () const<br>_Get the Julian date in days since the epoch._  |
|  std::chrono::duration&lt; double, std::chrono::days::period &gt; | [**mjd**](#function-mjd) () const<br>_Get the Modified Julian_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _(MJD) representation of this_[_**Date**_](classastrea_1_1astro_1_1Date.md) _object._ |
|  [**Date**](classastrea_1_1astro_1_1Date.md#function-date-12) | [**operator+**](#function-operator) (const Time & time) const<br>_Add a Time object to this_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object._ |
|  [**Date**](classastrea_1_1astro_1_1Date.md#function-date-12) & | [**operator+=**](#function-operator_1) (const Time & time) <br>_Add a Time object to this_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object in place._ |
|  [**Date**](classastrea_1_1astro_1_1Date.md#function-date-12) | [**operator-**](#function-operator-) (const Time & time) const<br>_Subtract a Time object from this_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object._ |
|  Time | [**operator-**](#function-operator-_1) (const [**Date**](classastrea_1_1astro_1_1Date.md#function-date-12) & other) const<br>_Subtract another_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object from this_[_**Date**_](classastrea_1_1astro_1_1Date.md) _object._ |
|  [**Date**](classastrea_1_1astro_1_1Date.md#function-date-12) & | [**operator-=**](#function-operator-_2) (const Time & time) <br>_Subtract a Time object from this_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object in place._ |
|  auto | [**operator&lt;=&gt;**](#function-operator) (const [**Date**](classastrea_1_1astro_1_1Date.md#function-date-12) & other) const<br>_Compare this_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object with another_[_**Date**_](classastrea_1_1astro_1_1Date.md) _object._ |
|  bool | [**operator==**](#function-operator_2) (const [**Date**](classastrea_1_1astro_1_1Date.md#function-date-12) & other) const<br>_Check if this_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object is equal to another_[_**Date**_](classastrea_1_1astro_1_1Date.md) _object._ |
|  Time | [**seconds\_in\_local\_day**](#function-seconds_in_local_day) () const<br>_Get the seconds in the local day for this_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object._ |
|  std::chrono::time\_point&lt; std::chrono::system\_clock &gt; | [**sys**](#function-sys) () const<br>_Get the_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _in sys clock format._ |
|  std::chrono::time\_point&lt; std::chrono::tai\_clock &gt; | [**tai**](#function-tai) () const<br>_Get the_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _in TAI clock format._ |
|  [**BarycentricCoordinateTime**](namespaceastrea_1_1astro.md#typedef-barycentriccoordinatetime) | [**tcb**](#function-tcb) () const<br>_Get the_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _in Barycentric Coordinate Time (TCB) clock format._ |
|  [**GeocentricCoordinateTime**](namespaceastrea_1_1astro.md#typedef-geocentriccoordinatetime) | [**tcg**](#function-tcg) () const<br>_Get the_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _in_[_**Geocentric**_](classastrea_1_1astro_1_1Geocentric.md) _Coordinate Time (TCG) clock format._ |
|  [**BarycentricDynamicalTime**](namespaceastrea_1_1astro.md#typedef-barycentricdynamicaltime) | [**tdb**](#function-tdb) () const<br>_Get the_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _in Barycentric Dynamical Time (TDB) clock format._ |
|  [**TerrestrialTime**](namespaceastrea_1_1astro.md#typedef-terrestrialtime) | [**tt**](#function-tt) () const<br>_Get the_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _in Terrestrial Time (TT) clock format._ |
|  [**UniversalTime**](namespaceastrea_1_1astro.md#typedef-universaltime) | [**ut1**](#function-ut1) () const<br>_Get the_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _in Universal Time (UT1) clock format._ |
|  std::chrono::time\_point&lt; std::chrono::utc\_clock &gt; | [**utc**](#function-utc) () const<br>_Get the_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _in UTC clock format._ |
|  std::chrono::year\_month\_day | [**year\_month\_day**](#function-year_month_day) () const<br>_Get the year, month, and day representation of this_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object._ |
|   | [**~Date**](#function-date) () = default<br>_Destructor for_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _._ |


## Public Static Functions

| Type | Name |
| ---: | :--- |
|  const [**Date**](classastrea_1_1astro_1_1Date.md#function-date-12) | [**now**](#function-now) () noexcept<br>_Get the current date and time as a_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object._ |


























## Detailed Description


This class provides functionality for handling dates, including conversions to and from Julian dates, sidereal time calculations, and various clock conversions.


The date is stored as an integer count of nanoseconds since J2000 (on the Julian date scale), so adding, subtracting and comparing dates is exact to the nanosecond. A double Julian date only resolves about 40 microseconds near J2000, which accumulates into metres of drift for solvers that step dates hundreds of times. The integer count covers J2000 +/- 292 years. 


    
## Public Types Documentation




### typedef DurationSinceJ2000 

_The exact storage of a date: integer nanoseconds since J2000._ 
```C++
using astrea::astro::Date::DurationSinceJ2000 =  std::chrono::duration<std::int64_t, std::nano>;
```




<hr>
## Public Functions Documentation




### function Date [1/2]

_Construct a_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object from a_[_**JulianDate**_](namespaceastrea_1_1astro.md#typedef-juliandate) _._
```C++
inline constexpr astrea::astro::Date::Date (
    const JulianDate & jdate=J2000
) 
```





**Parameters:**


* `jdate` The [**JulianDate**](namespaceastrea_1_1astro.md#typedef-juliandate) to initialize the [**Date**](classastrea_1_1astro_1_1Date.md) object. 




        

<hr>



### function Date [2/2]

_Construct a_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object from a_[_**JulianDate**_](namespaceastrea_1_1astro.md#typedef-juliandate) _._
```C++
inline astrea::astro::Date::Date (
    const std::string & epoch,
    const std::string & format="%Y-%m-%d %H:%M:%S"
) 
```





**Parameters:**


* `epoch` The [**JulianDate**](namespaceastrea_1_1astro.md#typedef-juliandate) to initialize the [**Date**](classastrea_1_1astro_1_1Date.md) object. 
* `format` The format of the date string, default is "%Y-%m-%d %H:%M:%S". 



**Exception:**


* `std::invalid_argument` If the epoch does not match the format or contains unparsed trailing characters. 




        

<hr>



### function body\_sidereal\_time 

_Get the equivalent of GMST for an arbitrary celestial body._ 
```C++
template<IsCelestialBody auto _body_>
inline Angle astrea::astro::Date::body_sidereal_time () const
```



Computes the accumulated rotation angle of the body's prime meridian relative to its inertial reference direction since J2000, using the body's rotation rate.




**Parameters:**


* `body` The celestial body whose prime meridian angle is desired. 



**Returns:**

Angle The body's prime meridian rotation angle, wrapped to [0, 2π). 





        

<hr>



### function day\_of\_year 

_Get the day of the year for this_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object._
```C++
inline int astrea::astro::Date::day_of_year () const
```





**Returns:**

int The day of the year for this [**Date**](classastrea_1_1astro_1_1Date.md) object, starting from 1. 





        

<hr>



### function epoch 

_Get the epoch of this_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object as a string._
```C++
std::string astrea::astro::Date::epoch () const
```





**Returns:**

std::string The epoch of this [**Date**](classastrea_1_1astro_1_1Date.md) object formatted as a string. 





        

<hr>



### function gmst 

_Get the Greenwich Mean Sidereal Time (GMST) for this_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _around Earth._
```C++
Angle astrea::astro::Date::gmst () const
```





**Returns:**

Angle The Greenwich Mean Sidereal Time for this [**Date**](classastrea_1_1astro_1_1Date.md) around Earth. 





        

<hr>



### function gps 

_Get the_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _in GPS clock format._
```C++
inline std::chrono::time_point< std::chrono::gps_clock > astrea::astro::Date::gps () const
```





**Returns:**

std::chrono::time\_point&lt;std::chrono::gps\_clock&gt; 





        

<hr>



### function in\_clock 

_Get the_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _in a specified clock format._
```C++
template<typename Clock_T>
inline std::chrono::time_point< Clock_T > astrea::astro::Date::in_clock () const
```



Clocks with floating-point durations receive the full-precision value. Clocks with integer durations are rounded to their own resolution.




**Template parameters:**


* `Clock_T` The clock type to convert to. 



**Returns:**

std::chrono::time\_point&lt;Clock\_T&gt; The [**Date**](classastrea_1_1astro_1_1Date.md) in the specified clock format. 





        

<hr>



### function jd 

_Get the Julian date representation of this_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object._
```C++
inline JulianDate astrea::astro::Date::jd () const
```





**Returns:**

[**JulianDate**](namespaceastrea_1_1astro.md#typedef-juliandate) The Julian date representation of this [**Date**](classastrea_1_1astro_1_1Date.md) object. 





        

<hr>



### function jdn 

_Get the Julian date in days since the epoch._ 
```C++
inline double astrea::astro::Date::jdn () const
```





**Returns:**

double The Julian date in days since the epoch. 





        

<hr>



### function mjd 

_Get the Modified Julian_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _(MJD) representation of this_[_**Date**_](classastrea_1_1astro_1_1Date.md) _object._
```C++
inline std::chrono::duration< double, std::chrono::days::period > astrea::astro::Date::mjd () const
```





**Returns:**

std::chrono::duration&lt;double, std::chrono::days::period&gt; The Modified Julian [**Date**](classastrea_1_1astro_1_1Date.md) representation of this [**Date**](classastrea_1_1astro_1_1Date.md) object. 





        

<hr>



### function operator+ 

_Add a Time object to this_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object._
```C++
Date astrea::astro::Date::operator+ (
    const Time & time
) const
```





**Parameters:**


* `time` The Time object to add. 



**Returns:**

[**Date**](classastrea_1_1astro_1_1Date.md) A new [**Date**](classastrea_1_1astro_1_1Date.md) object representing the result of the addition. 





        

<hr>



### function operator+= 

_Add a Time object to this_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object in place._
```C++
Date & astrea::astro::Date::operator+= (
    const Time & time
) 
```





**Parameters:**


* `time` The Time object to add. 



**Returns:**

[**Date**](classastrea_1_1astro_1_1Date.md)& A reference to this [**Date**](classastrea_1_1astro_1_1Date.md) object after the addition. 





        

<hr>



### function operator- 

_Subtract a Time object from this_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object._
```C++
Date astrea::astro::Date::operator- (
    const Time & time
) const
```





**Parameters:**


* `time` The Time object to subtract. 



**Returns:**

[**Date**](classastrea_1_1astro_1_1Date.md) A new [**Date**](classastrea_1_1astro_1_1Date.md) object representing the result of the subtraction. 





        

<hr>



### function operator- 

_Subtract another_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object from this_[_**Date**_](classastrea_1_1astro_1_1Date.md) _object._
```C++
Time astrea::astro::Date::operator- (
    const Date & other
) const
```





**Parameters:**


* `other` The [**Date**](classastrea_1_1astro_1_1Date.md) object to subtract. 



**Returns:**

Time A Time object representing the difference between the two dates. 





        

<hr>



### function operator-= 

_Subtract a Time object from this_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object in place._
```C++
Date & astrea::astro::Date::operator-= (
    const Time & time
) 
```





**Parameters:**


* `time` The Time object to subtract. 



**Returns:**

[**Date**](classastrea_1_1astro_1_1Date.md)& A reference to this [**Date**](classastrea_1_1astro_1_1Date.md) object after the subtraction. 





        

<hr>



### function operator&lt;=&gt; 

_Compare this_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object with another_[_**Date**_](classastrea_1_1astro_1_1Date.md) _object._
```C++
inline auto astrea::astro::Date::operator<=> (
    const Date & other
) const
```





**Parameters:**


* `other` The [**Date**](classastrea_1_1astro_1_1Date.md) object to compare with. 



**Returns:**

std::strong\_ordering A strong ordering result indicating the comparison. 





        

<hr>



### function operator== 

_Check if this_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object is equal to another_[_**Date**_](classastrea_1_1astro_1_1Date.md) _object._
```C++
inline bool astrea::astro::Date::operator== (
    const Date & other
) const
```





**Parameters:**


* `other` The [**Date**](classastrea_1_1astro_1_1Date.md) object to compare with. 



**Returns:**

bool True if the two [**Date**](classastrea_1_1astro_1_1Date.md) objects are equal, false otherwise. 





        

<hr>



### function seconds\_in\_local\_day 

_Get the seconds in the local day for this_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object._
```C++
inline Time astrea::astro::Date::seconds_in_local_day () const
```





**Returns:**

Time The seconds in the local day for this [**Date**](classastrea_1_1astro_1_1Date.md) object. 





        

<hr>



### function sys 

_Get the_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _in sys clock format._
```C++
inline std::chrono::time_point< std::chrono::system_clock > astrea::astro::Date::sys () const
```





**Returns:**

std::chrono::time\_point&lt;std::chrono::system\_clock&gt; 





        

<hr>



### function tai 

_Get the_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _in TAI clock format._
```C++
inline std::chrono::time_point< std::chrono::tai_clock > astrea::astro::Date::tai () const
```





**Returns:**

std::chrono::time\_point&lt;std::chrono::tai\_clock&gt; 





        

<hr>



### function tcb 

_Get the_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _in Barycentric Coordinate Time (TCB) clock format._
```C++
inline BarycentricCoordinateTime astrea::astro::Date::tcb () const
```





**Returns:**

[**BarycentricCoordinateTime**](namespaceastrea_1_1astro.md#typedef-barycentriccoordinatetime) The [**Date**](classastrea_1_1astro_1_1Date.md) in TCB clock format. 





        

<hr>



### function tcg 

_Get the_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _in_[_**Geocentric**_](classastrea_1_1astro_1_1Geocentric.md) _Coordinate Time (TCG) clock format._
```C++
inline GeocentricCoordinateTime astrea::astro::Date::tcg () const
```





**Returns:**

[**GeocentricCoordinateTime**](namespaceastrea_1_1astro.md#typedef-geocentriccoordinatetime) The [**Date**](classastrea_1_1astro_1_1Date.md) in TCG clock format. 





        

<hr>



### function tdb 

_Get the_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _in Barycentric Dynamical Time (TDB) clock format._
```C++
inline BarycentricDynamicalTime astrea::astro::Date::tdb () const
```





**Returns:**

[**BarycentricDynamicalTime**](namespaceastrea_1_1astro.md#typedef-barycentricdynamicaltime) The [**Date**](classastrea_1_1astro_1_1Date.md) in TDB clock format. 





        

<hr>



### function tt 

_Get the_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _in Terrestrial Time (TT) clock format._
```C++
inline TerrestrialTime astrea::astro::Date::tt () const
```





**Returns:**

[**TerrestrialTime**](namespaceastrea_1_1astro.md#typedef-terrestrialtime) The [**Date**](classastrea_1_1astro_1_1Date.md) in TT clock format. 





        

<hr>



### function ut1 

_Get the_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _in Universal Time (UT1) clock format._
```C++
inline UniversalTime astrea::astro::Date::ut1 () const
```





**Returns:**

[**UniversalTime**](namespaceastrea_1_1astro.md#typedef-universaltime) The [**Date**](classastrea_1_1astro_1_1Date.md) in UT1 clock format. 





        

<hr>



### function utc 

_Get the_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _in UTC clock format._
```C++
inline std::chrono::time_point< std::chrono::utc_clock > astrea::astro::Date::utc () const
```





**Returns:**

std::chrono::time\_point&lt;std::chrono::utc\_clock&gt; 





        

<hr>



### function year\_month\_day 

_Get the year, month, and day representation of this_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object._
```C++
inline std::chrono::year_month_day astrea::astro::Date::year_month_day () const
```





**Returns:**

std::chrono::year\_month\_day The year, month, and day representation of this [**Date**](classastrea_1_1astro_1_1Date.md) object. 





        

<hr>



### function ~Date 

_Destructor for_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _._
```C++
astrea::astro::Date::~Date () = default
```




<hr>
## Public Static Functions Documentation




### function now 

_Get the current date and time as a_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _object._
```C++
static const Date astrea::astro::Date::now () noexcept
```





**Returns:**

const [**Date**](classastrea_1_1astro_1_1Date.md) The current date and time. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/time/Date.hpp`

