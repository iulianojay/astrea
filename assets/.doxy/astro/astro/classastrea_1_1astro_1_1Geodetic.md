

# Class astrea::astro::Geodetic

**template &lt;IsCelestialBody auto \_body\_&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**Geodetic**](classastrea_1_1astro_1_1Geodetic.md)



_Class representing a_ [_**Geodetic**_](classastrea_1_1astro_1_1Geodetic.md) _state vector in astrodynamics._[More...](#detailed-description)

* `#include <Geodetic.hpp>`



Inherits the following classes: [astrea::astro::AngularElementsInterface](classastrea_1_1astro_1_1AngularElementsInterface.md)














## Public Types

| Type | Name |
| ---: | :--- |
| typedef [**Geodetic**](classastrea_1_1astro_1_1Geodetic.md#function-geodetic)&lt; B &gt; | [**Self**](#typedef-self)  <br> |


## Public Types inherited from astrea::astro::AngularElementsInterface

See [astrea::astro::AngularElementsInterface](classastrea_1_1astro_1_1AngularElementsInterface.md)

| Type | Name |
| ---: | :--- |
| typedef void | [**AngularElementsTag**](classastrea_1_1astro_1_1AngularElementsInterface.md#typedef-angularelementstag)  <br>_Tag type used by_ IsAngularElementsImpl _concept detection._ |
| typedef [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md)&lt; sizeof...(Elements\_T), 1, Elements\_T... &gt; | [**ArrayType**](classastrea_1_1astro_1_1AngularElementsInterface.md#typedef-arraytype)  <br>_The underlying array type representing the orbital elements._  |












## Public Static Attributes inherited from astrea::astro::AngularElementsInterface

See [astrea::astro::AngularElementsInterface](classastrea_1_1astro_1_1AngularElementsInterface.md)

| Type | Name |
| ---: | :--- |
|  auto | [**\_fixed\_frame\_**](classastrea_1_1astro_1_1AngularElementsInterface.md#variable-_fixed_frame_)   = `[**get\_body\_fixed\_frame**](namespaceastrea_1_1astro.md#function-get_body_fixed_frame)&lt;\_body\_&gt;()`<br>_Body-fixed rotating frame._  |
|  auto | [**\_icrf\_frame\_**](classastrea_1_1astro_1_1AngularElementsInterface.md#variable-_icrf_frame_)   = `make\_frame(\_body\_, [**axes::icrf**](structastrea_1_1astro_1_1axes_1_1icrf.md))`<br>_Inertial frame for the body._  |
|  auto | [**body**](classastrea_1_1astro_1_1AngularElementsInterface.md#variable-body)   = `\_body\_`<br>_The central body of this angular element set._  |


























## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**Geodetic**](#function-geodetic) () = default<br>_Default constructor for_ [_**Geodetic**_](classastrea_1_1astro_1_1Geodetic.md) _._ |
|  const Distance & | [**get\_altitude**](#function-get_altitude-12) () const<br>_Get the altitude of the_ [_**Geodetic**_](classastrea_1_1astro_1_1Geodetic.md) _state vector._ |
|  Distance & | [**get\_altitude**](#function-get_altitude-22) () <br>_Get the altitude of the_ [_**Geodetic**_](classastrea_1_1astro_1_1Geodetic.md) _state vector._ |
|  const Angle & | [**get\_latitude**](#function-get_latitude-12) () const<br>_Get the latitude of the_ [_**Geodetic**_](classastrea_1_1astro_1_1Geodetic.md) _state vector._ |
|  Angle & | [**get\_latitude**](#function-get_latitude-22) () <br>_Get the latitude of the_ [_**Geodetic**_](classastrea_1_1astro_1_1Geodetic.md) _state vector._ |
|  const Angle & | [**get\_longitude**](#function-get_longitude-12) () const<br>_Get the longitude of the_ [_**Geodetic**_](classastrea_1_1astro_1_1Geodetic.md) _state vector._ |
|  Angle & | [**get\_longitude**](#function-get_longitude-22) () <br>_Get the longitude of the_ [_**Geodetic**_](classastrea_1_1astro_1_1Geodetic.md) _state vector._ |
|  [**Geodetic**](classastrea_1_1astro_1_1Geodetic.md#function-geodetic)&lt; \_body\_ &gt; & | [**operator=**](#function-operator) (const [**Geodetic**](classastrea_1_1astro_1_1Geodetic.md#function-geodetic)&lt; \_body\_ &gt; & other) <br>_Copy assignment operator for the Derived\_T._  |
|  [**Geodetic**](classastrea_1_1astro_1_1Geodetic.md#function-geodetic)&lt; \_body\_ &gt; & | [**operator=**](#function-operator_1) ([**Geodetic**](classastrea_1_1astro_1_1Geodetic.md#function-geodetic)&lt; \_body\_ &gt; && other) noexcept<br>_Move assignment operator for the Derived\_T._  |
|  [**Geodetic**](classastrea_1_1astro_1_1Geodetic.md#function-geodetic)&lt; \_body\_ &gt; & | [**operator=**](#function-operator_2) (const Derived\_U & other) <br>_Copy assignment operator for compatible Derived\_Ts._  |
|  [**Geodetic**](classastrea_1_1astro_1_1Geodetic.md#function-geodetic)&lt; \_body\_ &gt; & | [**operator=**](#function-operator_3) (Derived\_U && other) noexcept<br>_Move assignment operator for compatible Derived\_Ts._  |
|  void | [**set\_altitude**](#function-set_altitude) (const Distance & altitude) <br>_Set the altitude of the_ [_**Geodetic**_](classastrea_1_1astro_1_1Geodetic.md) _state vector._ |
|  void | [**set\_latitude**](#function-set_latitude) (const Angle & latitude) <br>_Set the latitude of the_ [_**Geodetic**_](classastrea_1_1astro_1_1Geodetic.md) _state vector._ |
|  void | [**set\_longitude**](#function-set_longitude) (const Angle & longitude) <br>_Set the longitude of the_ [_**Geodetic**_](classastrea_1_1astro_1_1Geodetic.md) _state vector._ |
|   | [**~Geodetic**](#function-geodetic) () = default<br>_Default destructor for_ [_**Geodetic**_](classastrea_1_1astro_1_1Geodetic.md) _._ |


## Public Functions inherited from astrea::astro::AngularElementsInterface

See [astrea::astro::AngularElementsInterface](classastrea_1_1astro_1_1AngularElementsInterface.md)

| Type | Name |
| ---: | :--- |
|  constexpr | [**AngularElementsInterface**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-angularelementsinterface-17) () = default<br>_Default constructor for AngularElements._  |
|  constexpr | [**AngularElementsInterface**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-angularelementsinterface-27) (const Elements\_T &... elements) <br>_Constructor for AngularElements with specified elements._  |
|  constexpr | [**AngularElementsInterface**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-angularelementsinterface-37) (const [**ArrayType**](classastrea_1_1astro_1_1AngularElementsInterface.md#typedef-arraytype) & elements) <br>_Constructor for AngularElements with an existing array of elements._  |
|  constexpr | [**AngularElementsInterface**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-angularelementsinterface-47) ([**ArrayType**](classastrea_1_1astro_1_1AngularElementsInterface.md#typedef-arraytype) && elements) <br>_Constructor for AngularElements by moving an existing array of elements._  |
|   | [**AngularElementsInterface**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-angularelementsinterface-57) (const [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; \_frame\_ &gt; & r, const [**Date**](classastrea_1_1astro_1_1Date.md) & date) <br>_Constructor for Derived\_T from any inertial radius vector centred on the same body._  |
|   | [**AngularElementsInterface**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-angularelementsinterface-67) (const [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; [**\_fixed\_frame\_**](classastrea_1_1astro_1_1AngularElementsInterface.md#variable-_fixed_frame_) &gt; & r) <br>_Constructor for Derived\_T from a body-fixed radius vector._  |
|   | [**AngularElementsInterface**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-angularelementsinterface-77) (const T & elements, const [**Date**](classastrea_1_1astro_1_1Date.md) & date) <br>_Constructor for Derived\_T from orbital elements._  |
|  auto | [**dot**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-dot) (const Derived\_U & other) const<br>_Dot product between compatible Derived\_Ts._  |
|  auto | [**force\_to\_double\_vector**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-force_to_double_vector) () const<br>_Flatten the Derived\_T to a 1D vector of doubles._  |
|  auto | [**force\_to\_element\_array**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-force_to_element_array) () const<br>_Convert the Derived\_T to a raw_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |
|  [**ArrayType::TupleType**](structastrea_1_1astro_1_1ElementMatrix.md#typedef-tupletype) | [**force\_to\_tuple**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-force_to_tuple) () const<br>_Convert the Derived\_T to a raw tuple._  |
|  auto & | [**get**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-get-12) () <br>_Access an element of the array by its flat index._  |
|  const auto & | [**get**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-get-22) () const<br>_Access an element of the array by its flat index (const version)._  |
|  [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; [**\_fixed\_frame\_**](classastrea_1_1astro_1_1AngularElementsInterface.md#variable-_fixed_frame_) &gt; | [**get\_position**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-get_position-12) () const<br>_Converts the Derived\_T state to a body-fixed radius vector._  |
|  [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; [**\_icrf\_frame\_**](classastrea_1_1astro_1_1AngularElementsInterface.md#variable-_icrf_frame_) &gt; | [**get\_position**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-get_position-22) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) const<br>_Converts the Derived\_T state to an inertial radius vector._  |
|  Derived\_T | [**interpolate**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-interpolate) (const Time & thisTime, const Time & otherTime, const Derived\_T & other, const Time & targetTime) const<br>_Interpolates between two_ [_**AngularElementsInterface**_](classastrea_1_1astro_1_1AngularElementsInterface.md) _states at a given time._ |
|  Derived\_T | [**operator\***](classastrea_1_1astro_1_1AngularElementsInterface.md#function-operator) (const T & scalar) const<br>_Inequality comparison between equivalent Derived\_Ts._  |
|  auto | [**operator\***](classastrea_1_1astro_1_1AngularElementsInterface.md#function-operator_1) (const T & scalar) const<br> |
|  Derived\_T & | [**operator\*=**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-operator_2) (const T & scalar) <br>_Multiplication assignment by a scalar._  |
|  Derived\_T | [**operator+**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-operator_3) (const Derived\_U & other) const<br>_Addition between equivalent Derived\_Ts._  |
|  Derived\_T & | [**operator+=**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-operator_4) (const Derived\_U & other) <br>_Addition assignment between equivalent Derived\_Ts._  |
|  Derived\_T | [**operator-**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-operator-) () const<br>_Unary negation of the Derived\_T._  |
|  Derived\_T | [**operator-**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-operator-_1) (const Derived\_U & other) const<br>_Subtraction between equivalent Derived\_Ts._  |
|  Derived\_T & | [**operator-=**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-operator-_2) (const Derived\_U & other) <br>_Subtraction assignment between equivalent Derived\_Ts._  |
|  Derived\_T | [**operator/**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-operator_5) (const T & scalar) const<br>_Division by a scalar._  |
|  auto | [**operator/**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-operator_6) (const T & scalar) const<br> |
|  Derived\_T & | [**operator/=**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-operator_7) (const T & scalar) <br>_Division assignment by a scalar._  |
|  Derived\_T & | [**operator=**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-operator_8) (const Derived\_T & other) <br>_Copy assignment operator for the Derived\_T._  |
|  Derived\_T & | [**operator=**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-operator_9) (Derived\_T && other) noexcept<br>_Move assignment operator for the Derived\_T._  |
|  Derived\_T & | [**operator=**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-operator_10) (const Derived\_U & other) <br>_Copy assignment operator for compatible Derived\_Ts._  |
|  Derived\_T & | [**operator=**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-operator_11) (Derived\_U && other) noexcept<br>_Move assignment operator for compatible Derived\_Ts._  |
|  auto | [**transpose**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-transpose) () const<br>_Transpose of the Derived\_T._  |
| virtual constexpr | [**~AngularElementsInterface**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-angularelementsinterface) () = default<br>_Virtual destructor for AngularElements._  |


## Public Static Functions

| Type | Name |
| ---: | :--- |
|  std::tuple&lt; Angle, Angle, Distance &gt; | [**from\_body\_fixed**](#function-from_body_fixed) (const [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; frame &gt; & rBodyFixed) <br>_Convert a vector from ECEF (Earth-Centered Earth-Fixed) to LLA (Latitude, Longitude, Altitude) coordinates._  |
|  [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; frame &gt; | [**to\_body\_fixed**](#function-to_body_fixed) (const Angle & lat, const Angle & lon, const Distance & alt) <br>_Convert a vector from LLA (Latitude, Longitude, Altitude) to ECEF (Earth-Centered Earth-Fixed) coordinates._  |


## Public Static Functions inherited from astrea::astro::AngularElementsInterface

See [astrea::astro::AngularElementsInterface](classastrea_1_1astro_1_1AngularElementsInterface.md)

| Type | Name |
| ---: | :--- |
|  Derived\_T | [**from\_double\_vector**](classastrea_1_1astro_1_1AngularElementsInterface.md#function-from_double_vector) (const std::vector&lt; double &gt; & vec) <br>_Create a Derived\_T from a std::vector of doubles._  |












## Protected Attributes inherited from astrea::astro::AngularElementsInterface

See [astrea::astro::AngularElementsInterface](classastrea_1_1astro_1_1AngularElementsInterface.md)

| Type | Name |
| ---: | :--- |
|  [**ArrayType**](classastrea_1_1astro_1_1AngularElementsInterface.md#typedef-arraytype) | [**\_elements**](classastrea_1_1astro_1_1AngularElementsInterface.md#variable-_elements)  <br>_The underlying Derived\_T representing the orbital elements._  |






































## Detailed Description


This class encapsulates the latitude, longitude, and altitude of a position in geodetic coordinates relative to the surface of a celestial body.




**Template parameters:**


* `_body_` The celestial body NTTP that defines the reference ellipsoid and frames. 




    
## Public Types Documentation




### typedef Self 

```C++
using astrea::astro::Geodetic< _body_ >::Self =  Geodetic<B>;
```




<hr>
## Public Functions Documentation




### function Geodetic 

_Default constructor for_ [_**Geodetic**_](classastrea_1_1astro_1_1Geodetic.md) _._
```C++
astrea::astro::Geodetic::Geodetic () = default
```



Initializes the [**Geodetic**](classastrea_1_1astro_1_1Geodetic.md) state vector with zero values. 


        

<hr>



### function get\_altitude [1/2]

_Get the altitude of the_ [_**Geodetic**_](classastrea_1_1astro_1_1Geodetic.md) _state vector._
```C++
inline const Distance & astrea::astro::Geodetic::get_altitude () const
```





**Returns:**

const Distance& Reference to the altitude component of the [**Geodetic**](classastrea_1_1astro_1_1Geodetic.md) state vector. 





        

<hr>



### function get\_altitude [2/2]

_Get the altitude of the_ [_**Geodetic**_](classastrea_1_1astro_1_1Geodetic.md) _state vector._
```C++
inline Distance & astrea::astro::Geodetic::get_altitude () 
```





**Returns:**

const Distance& Reference to the altitude component of the [**Geodetic**](classastrea_1_1astro_1_1Geodetic.md) state vector. 





        

<hr>



### function get\_latitude [1/2]

_Get the latitude of the_ [_**Geodetic**_](classastrea_1_1astro_1_1Geodetic.md) _state vector._
```C++
inline const Angle & astrea::astro::Geodetic::get_latitude () const
```





**Returns:**

const Angle& Reference to the latitude component of the [**Geodetic**](classastrea_1_1astro_1_1Geodetic.md) state vector. 





        

<hr>



### function get\_latitude [2/2]

_Get the latitude of the_ [_**Geodetic**_](classastrea_1_1astro_1_1Geodetic.md) _state vector._
```C++
inline Angle & astrea::astro::Geodetic::get_latitude () 
```





**Returns:**

const Angle& Reference to the latitude component of the [**Geodetic**](classastrea_1_1astro_1_1Geodetic.md) state vector. 





        

<hr>



### function get\_longitude [1/2]

_Get the longitude of the_ [_**Geodetic**_](classastrea_1_1astro_1_1Geodetic.md) _state vector._
```C++
inline const Angle & astrea::astro::Geodetic::get_longitude () const
```





**Returns:**

const Angle& Reference to the longitude component of the [**Geodetic**](classastrea_1_1astro_1_1Geodetic.md) state vector. 





        

<hr>



### function get\_longitude [2/2]

_Get the longitude of the_ [_**Geodetic**_](classastrea_1_1astro_1_1Geodetic.md) _state vector._
```C++
inline Angle & astrea::astro::Geodetic::get_longitude () 
```





**Returns:**

const Angle& Reference to the longitude component of the [**Geodetic**](classastrea_1_1astro_1_1Geodetic.md) state vector. 





        

<hr>



### function operator= 

_Copy assignment operator for the Derived\_T._ 
```C++
inline Geodetic < _body_ > & astrea::astro::Geodetic::operator= (
    const Geodetic < _body_ > & other
) 
```





**Parameters:**


* `other` The Derived\_T to copy from. 



**Returns:**

A reference to the assigned Derived\_T. 





        

<hr>



### function operator= 

_Move assignment operator for the Derived\_T._ 
```C++
inline Geodetic < _body_ > & astrea::astro::Geodetic::operator= (
    Geodetic < _body_ > && other
) noexcept
```





**Parameters:**


* `other` The Derived\_T to move from. 



**Returns:**

A reference to the assigned Derived\_T. 





        

<hr>



### function operator= 

_Copy assignment operator for compatible Derived\_Ts._ 
```C++
inline Geodetic < _body_ > & astrea::astro::Geodetic::operator= (
    const Derived_U & other
) 
```





**Template parameters:**


* `elements_u` The types of the elements in the other Derived\_T. 



**Parameters:**


* `other` The Derived\_T to copy from. 



**Returns:**

A reference to the assigned Derived\_T. 





        

<hr>



### function operator= 

_Move assignment operator for compatible Derived\_Ts._ 
```C++
inline Geodetic < _body_ > & astrea::astro::Geodetic::operator= (
    Derived_U && other
) noexcept
```





**Template parameters:**


* `elements_u` The types of the elements in the other Derived\_T. 



**Parameters:**


* `other` The Derived\_T to move from. 



**Returns:**

A reference to the assigned Derived\_T. 





        

<hr>



### function set\_altitude 

_Set the altitude of the_ [_**Geodetic**_](classastrea_1_1astro_1_1Geodetic.md) _state vector._
```C++
inline void astrea::astro::Geodetic::set_altitude (
    const Distance & altitude
) 
```





**Parameters:**


* `altitude` The altitude to set for the [**Geodetic**](classastrea_1_1astro_1_1Geodetic.md) state vector. 




        

<hr>



### function set\_latitude 

_Set the latitude of the_ [_**Geodetic**_](classastrea_1_1astro_1_1Geodetic.md) _state vector._
```C++
inline void astrea::astro::Geodetic::set_latitude (
    const Angle & latitude
) 
```





**Parameters:**


* `latitude` The latitude to set for the [**Geodetic**](classastrea_1_1astro_1_1Geodetic.md) state vector. 




        

<hr>



### function set\_longitude 

_Set the longitude of the_ [_**Geodetic**_](classastrea_1_1astro_1_1Geodetic.md) _state vector._
```C++
inline void astrea::astro::Geodetic::set_longitude (
    const Angle & longitude
) 
```





**Parameters:**


* `longitude` The longitude to set for the [**Geodetic**](classastrea_1_1astro_1_1Geodetic.md) state vector. 




        

<hr>



### function ~Geodetic 

_Default destructor for_ [_**Geodetic**_](classastrea_1_1astro_1_1Geodetic.md) _._
```C++
astrea::astro::Geodetic::~Geodetic () = default
```




<hr>
## Public Static Functions Documentation




### function from\_body\_fixed 

_Convert a vector from ECEF (Earth-Centered Earth-Fixed) to LLA (Latitude, Longitude, Altitude) coordinates._ 
```C++
template<IsFrame auto frame>
static inline std::tuple< Angle, Angle, Distance > astrea::astro::Geodetic::from_body_fixed (
    const RadiusVector < frame > & rBodyFixed
) 
```





**Parameters:**


* `rEcef` The radius vector in ECEF coordinates. 
* `requatorial` The equatorial radius of the Earth. 
* `rPolar` The polar radius of the Earth. 



**Returns:**

The latitude, longitude, and altitude as a tuple. 





        

<hr>



### function to\_body\_fixed 

_Convert a vector from LLA (Latitude, Longitude, Altitude) to ECEF (Earth-Centered Earth-Fixed) coordinates._ 
```C++
template<IsFrame auto frame>
static inline RadiusVector < frame > astrea::astro::Geodetic::to_body_fixed (
    const Angle & lat,
    const Angle & lon,
    const Distance & alt
) 
```





**Parameters:**


* `lat` The latitude in radians. 
* `lon` The longitude in radians. 
* `alt` The altitude in meters. 
* `requatorial` The equatorial radius of the Earth. 
* `rPolar` The polar radius of the Earth. 



**Returns:**

The radius vector in ECEF coordinates. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/angular_elements/Geodetic.hpp`

