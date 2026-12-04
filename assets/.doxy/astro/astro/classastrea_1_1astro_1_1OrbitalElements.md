

# Class astrea::astro::OrbitalElements



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md)



_Class representing a set of orbital elements._ [More...](#detailed-description)

* `#include <OrbitalElements.hpp>`





































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**OrbitalElements**](#function-orbitalelements-14) () <br>_Default constructor initializing to_ [_**Cartesian&lt;frames::primary&gt;**_](classastrea_1_1astro_1_1Cartesian.md) _elements._ |
|   | [**OrbitalElements**](#function-orbitalelements-24) ([**Cartesian**](classastrea_1_1astro_1_1Cartesian.md)&lt; frame &gt; elements) <br>_Constructor initializing with_ [_**Cartesian&lt;frame&gt;**_](classastrea_1_1astro_1_1Cartesian.md) _elements._ |
|   | [**OrbitalElements**](#function-orbitalelements-34) ([**Keplerian**](classastrea_1_1astro_1_1Keplerian.md)&lt; frame &gt; elements) <br>_Constructor initializing with_ [_**Keplerian&lt;frame&gt;**_](classastrea_1_1astro_1_1Keplerian.md) _elements._ |
|   | [**OrbitalElements**](#function-orbitalelements-44) ([**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md)&lt; frame &gt; elements) <br>_Constructor initializing with_ [_**Equinoctial&lt;frame&gt;**_](classastrea_1_1astro_1_1Equinoctial.md) _elements._ |
|  [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md#function-orbitalelements-14) & | [**convert\_to\_set**](#function-convert_to_set-14) (const std::size\_t idx, const [**Date**](classastrea_1_1astro_1_1Date.md) & epoch, const GravParam & mu) <br>_Converts the current orbital elements to a specific type._  |
|  [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md#function-orbitalelements-14) | [**convert\_to\_set**](#function-convert_to_set-24) (const std::size\_t idx, const [**Date**](classastrea_1_1astro_1_1Date.md) & epoch, const GravParam & mu) const<br>_Converts the current orbital elements to a specific type._  |
|  [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md#function-orbitalelements-14) & | [**convert\_to\_set**](#function-convert_to_set-34) (const [**Date**](classastrea_1_1astro_1_1Date.md) & epoch, const GravParam & mu) <br>_Converts the current orbital elements to a specific type._  |
|  [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md#function-orbitalelements-14) | [**convert\_to\_set**](#function-convert_to_set-44) (const [**Date**](classastrea_1_1astro_1_1Date.md) & epoch, const GravParam & mu) const<br>_Converts the current orbital elements to a specific type._  |
|  const ElementVariant & | [**extract**](#function-extract-12) () const<br>_Extracts the underlying orbital elements as a variant._  |
|  ElementVariant & | [**extract**](#function-extract-22) () <br>_Extracts the underlying orbital elements as a variant._  |
|  std::vector&lt; double &gt; | [**force\_to\_double\_vector**](#function-force_to_double_vector) () const<br>_Converts the_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _to a vector of Unitless values._ |
|  T | [**in\_element\_set**](#function-in_element_set) (const [**Date**](classastrea_1_1astro_1_1Date.md) & epoch, const GravParam & mu) const<br>_Converts the current orbital elements to a specified orbital elements type._  |
|  std::size\_t | [**index**](#function-index) () const<br>_Returns the index of the current orbital elements in the variant._  |
|  [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md#function-orbitalelements-14) | [**interpolate**](#function-interpolate) (const Time & thisTime, const Time & otherTime, const [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md#function-orbitalelements-14) & other, const Time & targetTime) const<br>_Interpolates between two_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _at a given time._ |
|  [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md#function-orbitalelements-14) | [**operator\***](#function-operator) (const Unitless & multiplier) const<br>_Multiplies the_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _by a scalar._ |
|  [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md#function-orbitalelements-14) & | [**operator\*=**](#function-operator_1) (const Unitless & multiplier) <br>_Multiplies the_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _by a scalar._ |
|  [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md#function-orbitalelements-14) | [**operator+**](#function-operator_2) (const [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md#function-orbitalelements-14) & other) const<br>_Adds two_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _objects._ |
|  [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md#function-orbitalelements-14) & | [**operator+=**](#function-operator_3) (const [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md#function-orbitalelements-14) & other) <br>_Adds another_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _object to the current one._ |
|  [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md#function-orbitalelements-14) | [**operator-**](#function-operator-) (const [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md#function-orbitalelements-14) & other) const<br>_Subtracts another_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _object from the current one._ |
|  [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md#function-orbitalelements-14) & | [**operator-=**](#function-operator-_1) (const [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md#function-orbitalelements-14) & other) <br>_Subtracts another_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _object from the current one._ |
|  [**OrbitalElementPartials**](classastrea_1_1astro_1_1OrbitalElementPartials.md) | [**operator/**](#function-operator_4) (const Time & divisor) const<br>_Divides the_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _by a time._ |
|  [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md#function-orbitalelements-14) | [**operator/**](#function-operator_5) (const Unitless & divisor) const<br>_Divides the_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _by a scalar._ |
|  [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md#function-orbitalelements-14) & | [**operator/=**](#function-operator_6) (const Unitless & divisor) <br>_Divides the_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _by a scalar._ |
|  bool | [**operator==**](#function-operator_7) (const [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md#function-orbitalelements-14) & other) const<br>_Compares two_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _objects for equality._ |


## Public Static Functions

| Type | Name |
| ---: | :--- |
|  std::size\_t | [**get\_set\_id**](#function-get_set_id) () <br>_Returns the set ID for a specific type of orbital elements._  |


























## Detailed Description


This class encapsulates different types of orbital elements ([**Cartesian**](classastrea_1_1astro_1_1Cartesian.md), [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md), [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md)) and provides methods for conversion, interpolation, and mathematical operations. 


    
## Public Functions Documentation




### function OrbitalElements [1/4]

_Default constructor initializing to_ [_**Cartesian&lt;frames::primary&gt;**_](classastrea_1_1astro_1_1Cartesian.md) _elements._
```C++
inline astrea::astro::OrbitalElements::OrbitalElements () 
```




<hr>



### function OrbitalElements [2/4]

_Constructor initializing with_ [_**Cartesian&lt;frame&gt;**_](classastrea_1_1astro_1_1Cartesian.md) _elements._
```C++
template<IsFrame auto frame>
inline astrea::astro::OrbitalElements::OrbitalElements (
    Cartesian < frame > elements
) 
```





**Parameters:**


* `elements` The orbital elements to initialize with. 




        

<hr>



### function OrbitalElements [3/4]

_Constructor initializing with_ [_**Keplerian&lt;frame&gt;**_](classastrea_1_1astro_1_1Keplerian.md) _elements._
```C++
template<IsFrame auto frame>
inline astrea::astro::OrbitalElements::OrbitalElements (
    Keplerian < frame > elements
) 
```





**Parameters:**


* `elements` The orbital elements to initialize with. 




        

<hr>



### function OrbitalElements [4/4]

_Constructor initializing with_ [_**Equinoctial&lt;frame&gt;**_](classastrea_1_1astro_1_1Equinoctial.md) _elements._
```C++
template<IsFrame auto frame>
inline astrea::astro::OrbitalElements::OrbitalElements (
    Equinoctial < frame > elements
) 
```





**Parameters:**


* `elements` The orbital elements to initialize with. 




        

<hr>



### function convert\_to\_set [1/4]

_Converts the current orbital elements to a specific type._ 
```C++
OrbitalElements & astrea::astro::OrbitalElements::convert_to_set (
    const std::size_t idx,
    const Date & epoch,
    const GravParam & mu
) 
```





**Template parameters:**


* `index` The index of the orbital element type to convert to. 



**Parameters:**


* `epoch` The epoch to use for the conversion. 
* `mu` The gravitational parameter to use for the conversion. 



**Returns:**

[**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md)& Reference to the current orbital elements after conversion. 





        

<hr>



### function convert\_to\_set [2/4]

_Converts the current orbital elements to a specific type._ 
```C++
OrbitalElements astrea::astro::OrbitalElements::convert_to_set (
    const std::size_t idx,
    const Date & epoch,
    const GravParam & mu
) const
```





**Template parameters:**


* `index` The index of the orbital element type to convert to. 



**Parameters:**


* `epoch` The epoch to use for the conversion. 
* `mu` The gravitational parameter to use for the conversion. 



**Returns:**

[**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) Orbital elements after conversion. 





        

<hr>



### function convert\_to\_set [3/4]

_Converts the current orbital elements to a specific type._ 
```C++
template<IsOrbitalElements T>
inline OrbitalElements & astrea::astro::OrbitalElements::convert_to_set (
    const Date & epoch,
    const GravParam & mu
) 
```





**Template parameters:**


* `T` The type to convert to. 



**Parameters:**


* `epoch` The epoch to use for the conversion. 
* `mu` The gravitational parameter to use for the conversion. 



**Returns:**

A reference to the current orbital elements after conversion. 





        

<hr>



### function convert\_to\_set [4/4]

_Converts the current orbital elements to a specific type._ 
```C++
template<IsOrbitalElements T>
inline OrbitalElements astrea::astro::OrbitalElements::convert_to_set (
    const Date & epoch,
    const GravParam & mu
) const
```





**Template parameters:**


* `T` The type to convert to. 



**Parameters:**


* `epoch` The epoch to use for the conversion. 
* `mu` The gravitational parameter to use for the conversion. 



**Returns:**

The converted orbital elements. 





        

<hr>



### function extract [1/2]

_Extracts the underlying orbital elements as a variant._ 
```C++
const ElementVariant & astrea::astro::OrbitalElements::extract () const
```





**Returns:**

const ElementVariant& Reference to the underlying orbital elements variant. 





        

<hr>



### function extract [2/2]

_Extracts the underlying orbital elements as a variant._ 
```C++
ElementVariant & astrea::astro::OrbitalElements::extract () 
```





**Returns:**

ElementVariant& Reference to the underlying orbital elements variant. 





        

<hr>



### function force\_to\_double\_vector 

_Converts the_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _to a vector of Unitless values._
```C++
std::vector< double > astrea::astro::OrbitalElements::force_to_double_vector () const
```





**Returns:**

std::vector&lt;Unitless&gt; Vector containing the orbital elements as unitless values. 





        

<hr>



### function in\_element\_set 

_Converts the current orbital elements to a specified orbital elements type._ 
```C++
template<IsOrbitalElements T>
inline T astrea::astro::OrbitalElements::in_element_set (
    const Date & epoch,
    const GravParam & mu
) const
```



Will convert frames if the target type is in a different frame than the current type.




**Parameters:**


* `mu` The gravitational parameter to use for the conversion. 
* `epoch` The epoch to use for the conversion. 



**Returns:**

The converted orbital elements. 





        

<hr>



### function index 

_Returns the index of the current orbital elements in the variant._ 
```C++
inline std::size_t astrea::astro::OrbitalElements::index () const
```





**Returns:**

std::size\_t The index of the current orbital elements in the variant. 





        

<hr>



### function interpolate 

_Interpolates between two_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _at a given time._
```C++
OrbitalElements astrea::astro::OrbitalElements::interpolate (
    const Time & thisTime,
    const Time & otherTime,
    const OrbitalElements & other,
    const Time & targetTime
) const
```





**Parameters:**


* `thisTime` Time of the current state 
* `otherTime` Time of the other state 
* `other` Another [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) object to interpolate with 
* `targetTime` The target time for interpolation 



**Returns:**

Interpolated [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) at the target time. 





        

<hr>



### function operator\* 

_Multiplies the_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _by a scalar._
```C++
OrbitalElements astrea::astro::OrbitalElements::operator* (
    const Unitless & multiplier
) const
```





**Parameters:**


* `multiplier` Scalar value to multiply with 



**Returns:**

Resultant [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) after multiplication. 





        

<hr>



### function operator\*= 

_Multiplies the_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _by a scalar._
```C++
OrbitalElements & astrea::astro::OrbitalElements::operator*= (
    const Unitless & multiplier
) 
```





**Parameters:**


* `multiplier` Scalar value to multiply with 



**Returns:**

Reference to the current [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) object after multiplication. 





        

<hr>



### function operator+ 

_Adds two_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _objects._
```C++
OrbitalElements astrea::astro::OrbitalElements::operator+ (
    const OrbitalElements & other
) const
```





**Parameters:**


* `other` Another [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) object 



**Returns:**

Resultant [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) sum. 





        

<hr>



### function operator+= 

_Adds another_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _object to the current one._
```C++
OrbitalElements & astrea::astro::OrbitalElements::operator+= (
    const OrbitalElements & other
) 
```





**Parameters:**


* `other` Another [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) object 



**Returns:**

Reference to the current [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) object after addition. 





        

<hr>



### function operator- 

_Subtracts another_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _object from the current one._
```C++
OrbitalElements astrea::astro::OrbitalElements::operator- (
    const OrbitalElements & other
) const
```





**Parameters:**


* `other` Another [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) object 



**Returns:**

Resultant [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) difference. 





        

<hr>



### function operator-= 

_Subtracts another_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _object from the current one._
```C++
OrbitalElements & astrea::astro::OrbitalElements::operator-= (
    const OrbitalElements & other
) 
```





**Parameters:**


* `other` Another [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) object 



**Returns:**

Reference to the current [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) object after subtraction. 





        

<hr>



### function operator/ 

_Divides the_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _by a time._
```C++
OrbitalElementPartials astrea::astro::OrbitalElements::operator/ (
    const Time & divisor
) const
```





**Parameters:**


* `divisor` Time value to divide by 



**Returns:**

Resultant [**OrbitalElementPartials**](classastrea_1_1astro_1_1OrbitalElementPartials.md) after division. 





        

<hr>



### function operator/ 

_Divides the_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _by a scalar._
```C++
OrbitalElements astrea::astro::OrbitalElements::operator/ (
    const Unitless & divisor
) const
```





**Parameters:**


* `divisor` Scalar value to divide with 



**Returns:**

Resultant [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) after division. 





        

<hr>



### function operator/= 

_Divides the_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _by a scalar._
```C++
OrbitalElements & astrea::astro::OrbitalElements::operator/= (
    const Unitless & divisor
) 
```





**Parameters:**


* `divisor` Scalar value to divide with 



**Returns:**

Reference to the current [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) object after division. 





        

<hr>



### function operator== 

_Compares two_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _objects for equality._
```C++
bool astrea::astro::OrbitalElements::operator== (
    const OrbitalElements & other
) const
```





**Parameters:**


* `other` Another [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) object to compare with. 



**Returns:**

true if the two [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) objects are equal 




**Returns:**

false if the two [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) objects are not equal 





        

<hr>
## Public Static Functions Documentation




### function get\_set\_id 

_Returns the set ID for a specific type of orbital elements._ 
```C++
template<typename T>
static inline std::size_t astrea::astro::OrbitalElements::get_set_id () 
```





**Template parameters:**


* `T` The type of orbital elements. 



**Returns:**

std::size\_t The set ID for the specified type. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/orbital_elements/OrbitalElements.hpp`

