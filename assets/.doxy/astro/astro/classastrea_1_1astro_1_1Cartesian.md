

# Class astrea::astro::Cartesian

**template &lt;IsFrame auto \_frame\_&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md)



_Class representing a_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector in astrodynamics._[More...](#detailed-description)

* `#include <Cartesian.hpp>`



Inherits the following classes: [astrea::astro::OrbitalElementsInterface](classastrea_1_1astro_1_1OrbitalElementsInterface.md)














## Public Types

| Type | Name |
| ---: | :--- |
| typedef [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md#function-cartesian-16)&lt; F &gt; | [**Self**](#typedef-self)  <br> |


## Public Types inherited from astrea::astro::OrbitalElementsInterface

See [astrea::astro::OrbitalElementsInterface](classastrea_1_1astro_1_1OrbitalElementsInterface.md)

| Type | Name |
| ---: | :--- |
| typedef [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md)&lt; sizeof...(Elements\_T), 1, Elements\_T... &gt; | [**ArrayType**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#typedef-arraytype)  <br>_The underlying array type representing the orbital elements._  |
| typedef void | [**OrbitalElementsTag**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#typedef-orbitalelementstag)  <br>_Tag type used by_ IsOrbitalElementsImpl _concept detection._ |










## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  auto | [**frame**](#variable-frame)   = `\_frame\_`<br>_The reference frame of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._ |




























## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**Cartesian**](#function-cartesian-16) () = default<br>_Default constructor for_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _._ |
|   | [**Cartesian**](#function-cartesian-26) (const [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; \_frame\_ &gt; & r, const [**VelocityVector**](namespaceastrea_1_1astro.md#typedef-velocityvector)&lt; \_frame\_ &gt; & v) <br>_Constructor for_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _with position and velocity vectors._ |
|   | [**Cartesian**](#function-cartesian-36) (const Cartesian & elements, const GravParam & mu) <br>_Constructor for_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _from another_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _object._ |
|   | [**Cartesian**](#function-cartesian-46) (const [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md)&lt; \_frame\_ &gt; & elements, const GravParam & mu) <br>_Constructor for_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _from_[_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _elements._ |
|   | [**Cartesian**](#function-cartesian-56) (const [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md)&lt; \_frame\_ &gt; & elements, const GravParam & mu) <br>_Constructor for_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _from_[_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _elements._ |
|   | [**Cartesian**](#function-cartesian-66) (const [**OsculatingDsstCoordinates**](classastrea_1_1astro_1_1OsculatingDsstCoordinates.md)&lt; \_frame\_ &gt; & coordinates, const GravParam & mu) <br>_Constructor for_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _from osculating DSST equinoctial coordinates._ |
|  [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; \_frame\_ &gt; | [**get\_position**](#function-get_position) () const<br>_Converts the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector to a_[_**RadiusVector**_](namespaceastrea_1_1astro.md#typedef-radiusvector) _&lt;__frame_ _&gt;._ |
|  [**VelocityVector**](namespaceastrea_1_1astro.md#typedef-velocityvector)&lt; \_frame\_ &gt; | [**get\_velocity**](#function-get_velocity) () const<br>_Converts the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector to a_[_**VelocityVector**_](namespaceastrea_1_1astro.md#typedef-velocityvector) _&lt;__frame_ _&gt;._ |
|  Velocity & | [**get\_vx**](#function-get_vx-12) () <br>_Get the vx value of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._ |
|  const Velocity & | [**get\_vx**](#function-get_vx-22) () const<br>_Get the vx value of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._ |
|  Velocity & | [**get\_vy**](#function-get_vy-12) () <br>_Get the vy value of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._ |
|  const Velocity & | [**get\_vy**](#function-get_vy-22) () const<br>_Get the vy value of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._ |
|  Velocity & | [**get\_vz**](#function-get_vz-12) () <br>_Get the vz value of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._ |
|  const Velocity & | [**get\_vz**](#function-get_vz-22) () const<br>_Get the vz value of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._ |
|  Distance & | [**get\_x**](#function-get_x-12) () <br>_Get the x value of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._ |
|  const Distance & | [**get\_x**](#function-get_x-22) () const<br>_Get the x value of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._ |
|  Distance & | [**get\_y**](#function-get_y-12) () <br>_Get the y value of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._ |
|  const Distance & | [**get\_y**](#function-get_y-22) () const<br>_Get the y value of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._ |
|  Distance & | [**get\_z**](#function-get_z-12) () <br>_Get the z value of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._ |
|  const Distance & | [**get\_z**](#function-get_z-22) () const<br>_Get the z value of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._ |
|  [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md#function-cartesian-16)&lt; target\_frame &gt; | [**in\_frame**](#function-in_frame) (const [**Date**](classastrea_1_1astro_1_1Date.md) & epoch, const GravParam & mu={}) const<br>_Converts this_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state to an equivalent_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state in a different frame._ |
|  [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md#function-cartesian-16)&lt; \_frame\_ &gt; | [**operator\***](#function-operator) (const T & scalar) const<br>_Inequality comparison between equivalent Derived\_Ts._  |
|  [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md#function-cartesian-16)&lt; \_frame\_ &gt; & | [**operator\*=**](#function-operator_1) (const T & scalar) <br>_Multiplication assignment by a scalar._  |
|  [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md#function-cartesian-16) | [**operator+**](#function-operator_2) (const [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; \_frame\_ &gt; & r) const<br>_Adds a_ [_**RadiusVector**_](namespaceastrea_1_1astro.md#typedef-radiusvector) _to the_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._ |
|  [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md#function-cartesian-16) | [**operator+**](#function-operator_3) (const [**VelocityVector**](namespaceastrea_1_1astro.md#typedef-velocityvector)&lt; \_frame\_ &gt; & v) const<br>_Adds a_ [_**VelocityVector**_](namespaceastrea_1_1astro.md#typedef-velocityvector) _to the_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._ |
|  [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md#function-cartesian-16)&lt; \_frame\_ &gt; | [**operator+**](#function-operator_4) (const Derived\_U & other) const<br>_Addition between equivalent Derived\_Ts._  |
|  [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md#function-cartesian-16) & | [**operator+=**](#function-operator_5) (const [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; \_frame\_ &gt; & r) <br>_Adds a_ [_**RadiusVector**_](namespaceastrea_1_1astro.md#typedef-radiusvector) _to the current_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._ |
|  [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md#function-cartesian-16) & | [**operator+=**](#function-operator_6) (const [**VelocityVector**](namespaceastrea_1_1astro.md#typedef-velocityvector)&lt; \_frame\_ &gt; & v) <br>_Adds a_ [_**VelocityVector**_](namespaceastrea_1_1astro.md#typedef-velocityvector) _to the current_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._ |
|  [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md#function-cartesian-16)&lt; \_frame\_ &gt; & | [**operator+=**](#function-operator_7) (const Derived\_U & other) <br>_Addition assignment between equivalent Derived\_Ts._  |
|  [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md#function-cartesian-16) | [**operator-**](#function-operator-) (const [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; \_frame\_ &gt; & r) const<br>_Subtracts a_ [_**RadiusVector**_](namespaceastrea_1_1astro.md#typedef-radiusvector) _from the_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._ |
|  [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md#function-cartesian-16) | [**operator-**](#function-operator-_1) (const [**VelocityVector**](namespaceastrea_1_1astro.md#typedef-velocityvector)&lt; \_frame\_ &gt; & v) const<br>_Subtracts a_ [_**VelocityVector**_](namespaceastrea_1_1astro.md#typedef-velocityvector) _from the_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._ |
|  [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md#function-cartesian-16)&lt; \_frame\_ &gt; | [**operator-**](#function-operator-_2) () const<br>_Unary negation of the Derived\_T._  |
|  [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md#function-cartesian-16)&lt; \_frame\_ &gt; | [**operator-**](#function-operator-_3) (const Derived\_U & other) const<br>_Subtraction between equivalent Derived\_Ts._  |
|  [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md#function-cartesian-16) & | [**operator-=**](#function-operator-_4) (const [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; \_frame\_ &gt; & r) <br>_Subtracts a_ [_**RadiusVector**_](namespaceastrea_1_1astro.md#typedef-radiusvector) _from the current_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._ |
|  [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md#function-cartesian-16) & | [**operator-=**](#function-operator-_5) (const [**VelocityVector**](namespaceastrea_1_1astro.md#typedef-velocityvector)&lt; \_frame\_ &gt; & v) <br>_Subtracts a_ [_**VelocityVector**_](namespaceastrea_1_1astro.md#typedef-velocityvector) _from the current_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._ |
|  [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md#function-cartesian-16)&lt; \_frame\_ &gt; & | [**operator-=**](#function-operator-_6) (const Derived\_U & other) <br>_Subtraction assignment between equivalent Derived\_Ts._  |
|  [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md#function-cartesian-16)&lt; \_frame\_ &gt; | [**operator/**](#function-operator_8) (const T & scalar) const<br>_Division by a scalar._  |
|  [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md#function-cartesian-16)&lt; \_frame\_ &gt; & | [**operator/=**](#function-operator_9) (const T & scalar) <br>_Division assignment by a scalar._  |
|  [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md#function-cartesian-16)&lt; \_frame\_ &gt; & | [**operator=**](#function-operator_10) (const [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md#function-cartesian-16)&lt; \_frame\_ &gt; & other) <br>_Copy assignment operator for the Derived\_T._  |
|  [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md#function-cartesian-16)&lt; \_frame\_ &gt; & | [**operator=**](#function-operator_11) ([**Cartesian**](classastrea_1_1astro_1_1Cartesian.md#function-cartesian-16)&lt; \_frame\_ &gt; && other) noexcept<br>_Move assignment operator for the Derived\_T._  |
|  [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md#function-cartesian-16)&lt; \_frame\_ &gt; & | [**operator=**](#function-operator_12) (const Derived\_U & other) <br>_Copy assignment operator for compatible Derived\_Ts._  |
|  [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md#function-cartesian-16)&lt; \_frame\_ &gt; & | [**operator=**](#function-operator_13) (Derived\_U && other) noexcept<br>_Move assignment operator for compatible Derived\_Ts._  |
|   | [**~Cartesian**](#function-cartesian) () = default<br>_Default destructor for_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _._ |


## Public Functions inherited from astrea::astro::OrbitalElementsInterface

See [astrea::astro::OrbitalElementsInterface](classastrea_1_1astro_1_1OrbitalElementsInterface.md)

| Type | Name |
| ---: | :--- |
|  constexpr | [**OrbitalElementsInterface**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-orbitalelementsinterface-14) () = default<br>_Default constructor for_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _._ |
|  constexpr | [**OrbitalElementsInterface**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-orbitalelementsinterface-24) (const Elements\_T &... elements) <br>_Constructor for_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _with specified elements._ |
|  constexpr | [**OrbitalElementsInterface**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-orbitalelementsinterface-34) (const [**ArrayType**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#typedef-arraytype) & elements) <br>_Constructor for_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _with an existing array of elements._ |
|  constexpr | [**OrbitalElementsInterface**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-orbitalelementsinterface-44) ([**ArrayType**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#typedef-arraytype) && elements) <br>_Constructor for_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _by moving an existing array of elements._ |
|  auto | [**dot**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-dot) (const Derived\_U & other) const<br>_Dot product between compatible Derived\_Ts._  |
|  auto | [**force\_to\_double\_vector**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-force_to_double_vector) () const<br>_Flatten the Derived\_T to a 1D vector of doubles._  |
|  auto | [**force\_to\_element\_array**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-force_to_element_array) () const<br>_Convert the Derived\_T to a raw_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |
|  [**ArrayType::TupleType**](structastrea_1_1astro_1_1ElementMatrix.md#typedef-tupletype) | [**force\_to\_tuple**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-force_to_tuple) () const<br>_Convert the Derived\_T to a raw tuple._  |
|  auto & | [**get**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-get-12) () <br>_Access an element of the array by its flat index._  |
|  const auto & | [**get**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-get-22) () const<br>_Access an element of the array by its flat index (const version)._  |
|  Derived\_T | [**interpolate**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-interpolate) (const Time & thisTime, const Time & otherTime, const Derived\_T & other, const Time & targetTime) const<br>_Interpolates between two_ [_**OrbitalElementsInterface**_](classastrea_1_1astro_1_1OrbitalElementsInterface.md) _states at a given time._ |
|  Derived\_T | [**operator\***](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator) (const T & scalar) const<br>_Inequality comparison between equivalent Derived\_Ts._  |
|  auto | [**operator\***](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator_1) (const T & scalar) const<br> |
|  Derived\_T & | [**operator\*=**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator_2) (const T & scalar) <br>_Multiplication assignment by a scalar._  |
|  Derived\_T | [**operator+**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator_3) (const Derived\_U & other) const<br>_Addition between equivalent Derived\_Ts._  |
|  Derived\_T & | [**operator+=**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator_4) (const Derived\_U & other) <br>_Addition assignment between equivalent Derived\_Ts._  |
|  Derived\_T | [**operator-**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator-) () const<br>_Unary negation of the Derived\_T._  |
|  Derived\_T | [**operator-**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator-_1) (const Derived\_U & other) const<br>_Subtraction between equivalent Derived\_Ts._  |
|  Derived\_T & | [**operator-=**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator-_2) (const Derived\_U & other) <br>_Subtraction assignment between equivalent Derived\_Ts._  |
|  Derived\_T | [**operator/**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator_5) (const T & scalar) const<br>_Division by a scalar._  |
|  auto | [**operator/**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator_6) (const T & scalar) const<br> |
|  Derived\_T & | [**operator/=**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator_7) (const T & scalar) <br>_Division assignment by a scalar._  |
|  Derived\_T & | [**operator=**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator_8) (const Derived\_T & other) <br>_Copy assignment operator for the Derived\_T._  |
|  Derived\_T & | [**operator=**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator_9) (Derived\_T && other) noexcept<br>_Move assignment operator for the Derived\_T._  |
|  Derived\_T & | [**operator=**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator_10) (const Derived\_U & other) <br>_Copy assignment operator for compatible Derived\_Ts._  |
|  Derived\_T & | [**operator=**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator_11) (Derived\_U && other) noexcept<br>_Move assignment operator for compatible Derived\_Ts._  |
|  auto | [**transpose**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-transpose) () const<br>_Transpose of the Derived\_T._  |
| virtual constexpr | [**~OrbitalElementsInterface**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-orbitalelementsinterface) () = default<br>_Virtual destructor for_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _._ |
















## Protected Attributes inherited from astrea::astro::OrbitalElementsInterface

See [astrea::astro::OrbitalElementsInterface](classastrea_1_1astro_1_1OrbitalElementsInterface.md)

| Type | Name |
| ---: | :--- |
|  [**ArrayType**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#typedef-arraytype) | [**\_elements**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#variable-_elements)  <br>_The underlying Derived\_T representing the orbital elements._  |






































## Detailed Description


This class encapsulates the position and velocity of a vehicle in [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) coordinates. 


    
## Public Types Documentation




### typedef Self 

```C++
using astrea::astro::Cartesian< _frame_ >::Self =  Cartesian<F>;
```




<hr>
## Public Static Attributes Documentation




### variable frame 

_The reference frame of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._
```C++
auto astrea::astro::Cartesian< _frame_ >::frame;
```




<hr>
## Public Functions Documentation




### function Cartesian [1/6]

_Default constructor for_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _._
```C++
astrea::astro::Cartesian::Cartesian () = default
```



Initializes the [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) state vector with zero values. 


        

<hr>



### function Cartesian [2/6]

_Constructor for_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _with position and velocity vectors._
```C++
inline astrea::astro::Cartesian::Cartesian (
    const RadiusVector < _frame_ > & r,
    const VelocityVector < _frame_ > & v
) 
```





**Parameters:**


* `r` Radius vector (position) 
* `v` Velocity vector 




        

<hr>



### function Cartesian [3/6]

_Constructor for_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _from another_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _object._
```C++
inline astrea::astro::Cartesian::Cartesian (
    const Cartesian & elements,
    const GravParam & mu
) 
```





**Parameters:**


* `elements` Another [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) object 
* `sys` Astrodynamics system containing celestial body data 




        

<hr>



### function Cartesian [4/6]

_Constructor for_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _from_[_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _elements._
```C++
astrea::astro::Cartesian::Cartesian (
    const Keplerian < _frame_ > & elements,
    const GravParam & mu
) 
```





**Parameters:**


* `elements` [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) elements 
* `sys` Astrodynamics system containing celestial body data 




        

<hr>



### function Cartesian [5/6]

_Constructor for_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _from_[_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _elements._
```C++
astrea::astro::Cartesian::Cartesian (
    const Equinoctial < _frame_ > & elements,
    const GravParam & mu
) 
```





**Parameters:**


* `elements` [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md) elements 
* `sys` Astrodynamics system containing celestial body data 




        

<hr>



### function Cartesian [6/6]

_Constructor for_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _from osculating DSST equinoctial coordinates._
```C++
astrea::astro::Cartesian::Cartesian (
    const OsculatingDsstCoordinates < _frame_ > & coordinates,
    const GravParam & mu
) 
```



Kepler's equation is solved in the eccentric longitude. Defined with [**OsculatingDsstCoordinates**](classastrea_1_1astro_1_1OsculatingDsstCoordinates.md); include [**OsculatingDsstCoordinates.hpp**](OsculatingDsstCoordinates_8hpp.md) to use it.




**Parameters:**


* `coordinates` Osculating DSST equinoctial coordinates 
* `mu` Gravitational parameter of the central body 




        

<hr>



### function get\_position 

_Converts the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector to a_[_**RadiusVector**_](namespaceastrea_1_1astro.md#typedef-radiusvector) _&lt;__frame_ _&gt;._
```C++
inline RadiusVector < _frame_ > astrea::astro::Cartesian::get_position () const
```





**Returns:**

[**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt;_frame_&gt; The position vector in [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) coordinates. 





        

<hr>



### function get\_velocity 

_Converts the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector to a_[_**VelocityVector**_](namespaceastrea_1_1astro.md#typedef-velocityvector) _&lt;__frame_ _&gt;._
```C++
inline VelocityVector < _frame_ > astrea::astro::Cartesian::get_velocity () const
```





**Returns:**

[**VelocityVector**](namespaceastrea_1_1astro.md#typedef-velocityvector)&lt;_frame_&gt; The velocity vector in [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) coordinates. 





        

<hr>



### function get\_vx [1/2]

_Get the vx value of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._
```C++
inline Velocity & astrea::astro::Cartesian::get_vx () 
```





**Returns:**

const Velocity& Reference to the vx component of the [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) state vector. 





        

<hr>



### function get\_vx [2/2]

_Get the vx value of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._
```C++
inline const Velocity & astrea::astro::Cartesian::get_vx () const
```





**Returns:**

const Velocity& Reference to the vx component of the [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) state vector. 





        

<hr>



### function get\_vy [1/2]

_Get the vy value of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._
```C++
inline Velocity & astrea::astro::Cartesian::get_vy () 
```





**Returns:**

Velocity& Reference to the vy component of the [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) state vector. 





        

<hr>



### function get\_vy [2/2]

_Get the vy value of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._
```C++
inline const Velocity & astrea::astro::Cartesian::get_vy () const
```





**Returns:**

const Velocity& Reference to the vy component of the [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) state vector. 





        

<hr>



### function get\_vz [1/2]

_Get the vz value of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._
```C++
inline Velocity & astrea::astro::Cartesian::get_vz () 
```





**Returns:**

Velocity& Reference to the vz component of the [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) state vector. 





        

<hr>



### function get\_vz [2/2]

_Get the vz value of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._
```C++
inline const Velocity & astrea::astro::Cartesian::get_vz () const
```





**Returns:**

const Velocity& Reference to the vz component of the [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) state vector. 





        

<hr>



### function get\_x [1/2]

_Get the x value of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._
```C++
inline Distance & astrea::astro::Cartesian::get_x () 
```





**Returns:**

Distance& Reference to the x component of the [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) state vector. 





        

<hr>



### function get\_x [2/2]

_Get the x value of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._
```C++
inline const Distance & astrea::astro::Cartesian::get_x () const
```





**Returns:**

const Distance& Reference to the x component of the [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) state vector. 





        

<hr>



### function get\_y [1/2]

_Get the y value of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._
```C++
inline Distance & astrea::astro::Cartesian::get_y () 
```





**Returns:**

Distance& Reference to the y component of the [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) state vector. 





        

<hr>



### function get\_y [2/2]

_Get the y value of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._
```C++
inline const Distance & astrea::astro::Cartesian::get_y () const
```





**Returns:**

const Distance& Reference to the y component of the [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) state vector. 





        

<hr>



### function get\_z [1/2]

_Get the z value of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._
```C++
inline Distance & astrea::astro::Cartesian::get_z () 
```





**Returns:**

Distance& Reference to the z component of the [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) state vector. 





        

<hr>



### function get\_z [2/2]

_Get the z value of the_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._
```C++
inline const Distance & astrea::astro::Cartesian::get_z () const
```





**Returns:**

const Distance& Reference to the z component of the [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) state vector. 





        

<hr>



### function in\_frame 

_Converts this_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state to an equivalent_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state in a different frame._
```C++
template<IsFrame auto target_frame>
inline Cartesian < target_frame > astrea::astro::Cartesian::in_frame (
    const Date & epoch,
    const GravParam & mu={}
) const
```



Uses proper physical frame transformation (translation and rotation) via in\_frame on each component vector. The gravitational parameter is accepted but not used; it exists so that [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) shares a uniform in\_frame(epoch, mu) signature with [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) and [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md).




**Template parameters:**


* `target_frame` The target frame. 



**Parameters:**


* `epoch` The epoch at which to evaluate the frame transformation. 
* `mu` The gravitational parameter of the central body (not used in this function). 



**Returns:**

Cartesian&lt;target\_frame&gt; This state expressed in the target frame. 





        

<hr>



### function operator\* 

_Inequality comparison between equivalent Derived\_Ts._ 
```C++
inline Cartesian < _frame_ > astrea::astro::Cartesian::operator* (
    const T & scalar
) const
```





**Template parameters:**


* `elements_u` The types of the elements in the other array. 



**Parameters:**


* `other` The other Derived\_T to compare. 



**Returns:**

True if any corresponding elements are not equal, false otherwise. 





        

<hr>



### function operator\*= 

_Multiplication assignment by a scalar._ 
```C++
inline Cartesian < _frame_ > & astrea::astro::Cartesian::operator*= (
    const T & scalar
) 
```





**Template parameters:**


* `T` The type of the scalar. 



**Parameters:**


* `scalar` The scalar to multiply by. 



**Returns:**

A reference to the modified Derived\_T after multiplication. 





        

<hr>



### function operator+ 

_Adds a_ [_**RadiusVector**_](namespaceastrea_1_1astro.md#typedef-radiusvector) _to the_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._
```C++
Cartesian astrea::astro::Cartesian::operator+ (
    const RadiusVector < _frame_ > & r
) const
```





**Parameters:**


* `r` Radius vector to add 



**Returns:**

Resultant [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) sum. 





        

<hr>



### function operator+ 

_Adds a_ [_**VelocityVector**_](namespaceastrea_1_1astro.md#typedef-velocityvector) _to the_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._
```C++
Cartesian astrea::astro::Cartesian::operator+ (
    const VelocityVector < _frame_ > & v
) const
```





**Parameters:**


* `v` Velocity vector to add 



**Returns:**

Resultant [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) sum. 





        

<hr>



### function operator+ 

_Addition between equivalent Derived\_Ts._ 
```C++
inline Cartesian < _frame_ > astrea::astro::Cartesian::operator+ (
    const Derived_U & other
) const
```





**Template parameters:**


* `elements_u` The types of the elements in the other array. 



**Parameters:**


* `other` The other Derived\_T to add. 



**Returns:**

A new Derived\_T representing the sum of the two arrays. 





        

<hr>



### function operator+= 

_Adds a_ [_**RadiusVector**_](namespaceastrea_1_1astro.md#typedef-radiusvector) _to the current_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._
```C++
Cartesian & astrea::astro::Cartesian::operator+= (
    const RadiusVector < _frame_ > & r
) 
```





**Parameters:**


* `r` Radius vector to add 



**Returns:**

Reference to the current [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) object after addition. 





        

<hr>



### function operator+= 

_Adds a_ [_**VelocityVector**_](namespaceastrea_1_1astro.md#typedef-velocityvector) _to the current_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._
```C++
Cartesian & astrea::astro::Cartesian::operator+= (
    const VelocityVector < _frame_ > & v
) 
```





**Parameters:**


* `v` Velocity vector to add 



**Returns:**

Reference to the current [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) object after addition. 





        

<hr>



### function operator+= 

_Addition assignment between equivalent Derived\_Ts._ 
```C++
inline Cartesian < _frame_ > & astrea::astro::Cartesian::operator+= (
    const Derived_U & other
) 
```





**Template parameters:**


* `elements_u` The types of the elements in the other array. 



**Parameters:**


* `other` The other Derived\_T to add. 



**Returns:**

A reference to the modified Derived\_T after addition. 





        

<hr>



### function operator- 

_Subtracts a_ [_**RadiusVector**_](namespaceastrea_1_1astro.md#typedef-radiusvector) _from the_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._
```C++
Cartesian astrea::astro::Cartesian::operator- (
    const RadiusVector < _frame_ > & r
) const
```





**Parameters:**


* `r` Radius vector to subtract 



**Returns:**

Resultant [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) difference. 





        

<hr>



### function operator- 

_Subtracts a_ [_**VelocityVector**_](namespaceastrea_1_1astro.md#typedef-velocityvector) _from the_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._
```C++
Cartesian astrea::astro::Cartesian::operator- (
    const VelocityVector < _frame_ > & v
) const
```





**Parameters:**


* `v` Velocity vector to subtract 



**Returns:**

Resultant [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) difference. 





        

<hr>



### function operator- 

_Unary negation of the Derived\_T._ 
```C++
inline Cartesian < _frame_ > astrea::astro::Cartesian::operator- () const
```





**Returns:**

A new Derived\_T with all elements negated. 





        

<hr>



### function operator- 

_Subtraction between equivalent Derived\_Ts._ 
```C++
inline Cartesian < _frame_ > astrea::astro::Cartesian::operator- (
    const Derived_U & other
) const
```





**Template parameters:**


* `elements_u` The types of the elements in the other array. 



**Parameters:**


* `other` The other Derived\_T to subtract. 



**Returns:**

A new Derived\_T representing the difference of the two arrays. 





        

<hr>



### function operator-= 

_Subtracts a_ [_**RadiusVector**_](namespaceastrea_1_1astro.md#typedef-radiusvector) _from the current_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._
```C++
Cartesian & astrea::astro::Cartesian::operator-= (
    const RadiusVector < _frame_ > & r
) 
```





**Parameters:**


* `r` Radius vector to subtract 



**Returns:**

Reference to the current [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) object after subtraction. 





        

<hr>



### function operator-= 

_Subtracts a_ [_**VelocityVector**_](namespaceastrea_1_1astro.md#typedef-velocityvector) _from the current_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._
```C++
Cartesian & astrea::astro::Cartesian::operator-= (
    const VelocityVector < _frame_ > & v
) 
```





**Parameters:**


* `v` Velocity vector to subtract 



**Returns:**

Reference to the current [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) object after subtraction. 





        

<hr>



### function operator-= 

_Subtraction assignment between equivalent Derived\_Ts._ 
```C++
inline Cartesian < _frame_ > & astrea::astro::Cartesian::operator-= (
    const Derived_U & other
) 
```





**Template parameters:**


* `elements_u` The types of the elements in the other array. 



**Parameters:**


* `other` The other Derived\_T to subtract. 



**Returns:**

A reference to the modified Derived\_T after subtraction. 





        

<hr>



### function operator/ 

_Division by a scalar._ 
```C++
inline Cartesian < _frame_ > astrea::astro::Cartesian::operator/ (
    const T & scalar
) const
```





**Template parameters:**


* `T` The type of the scalar. 



**Parameters:**


* `scalar` The scalar to divide by. 



**Returns:**

A new Derived\_T representing the result of the division. 





        

<hr>



### function operator/= 

_Division assignment by a scalar._ 
```C++
inline Cartesian < _frame_ > & astrea::astro::Cartesian::operator/= (
    const T & scalar
) 
```





**Template parameters:**


* `T` The type of the scalar. 



**Parameters:**


* `scalar` The scalar to divide by. 



**Returns:**

A reference to the modified Derived\_T after division. 





        

<hr>



### function operator= 

_Copy assignment operator for the Derived\_T._ 
```C++
inline Cartesian < _frame_ > & astrea::astro::Cartesian::operator= (
    const Cartesian < _frame_ > & other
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
inline Cartesian < _frame_ > & astrea::astro::Cartesian::operator= (
    Cartesian < _frame_ > && other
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
inline Cartesian < _frame_ > & astrea::astro::Cartesian::operator= (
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
inline Cartesian < _frame_ > & astrea::astro::Cartesian::operator= (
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



### function ~Cartesian 

_Default destructor for_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _._
```C++
astrea::astro::Cartesian::~Cartesian () = default
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/orbital_elements/Cartesian.hpp`

