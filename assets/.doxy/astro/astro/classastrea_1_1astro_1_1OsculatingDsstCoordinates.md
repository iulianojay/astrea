

# Class astrea::astro::OsculatingDsstCoordinates

**template &lt;IsFrame auto \_frame\_&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**OsculatingDsstCoordinates**](classastrea_1_1astro_1_1OsculatingDsstCoordinates.md)



_An osculating state in the direct DSST equinoctial coordinates, in a given frame._ [More...](#detailed-description)

* `#include <OsculatingDsstCoordinates.hpp>`























## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  auto | [**frame**](#variable-frame)   = `\_frame\_`<br>_The reference frame of the coordinates._  |














## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**OsculatingDsstCoordinates**](#function-osculatingdsstcoordinates-12) (const Distance & semimajor, const Unitless & h, const Unitless & k, const Unitless & p, const Unitless & q, const Angle & meanLongitude) <br>_Construct the coordinates from their values._  |
|   | [**OsculatingDsstCoordinates**](#function-osculatingdsstcoordinates-22) (const [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md)&lt; \_frame\_ &gt; & cartesian, const GravParam & mu) <br>_Write a_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state in DSST equinoctial coordinates._ |
|  const Unitless & | [**get\_h**](#function-get_h) () const<br>_Get h = e sin(omega + Omega)._  |
|  const Unitless & | [**get\_k**](#function-get_k) () const<br>_Get k = e cos(omega + Omega)._  |
|  const Angle & | [**get\_mean\_longitude**](#function-get_mean_longitude) () const<br>_Get the mean longitude lambda = Omega + omega + M._  |
|  const Unitless & | [**get\_p**](#function-get_p) () const<br>_Get p = tan(i/2) sin(Omega)._  |
|  const Unitless & | [**get\_q**](#function-get_q) () const<br>_Get q = tan(i/2) cos(Omega)._  |
|  const Distance & | [**get\_semimajor**](#function-get_semimajor) () const<br>_Get the semimajor axis._  |




























## Detailed Description


These are coordinates of an instantaneous position and velocity, not mean elements: converting them to and from a [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) state is exact. h = e sin(omega + Omega), k = e cos(omega + Omega), p = tan(i/2) sin(Omega), q = tan(i/2) cos(Omega) and lambda = Omega + omega + M, so they are nonsingular for circular and equatorial (prograde) orbits. Averaging works in these coordinates: first-order averaged dynamics evaluate the forces on the osculating state whose coordinates equal the mean elements. Convert back with Cartesian&lt;frame&gt;(coordinates, mu).




**Template parameters:**


* `_frame_` The reference frame of the coordinates 




    
## Public Static Attributes Documentation




### variable frame 

_The reference frame of the coordinates._ 
```C++
auto astrea::astro::OsculatingDsstCoordinates< _frame_ >::frame;
```




<hr>
## Public Functions Documentation




### function OsculatingDsstCoordinates [1/2]

_Construct the coordinates from their values._ 
```C++
inline astrea::astro::OsculatingDsstCoordinates::OsculatingDsstCoordinates (
    const Distance & semimajor,
    const Unitless & h,
    const Unitless & k,
    const Unitless & p,
    const Unitless & q,
    const Angle & meanLongitude
) 
```





**Parameters:**


* `semimajor` The semimajor axis 
* `h` e sin(omega + Omega) 
* `k` e cos(omega + Omega) 
* `p` tan(i/2) sin(Omega) 
* `q` tan(i/2) cos(Omega) 
* `meanLongitude` Omega + omega + M 




        

<hr>



### function OsculatingDsstCoordinates [2/2]

_Write a_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state in DSST equinoctial coordinates._
```C++
astrea::astro::OsculatingDsstCoordinates::OsculatingDsstCoordinates (
    const Cartesian < _frame_ > & cartesian,
    const GravParam & mu
) 
```



The mean longitude is wrapped to [0, 2 pi).




**Parameters:**


* `cartesian` The [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) state 
* `mu` The gravitational parameter of the central body 



**Exception:**


* `std::invalid_argument` For retrograde equatorial orbits, where the direct coordinates are singular 




        

<hr>



### function get\_h 

_Get h = e sin(omega + Omega)._ 
```C++
inline const Unitless & astrea::astro::OsculatingDsstCoordinates::get_h () const
```





**Returns:**

const Unitless& h 





        

<hr>



### function get\_k 

_Get k = e cos(omega + Omega)._ 
```C++
inline const Unitless & astrea::astro::OsculatingDsstCoordinates::get_k () const
```





**Returns:**

const Unitless& k 





        

<hr>



### function get\_mean\_longitude 

_Get the mean longitude lambda = Omega + omega + M._ 
```C++
inline const Angle & astrea::astro::OsculatingDsstCoordinates::get_mean_longitude () const
```





**Returns:**

const Angle& The mean longitude 





        

<hr>



### function get\_p 

_Get p = tan(i/2) sin(Omega)._ 
```C++
inline const Unitless & astrea::astro::OsculatingDsstCoordinates::get_p () const
```





**Returns:**

const Unitless& p 





        

<hr>



### function get\_q 

_Get q = tan(i/2) cos(Omega)._ 
```C++
inline const Unitless & astrea::astro::OsculatingDsstCoordinates::get_q () const
```





**Returns:**

const Unitless& q 





        

<hr>



### function get\_semimajor 

_Get the semimajor axis._ 
```C++
inline const Distance & astrea::astro::OsculatingDsstCoordinates::get_semimajor () const
```





**Returns:**

const Distance& The semimajor axis 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/orbital_elements/OsculatingDsstCoordinates.hpp`

