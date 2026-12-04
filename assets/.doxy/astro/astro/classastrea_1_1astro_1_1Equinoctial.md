

# Class astrea::astro::Equinoctial

**template &lt;IsFrame auto \_frame\_&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md)



_The_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _class represents the equinoctial orbital elements._[More...](#detailed-description)

* `#include <Equinoctial.hpp>`



Inherits the following classes: [astrea::astro::OrbitalElementsInterface](classastrea_1_1astro_1_1OrbitalElementsInterface.md)














## Public Types

| Type | Name |
| ---: | :--- |
| typedef [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md#function-equinoctial-15)&lt; F &gt; | [**Self**](#typedef-self)  <br> |


## Public Types inherited from astrea::astro::OrbitalElementsInterface

See [astrea::astro::OrbitalElementsInterface](classastrea_1_1astro_1_1OrbitalElementsInterface.md)

| Type | Name |
| ---: | :--- |
| typedef [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md)&lt; sizeof...(Elements\_T), 1, Elements\_T... &gt; | [**ArrayType**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#typedef-arraytype)  <br>_The underlying array type representing the orbital elements._  |
| typedef void | [**OrbitalElementsTag**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#typedef-orbitalelementstag)  <br>_Tag type used by_ IsOrbitalElementsImpl _concept detection._ |










## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  auto | [**frame**](#variable-frame)   = `\_frame\_`<br>_The reference frame of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._ |




























## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**Equinoctial**](#function-equinoctial-15) () = default<br>_Default constructor for_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _._ |
|   | [**Equinoctial**](#function-equinoctial-25) (const Equinoctial&lt; \_frame\_ &gt; & elements, const GravParam & mu) <br>_Constructs an_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _object from another_[_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _object._ |
|   | [**Equinoctial**](#function-equinoctial-35) (const [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md)&lt; \_frame\_ &gt; & elements, const GravParam & mu) <br>_Constructs an_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _object from_[_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _elements._ |
|   | [**Equinoctial**](#function-equinoctial-45) (const [**MeanEquinoctial**](classastrea_1_1astro_1_1MeanEquinoctial.md)&lt; \_frame\_, theory &gt; & elements, const GravParam & mu) <br>_Constructs osculating_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _elements from mean equinoctial elements._ |
|   | [**Equinoctial**](#function-equinoctial-55) (const [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md)&lt; \_frame\_ &gt; & elements, const GravParam & mu) <br>_Constructs an_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _object from_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _elements._ |
|  Unitless & | [**get\_f**](#function-get_f-12) () <br>_Get the f value of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._ |
|  const Unitless & | [**get\_f**](#function-get_f-22) () const<br>_Get the f value of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._ |
|  Unitless & | [**get\_g**](#function-get_g-12) () <br>_Get the g value of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._ |
|  const Unitless & | [**get\_g**](#function-get_g-22) () const<br>_Get the g value of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._ |
|  Unitless & | [**get\_h**](#function-get_h-12) () <br>_Get the h value of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._ |
|  const Unitless & | [**get\_h**](#function-get_h-22) () const<br>_Get the h value of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._ |
|  Unitless & | [**get\_k**](#function-get_k-12) () <br>_Get the k value of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._ |
|  const Unitless & | [**get\_k**](#function-get_k-22) () const<br>_Get the k value of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._ |
|  Distance & | [**get\_semilatus**](#function-get_semilatus-12) () <br>_Get the semilatus value of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._ |
|  const Distance & | [**get\_semilatus**](#function-get_semilatus-22) () const<br>_Get the semilatus value of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._ |
|  Angle & | [**get\_true\_longitude**](#function-get_true_longitude-12) () <br>_Get the true longitude value of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._ |
|  const Angle & | [**get\_true\_longitude**](#function-get_true_longitude-22) () const<br>_Get the true longitude value of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._ |
|  [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md#function-equinoctial-15)&lt; target\_frame &gt; | [**in\_frame**](#function-in_frame) (const [**Date**](classastrea_1_1astro_1_1Date.md) & epoch, const GravParam & mu) const<br>_Converts this_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state to an equivalent_[_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state in a different frame._ |
|  [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md#function-equinoctial-15)&lt; \_frame\_ &gt; & | [**operator=**](#function-operator) (const [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md#function-equinoctial-15)&lt; \_frame\_ &gt; & other) <br>_Copy assignment operator for the Derived\_T._  |
|  [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md#function-equinoctial-15)&lt; \_frame\_ &gt; & | [**operator=**](#function-operator_1) ([**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md#function-equinoctial-15)&lt; \_frame\_ &gt; && other) noexcept<br>_Move assignment operator for the Derived\_T._  |
|  [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md#function-equinoctial-15)&lt; \_frame\_ &gt; & | [**operator=**](#function-operator_2) (const Derived\_U & other) <br>_Copy assignment operator for compatible Derived\_Ts._  |
|  [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md#function-equinoctial-15)&lt; \_frame\_ &gt; & | [**operator=**](#function-operator_3) (Derived\_U && other) noexcept<br>_Move assignment operator for compatible Derived\_Ts._  |
|   | [**~Equinoctial**](#function-equinoctial) () = default<br>_Default destructor for_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _._ |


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




## Public Static Functions inherited from astrea::astro::OrbitalElementsInterface

See [astrea::astro::OrbitalElementsInterface](classastrea_1_1astro_1_1OrbitalElementsInterface.md)

| Type | Name |
| ---: | :--- |
|  Derived\_T | [**from\_double\_vector**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-from_double_vector) (const std::vector&lt; double &gt; & vec) <br>_Create a Derived\_T from a std::vector of doubles._  |












## Protected Attributes inherited from astrea::astro::OrbitalElementsInterface

See [astrea::astro::OrbitalElementsInterface](classastrea_1_1astro_1_1OrbitalElementsInterface.md)

| Type | Name |
| ---: | :--- |
|  [**ArrayType**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#typedef-arraytype) | [**\_elements**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#variable-_elements)  <br>_The underlying Derived\_T representing the orbital elements._  |






































## Detailed Description


The equinoctial elements are a set of orbital elements that are particularly useful for describing orbits in a way that avoids singularities, especially for near-circular orbits. They are defined in terms of the semilatus rectum and the components of the eccentricity vector. 


    
## Public Types Documentation




### typedef Self 

```C++
using astrea::astro::Equinoctial< _frame_ >::Self =  Equinoctial<F>;
```




<hr>
## Public Static Attributes Documentation




### variable frame 

_The reference frame of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._
```C++
auto astrea::astro::Equinoctial< _frame_ >::frame;
```




<hr>
## Public Functions Documentation




### function Equinoctial [1/5]

_Default constructor for_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _._
```C++
astrea::astro::Equinoctial::Equinoctial () = default
```




<hr>



### function Equinoctial [2/5]

_Constructs an_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _object from another_[_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _object._
```C++
inline astrea::astro::Equinoctial::Equinoctial (
    const Equinoctial< _frame_ > & elements,
    const GravParam & mu
) 
```





**Parameters:**


* `elements` The [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md) object to copy. 
* `sys` The astrodynamics system context for conversion. 




        

<hr>



### function Equinoctial [3/5]

_Constructs an_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _object from_[_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _elements._
```C++
astrea::astro::Equinoctial::Equinoctial (
    const Keplerian < _frame_ > & elements,
    const GravParam & mu
) 
```





**Parameters:**


* `elements` The [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) elements to convert. 
* `sys` The astrodynamics system context for conversion. 




        

<hr>



### function Equinoctial [4/5]

_Constructs osculating_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _elements from mean equinoctial elements._
```C++
template<MeanElementTheory theory>
astrea::astro::Equinoctial::Equinoctial (
    const MeanEquinoctial < _frame_, theory > & elements,
    const GravParam & mu
) 
```



Available for mean element theories with an osculating conversion. Include [**MeanEquinoctial.hpp**](MeanEquinoctial_8hpp.md) to use.




**Template parameters:**


* `theory` The mean element theory of the mean elements. 



**Parameters:**


* `elements` The mean elements to convert. 
* `mu` The gravitational parameter of the central body. 




        

<hr>



### function Equinoctial [5/5]

_Constructs an_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _object from_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _elements._
```C++
inline astrea::astro::Equinoctial::Equinoctial (
    const Cartesian < _frame_ > & elements,
    const GravParam & mu
) 
```





**Parameters:**


* `elements` The [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) elements to convert. 
* `sys` The astrodynamics system context for conversion. 




        

<hr>



### function get\_f [1/2]

_Get the f value of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._
```C++
inline Unitless & astrea::astro::Equinoctial::get_f () 
```





**Returns:**

const Unitless& Reference to the f component of the [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md) state vector. 





        

<hr>



### function get\_f [2/2]

_Get the f value of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._
```C++
inline const Unitless & astrea::astro::Equinoctial::get_f () const
```





**Returns:**

const Unitless& Reference to the f component of the [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md) state vector. 





        

<hr>



### function get\_g [1/2]

_Get the g value of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._
```C++
inline Unitless & astrea::astro::Equinoctial::get_g () 
```





**Returns:**

const Unitless& Reference to the g component of the [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md) state vector. 





        

<hr>



### function get\_g [2/2]

_Get the g value of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._
```C++
inline const Unitless & astrea::astro::Equinoctial::get_g () const
```





**Returns:**

const Unitless& Reference to the g component of the [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md) state vector. 





        

<hr>



### function get\_h [1/2]

_Get the h value of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._
```C++
inline Unitless & astrea::astro::Equinoctial::get_h () 
```





**Returns:**

const Unitless& Reference to the h component of the [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md) state vector. 





        

<hr>



### function get\_h [2/2]

_Get the h value of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._
```C++
inline const Unitless & astrea::astro::Equinoctial::get_h () const
```





**Returns:**

const Unitless& Reference to the h component of the [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md) state vector. 





        

<hr>



### function get\_k [1/2]

_Get the k value of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._
```C++
inline Unitless & astrea::astro::Equinoctial::get_k () 
```





**Returns:**

const Unitless& Reference to the k component of the [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md) state vector. 





        

<hr>



### function get\_k [2/2]

_Get the k value of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._
```C++
inline const Unitless & astrea::astro::Equinoctial::get_k () const
```





**Returns:**

const Unitless& Reference to the k component of the [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md) state vector. 





        

<hr>



### function get\_semilatus [1/2]

_Get the semilatus value of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._
```C++
inline Distance & astrea::astro::Equinoctial::get_semilatus () 
```





**Returns:**

const Distance& Reference to the semilatus component of the [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md) state vector. 





        

<hr>



### function get\_semilatus [2/2]

_Get the semilatus value of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._
```C++
inline const Distance & astrea::astro::Equinoctial::get_semilatus () const
```





**Returns:**

const Distance& Reference to the semilatus component of the [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md) state vector. 





        

<hr>



### function get\_true\_longitude [1/2]

_Get the true longitude value of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._
```C++
inline Angle & astrea::astro::Equinoctial::get_true_longitude () 
```





**Returns:**

const Angle& Reference to the true longitude component of the [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md) state vector. 





        

<hr>



### function get\_true\_longitude [2/2]

_Get the true longitude value of the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._
```C++
inline const Angle & astrea::astro::Equinoctial::get_true_longitude () const
```





**Returns:**

const Angle& Reference to the true longitude component of the [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md) state vector. 





        

<hr>



### function in\_frame 

_Converts this_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state to an equivalent_[_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state in a different frame._
```C++
template<IsFrame auto target_frame>
inline Equinoctial < target_frame > astrea::astro::Equinoctial::in_frame (
    const Date & epoch,
    const GravParam & mu
) const
```



Translates first to [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) elements in the current frame, then transforms to [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) elements in the target frame, and finally converts to [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md) elements in the target frame.




**Template parameters:**


* `target_frame` The target frame. 



**Parameters:**


* `epoch` The epoch at which to evaluate the frame transformation. 
* `mu` The gravitational parameter of the central body. 



**Returns:**

Equinoctial&lt;target\_frame&gt; This state expressed in the target frame. 





        

<hr>



### function operator= 

_Copy assignment operator for the Derived\_T._ 
```C++
inline Equinoctial < _frame_ > & astrea::astro::Equinoctial::operator= (
    const Equinoctial < _frame_ > & other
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
inline Equinoctial < _frame_ > & astrea::astro::Equinoctial::operator= (
    Equinoctial < _frame_ > && other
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
inline Equinoctial < _frame_ > & astrea::astro::Equinoctial::operator= (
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
inline Equinoctial < _frame_ > & astrea::astro::Equinoctial::operator= (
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



### function ~Equinoctial 

_Default destructor for_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _._
```C++
astrea::astro::Equinoctial::~Equinoctial () = default
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/orbital_elements/Equinoctial.hpp`

