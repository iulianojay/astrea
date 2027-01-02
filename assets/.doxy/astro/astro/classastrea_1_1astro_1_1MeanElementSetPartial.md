

# Class astrea::astro::MeanElementSetPartial



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**MeanElementSetPartial**](classastrea_1_1astro_1_1MeanElementSetPartial.md)



_The time derivative of a mean element set._ 

* `#include <MeanElementSet.hpp>`





































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**MeanElementSetPartial**](#function-meanelementsetpartial-12) () = default<br>_Default constructor._  |
|   | [**MeanElementSetPartial**](#function-meanelementsetpartial-22) (const Velocity & semimajorRate, const UnitlessPerTime & hRate, const UnitlessPerTime & kRate, const UnitlessPerTime & pRate, const UnitlessPerTime & qRate, const AngularVelocity & meanLongitudeRate) <br>_Construct the rates of each element._  |
|  const UnitlessPerTime & | [**get\_h\_rate**](#function-get_h_rate) () const<br>_Get the rate of h = e sin(omega + Omega)._  |
|  const UnitlessPerTime & | [**get\_k\_rate**](#function-get_k_rate) () const<br>_Get the rate of k = e cos(omega + Omega)._  |
|  const AngularVelocity & | [**get\_mean\_longitude\_rate**](#function-get_mean_longitude_rate) () const<br>_Get the mean longitude rate._  |
|  const UnitlessPerTime & | [**get\_p\_rate**](#function-get_p_rate) () const<br>_Get the rate of p = tan(i / 2) sin(Omega)._  |
|  const UnitlessPerTime & | [**get\_q\_rate**](#function-get_q_rate) () const<br>_Get the rate of q = tan(i / 2) cos(Omega)._  |
|  const Velocity & | [**get\_semimajor\_rate**](#function-get_semimajor_rate) () const<br>_Get the semimajor axis rate._  |
|  [**MeanElementSetPartial**](classastrea_1_1astro_1_1MeanElementSetPartial.md#function-meanelementsetpartial-12) | [**operator\***](#function-operator) (const Unitless & scalar) const<br>_Scale the rates._  |
|  [**MeanElementSetPartial**](classastrea_1_1astro_1_1MeanElementSetPartial.md#function-meanelementsetpartial-12) | [**operator+**](#function-operator_1) (const [**MeanElementSetPartial**](classastrea_1_1astro_1_1MeanElementSetPartial.md#function-meanelementsetpartial-12) & other) const<br>_Add another set of rates._  |




























## Public Functions Documentation




### function MeanElementSetPartial [1/2]

_Default constructor._ 
```C++
astrea::astro::MeanElementSetPartial::MeanElementSetPartial () = default
```




<hr>



### function MeanElementSetPartial [2/2]

_Construct the rates of each element._ 
```C++
astrea::astro::MeanElementSetPartial::MeanElementSetPartial (
    const Velocity & semimajorRate,
    const UnitlessPerTime & hRate,
    const UnitlessPerTime & kRate,
    const UnitlessPerTime & pRate,
    const UnitlessPerTime & qRate,
    const AngularVelocity & meanLongitudeRate
) 
```





**Parameters:**


* `semimajorRate` The semimajor axis rate 
* `hRate` The rate of h = e sin(omega + Omega) 
* `kRate` The rate of k = e cos(omega + Omega) 
* `pRate` The rate of p = tan(i / 2) sin(Omega) 
* `qRate` The rate of q = tan(i / 2) cos(Omega) 
* `meanLongitudeRate` The mean longitude rate 




        

<hr>



### function get\_h\_rate 

_Get the rate of h = e sin(omega + Omega)._ 
```C++
inline const UnitlessPerTime & astrea::astro::MeanElementSetPartial::get_h_rate () const
```





**Returns:**

const UnitlessPerTime& dh/dt 





        

<hr>



### function get\_k\_rate 

_Get the rate of k = e cos(omega + Omega)._ 
```C++
inline const UnitlessPerTime & astrea::astro::MeanElementSetPartial::get_k_rate () const
```





**Returns:**

const UnitlessPerTime& dk/dt 





        

<hr>



### function get\_mean\_longitude\_rate 

_Get the mean longitude rate._ 
```C++
inline const AngularVelocity & astrea::astro::MeanElementSetPartial::get_mean_longitude_rate () const
```





**Returns:**

const AngularVelocity& d(lambda)/dt 





        

<hr>



### function get\_p\_rate 

_Get the rate of p = tan(i / 2) sin(Omega)._ 
```C++
inline const UnitlessPerTime & astrea::astro::MeanElementSetPartial::get_p_rate () const
```





**Returns:**

const UnitlessPerTime& dp/dt 





        

<hr>



### function get\_q\_rate 

_Get the rate of q = tan(i / 2) cos(Omega)._ 
```C++
inline const UnitlessPerTime & astrea::astro::MeanElementSetPartial::get_q_rate () const
```





**Returns:**

const UnitlessPerTime& dq/dt 





        

<hr>



### function get\_semimajor\_rate 

_Get the semimajor axis rate._ 
```C++
inline const Velocity & astrea::astro::MeanElementSetPartial::get_semimajor_rate () const
```





**Returns:**

const Velocity& da/dt 





        

<hr>



### function operator\* 

_Scale the rates._ 
```C++
MeanElementSetPartial astrea::astro::MeanElementSetPartial::operator* (
    const Unitless & scalar
) const
```





**Parameters:**


* `scalar` The scale factor 



**Returns:**

[**MeanElementSetPartial**](classastrea_1_1astro_1_1MeanElementSetPartial.md) The scaled rates 





        

<hr>



### function operator+ 

_Add another set of rates._ 
```C++
MeanElementSetPartial astrea::astro::MeanElementSetPartial::operator+ (
    const MeanElementSetPartial & other
) const
```





**Parameters:**


* `other` The rates to add 



**Returns:**

[**MeanElementSetPartial**](classastrea_1_1astro_1_1MeanElementSetPartial.md) The sum 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/MeanElementSet.hpp`

