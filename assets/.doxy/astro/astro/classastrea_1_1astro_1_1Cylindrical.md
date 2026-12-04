

# Class astrea::astro::Cylindrical

**template &lt;IsCelestialBody auto \_body\_&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**Cylindrical**](classastrea_1_1astro_1_1Cylindrical.md)



_Class representing a_ [_**Cylindrical**_](classastrea_1_1astro_1_1Cylindrical.md) _state vector in astrodynamics._[More...](#detailed-description)

* `#include <Cylindrical.hpp>`



Inherits the following classes: [astrea::astro::AngularElementsInterface](classastrea_1_1astro_1_1AngularElementsInterface.md)














## Public Types

| Type | Name |
| ---: | :--- |
| typedef [**Cylindrical**](classastrea_1_1astro_1_1Cylindrical.md#function-cylindrical)&lt; B &gt; | [**Self**](#typedef-self)  <br> |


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
|   | [**Cylindrical**](#function-cylindrical) () = default<br>_Default constructor for_ [_**Cylindrical**_](classastrea_1_1astro_1_1Cylindrical.md) _._ |
|  const Angle & | [**get\_azimuth**](#function-get_azimuth-12) () const<br>_Get the azimuth value of the_ [_**Cylindrical**_](classastrea_1_1astro_1_1Cylindrical.md) _state vector._ |
|  Angle & | [**get\_azimuth**](#function-get_azimuth-22) () <br>_Get the azimuth value of the_ [_**Cylindrical**_](classastrea_1_1astro_1_1Cylindrical.md) _state vector._ |
|  const Distance & | [**get\_elevation**](#function-get_elevation-12) () const<br>_Get the elevation value of the_ [_**Cylindrical**_](classastrea_1_1astro_1_1Cylindrical.md) _state vector._ |
|  Distance & | [**get\_elevation**](#function-get_elevation-22) () <br>_Get the elevation value of the_ [_**Cylindrical**_](classastrea_1_1astro_1_1Cylindrical.md) _state vector._ |
|  const Distance & | [**get\_range**](#function-get_range-12) () const<br>_Get the range value of the_ [_**Cylindrical**_](classastrea_1_1astro_1_1Cylindrical.md) _state vector._ |
|  Distance & | [**get\_range**](#function-get_range-22) () <br>_Get the range value of the_ [_**Cylindrical**_](classastrea_1_1astro_1_1Cylindrical.md) _state vector._ |
|  [**Cylindrical**](classastrea_1_1astro_1_1Cylindrical.md#function-cylindrical)&lt; \_body\_ &gt; & | [**operator=**](#function-operator) (const [**Cylindrical**](classastrea_1_1astro_1_1Cylindrical.md#function-cylindrical)&lt; \_body\_ &gt; & other) <br>_Copy assignment operator for the Derived\_T._  |
|  [**Cylindrical**](classastrea_1_1astro_1_1Cylindrical.md#function-cylindrical)&lt; \_body\_ &gt; & | [**operator=**](#function-operator_1) ([**Cylindrical**](classastrea_1_1astro_1_1Cylindrical.md#function-cylindrical)&lt; \_body\_ &gt; && other) noexcept<br>_Move assignment operator for the Derived\_T._  |
|  [**Cylindrical**](classastrea_1_1astro_1_1Cylindrical.md#function-cylindrical)&lt; \_body\_ &gt; & | [**operator=**](#function-operator_2) (const Derived\_U & other) <br>_Copy assignment operator for compatible Derived\_Ts._  |
|  [**Cylindrical**](classastrea_1_1astro_1_1Cylindrical.md#function-cylindrical)&lt; \_body\_ &gt; & | [**operator=**](#function-operator_3) (Derived\_U && other) noexcept<br>_Move assignment operator for compatible Derived\_Ts._  |
|  void | [**set\_azimuth**](#function-set_azimuth) (const Angle & azimuth) <br>_Set the azimuth value of the_ [_**Cylindrical**_](classastrea_1_1astro_1_1Cylindrical.md) _state vector._ |
|  void | [**set\_elevation**](#function-set_elevation) (const Distance & elevation) <br>_Set the elevation value of the_ [_**Cylindrical**_](classastrea_1_1astro_1_1Cylindrical.md) _state vector._ |
|  void | [**set\_range**](#function-set_range) (const Distance & range) <br>_Set the range value of the_ [_**Cylindrical**_](classastrea_1_1astro_1_1Cylindrical.md) _state vector._ |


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
|  std::tuple&lt; Distance, Angle, Distance &gt; | [**from\_body\_fixed**](#function-from_body_fixed) (const [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; frame &gt; & rFixed) <br>_Convert a body-fixed radius vector to cylindrical coordinates._  |
|  [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; frame &gt; | [**to\_body\_fixed**](#function-to_body_fixed) (const Distance & range, const Angle & azimuth, const Distance & elevation) <br>_Convert cylindrical coordinates to a body-fixed radius vector._  |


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


This class encapsulates the position and velocity of a vehicle in [**Cylindrical**](classastrea_1_1astro_1_1Cylindrical.md) coordinates.




**Template parameters:**


* `_body_` The celestial body NTTP that defines the reference frames. 




    
## Public Types Documentation




### typedef Self 

```C++
using astrea::astro::Cylindrical< _body_ >::Self =  Cylindrical<B>;
```




<hr>
## Public Functions Documentation




### function Cylindrical 

_Default constructor for_ [_**Cylindrical**_](classastrea_1_1astro_1_1Cylindrical.md) _._
```C++
astrea::astro::Cylindrical::Cylindrical () = default
```




<hr>



### function get\_azimuth [1/2]

_Get the azimuth value of the_ [_**Cylindrical**_](classastrea_1_1astro_1_1Cylindrical.md) _state vector._
```C++
inline const Angle & astrea::astro::Cylindrical::get_azimuth () const
```





**Returns:**

The azimuth angle. 





        

<hr>



### function get\_azimuth [2/2]

_Get the azimuth value of the_ [_**Cylindrical**_](classastrea_1_1astro_1_1Cylindrical.md) _state vector._
```C++
inline Angle & astrea::astro::Cylindrical::get_azimuth () 
```





**Returns:**

The azimuth angle. 





        

<hr>



### function get\_elevation [1/2]

_Get the elevation value of the_ [_**Cylindrical**_](classastrea_1_1astro_1_1Cylindrical.md) _state vector._
```C++
inline const Distance & astrea::astro::Cylindrical::get_elevation () const
```





**Returns:**

The elevation angle. 





        

<hr>



### function get\_elevation [2/2]

_Get the elevation value of the_ [_**Cylindrical**_](classastrea_1_1astro_1_1Cylindrical.md) _state vector._
```C++
inline Distance & astrea::astro::Cylindrical::get_elevation () 
```





**Returns:**

The elevation angle. 





        

<hr>



### function get\_range [1/2]

_Get the range value of the_ [_**Cylindrical**_](classastrea_1_1astro_1_1Cylindrical.md) _state vector._
```C++
inline const Distance & astrea::astro::Cylindrical::get_range () const
```





**Returns:**

The range distance. 





        

<hr>



### function get\_range [2/2]

_Get the range value of the_ [_**Cylindrical**_](classastrea_1_1astro_1_1Cylindrical.md) _state vector._
```C++
inline Distance & astrea::astro::Cylindrical::get_range () 
```





**Returns:**

The range distance. 





        

<hr>



### function operator= 

_Copy assignment operator for the Derived\_T._ 
```C++
inline Cylindrical < _body_ > & astrea::astro::Cylindrical::operator= (
    const Cylindrical < _body_ > & other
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
inline Cylindrical < _body_ > & astrea::astro::Cylindrical::operator= (
    Cylindrical < _body_ > && other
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
inline Cylindrical < _body_ > & astrea::astro::Cylindrical::operator= (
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
inline Cylindrical < _body_ > & astrea::astro::Cylindrical::operator= (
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



### function set\_azimuth 

_Set the azimuth value of the_ [_**Cylindrical**_](classastrea_1_1astro_1_1Cylindrical.md) _state vector._
```C++
inline void astrea::astro::Cylindrical::set_azimuth (
    const Angle & azimuth
) 
```





**Parameters:**


* `azimuth` The azimuth to set for the [**Cylindrical**](classastrea_1_1astro_1_1Cylindrical.md) state vector. 




        

<hr>



### function set\_elevation 

_Set the elevation value of the_ [_**Cylindrical**_](classastrea_1_1astro_1_1Cylindrical.md) _state vector._
```C++
inline void astrea::astro::Cylindrical::set_elevation (
    const Distance & elevation
) 
```





**Parameters:**


* `elevation` The elevation to set for the [**Cylindrical**](classastrea_1_1astro_1_1Cylindrical.md) state vector. 




        

<hr>



### function set\_range 

_Set the range value of the_ [_**Cylindrical**_](classastrea_1_1astro_1_1Cylindrical.md) _state vector._
```C++
inline void astrea::astro::Cylindrical::set_range (
    const Distance & range
) 
```





**Parameters:**


* `range` The range to set for the [**Cylindrical**](classastrea_1_1astro_1_1Cylindrical.md) state vector. 




        

<hr>
## Public Static Functions Documentation




### function from\_body\_fixed 

_Convert a body-fixed radius vector to cylindrical coordinates._ 
```C++
template<IsFrame auto frame>
static inline std::tuple< Distance, Angle, Distance > astrea::astro::Cylindrical::from_body_fixed (
    const RadiusVector < frame > & rFixed
) 
```





**Parameters:**


* `rFixed` The radius vector in the body-fixed frame. 



**Returns:**

The range, azimuth, and elevation as a tuple. 





        

<hr>



### function to\_body\_fixed 

_Convert cylindrical coordinates to a body-fixed radius vector._ 
```C++
template<IsFrame auto frame>
static inline RadiusVector < frame > astrea::astro::Cylindrical::to_body_fixed (
    const Distance & range,
    const Angle & azimuth,
    const Distance & elevation
) 
```





**Parameters:**


* `range` The range. 
* `azimuth` The azimuth in radians. 
* `elevation` The elevation. 



**Returns:**

The radius vector in the body-fixed frame. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/angular_elements/Cylindrical.hpp`

