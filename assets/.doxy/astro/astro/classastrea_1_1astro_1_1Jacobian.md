

# Class astrea::astro::Jacobian



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md)



_Wrapper class representing a_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _matrix._[More...](#detailed-description)

* `#include <Jacobian.hpp>`





































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**Jacobian**](#function-jacobian-14) () <br>_Default constructor initializing to_ [_**CartesianJacobian&lt;frames::primary&gt;**_](namespaceastrea_1_1astro.md#typedef-cartesianjacobian) _._ |
|   | [**Jacobian**](#function-jacobian-24) ([**CartesianJacobian**](namespaceastrea_1_1astro.md#typedef-cartesianjacobian)&lt; frame &gt; jacobian) <br>_Constructor initializing with_ [_**CartesianJacobian&lt;frame&gt;**_](namespaceastrea_1_1astro.md#typedef-cartesianjacobian) _._ |
|   | [**Jacobian**](#function-jacobian-34) ([**KeplerianJacobian**](namespaceastrea_1_1astro.md#typedef-keplerianjacobian)&lt; frame &gt; jacobian) <br>_Constructor initializing with_ [_**KeplerianJacobian&lt;frame&gt;**_](namespaceastrea_1_1astro.md#typedef-keplerianjacobian) _._ |
|   | [**Jacobian**](#function-jacobian-44) ([**EquinoctialJacobian**](namespaceastrea_1_1astro.md#typedef-equinoctialjacobian)&lt; frame &gt; jacobian) <br>_Constructor initializing with_ [_**EquinoctialJacobian&lt;frame&gt;**_](namespaceastrea_1_1astro.md#typedef-equinoctialjacobian) _._ |
|  const VariantType & | [**extract**](#function-extract-12) () const<br>_Extracts the underlying_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _as a variant._ |
|  VariantType & | [**extract**](#function-extract-22) () <br>_Extracts the underlying_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _as a variant._ |
|  std::vector&lt; double &gt; | [**force\_to\_double\_vector**](#function-force_to_double_vector) () const<br>_Converts the_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _to a vector of double values._ |
|  std::size\_t | [**index**](#function-index) () const<br>_Returns the index of the current_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _in the variant._ |
|  [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md#function-jacobian-14) | [**operator\***](#function-operator) (const Unitless & multiplier) const<br>_Multiplies the_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _by a scalar._ |
|  [**StateTransitionMatrixRate**](classastrea_1_1astro_1_1StateTransitionMatrixRate.md) | [**operator\***](#function-operator_1) (const [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md) & stm) const<br>_Multiplies the_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _by a_[_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _._ |
|  [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md#function-jacobian-14) & | [**operator\*=**](#function-operator_2) (const Unitless & multiplier) <br>_Multiplies the_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _by a scalar._ |
|  [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md#function-jacobian-14) | [**operator+**](#function-operator_3) (const [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md#function-jacobian-14) & other) const<br>_Adds two_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _objects._ |
|  [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md#function-jacobian-14) & | [**operator+=**](#function-operator_4) (const [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md#function-jacobian-14) & other) <br>_Adds another_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _object to the current one._ |
|  [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md#function-jacobian-14) | [**operator-**](#function-operator-) (const [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md#function-jacobian-14) & other) const<br>_Subtracts another_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _object from the current one._ |
|  [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md#function-jacobian-14) & | [**operator-=**](#function-operator-_1) (const [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md#function-jacobian-14) & other) <br>_Subtracts another_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _object from the current one._ |
|  [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md#function-jacobian-14) | [**operator/**](#function-operator_5) (const Unitless & divisor) const<br>_Divides the_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _by a scalar._ |
|  [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md#function-jacobian-14) & | [**operator/=**](#function-operator_6) (const Unitless & divisor) <br>_Divides the_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _by a scalar._ |
|  bool | [**operator==**](#function-operator_7) (const [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md#function-jacobian-14) & other) const<br>_Compares two_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _objects for equality._ |
|   | [**~Jacobian**](#function-jacobian) () = default<br>_Default destructor for_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _._ |


## Public Static Functions

| Type | Name |
| ---: | :--- |
|  std::size\_t | [**get\_set\_id**](#function-get_set_id) () <br>_Returns the set ID for a specific type of_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _._ |


























## Detailed Description


This class encapsulates a [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) matrix, which can be of different types ([**Cartesian**](classastrea_1_1astro_1_1Cartesian.md), [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md), [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md)) and can be defined in different frames. The underlying type is stored as a variant, allowing for flexible handling of different [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) types. 


    
## Public Functions Documentation




### function Jacobian [1/4]

_Default constructor initializing to_ [_**CartesianJacobian&lt;frames::primary&gt;**_](namespaceastrea_1_1astro.md#typedef-cartesianjacobian) _._
```C++
inline astrea::astro::Jacobian::Jacobian () 
```




<hr>



### function Jacobian [2/4]

_Constructor initializing with_ [_**CartesianJacobian&lt;frame&gt;**_](namespaceastrea_1_1astro.md#typedef-cartesianjacobian) _._
```C++
template<IsFrame auto frame>
inline astrea::astro::Jacobian::Jacobian (
    CartesianJacobian < frame > jacobian
) 
```





**Template parameters:**


* `frame` The frame in which the [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) matrix is defined. 



**Parameters:**


* `jacobian` The [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) matrix to initialize with. 




        

<hr>



### function Jacobian [3/4]

_Constructor initializing with_ [_**KeplerianJacobian&lt;frame&gt;**_](namespaceastrea_1_1astro.md#typedef-keplerianjacobian) _._
```C++
template<IsFrame auto frame>
inline astrea::astro::Jacobian::Jacobian (
    KeplerianJacobian < frame > jacobian
) 
```





**Template parameters:**


* `frame` The frame in which the [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) matrix is defined. 



**Parameters:**


* `jacobian` The [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) matrix to initialize with. 




        

<hr>



### function Jacobian [4/4]

_Constructor initializing with_ [_**EquinoctialJacobian&lt;frame&gt;**_](namespaceastrea_1_1astro.md#typedef-equinoctialjacobian) _._
```C++
template<IsFrame auto frame>
inline astrea::astro::Jacobian::Jacobian (
    EquinoctialJacobian < frame > jacobian
) 
```





**Template parameters:**


* `frame` The frame in which the [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) matrix is defined. 



**Parameters:**


* `jacobian` The [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) matrix to initialize with. 




        

<hr>



### function extract [1/2]

_Extracts the underlying_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _as a variant._
```C++
const VariantType & astrea::astro::Jacobian::extract () const
```





**Returns:**

const VariantType& Reference to the underlying [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) variant. 





        

<hr>



### function extract [2/2]

_Extracts the underlying_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _as a variant._
```C++
VariantType & astrea::astro::Jacobian::extract () 
```





**Returns:**

VariantType& Reference to the underlying [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) variant. 





        

<hr>



### function force\_to\_double\_vector 

_Converts the_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _to a vector of double values._
```C++
std::vector< double > astrea::astro::Jacobian::force_to_double_vector () const
```





**Returns:**

std::vector&lt;double&gt; Vector containing the [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) matrix as double values. 





        

<hr>



### function index 

_Returns the index of the current_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _in the variant._
```C++
inline std::size_t astrea::astro::Jacobian::index () const
```





**Returns:**

std::size\_t The index of the current [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) in the variant. 





        

<hr>



### function operator\* 

_Multiplies the_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _by a scalar._
```C++
Jacobian astrea::astro::Jacobian::operator* (
    const Unitless & multiplier
) const
```





**Parameters:**


* `multiplier` Scalar value to multiply with 



**Returns:**

Resultant [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) after multiplication. 





        

<hr>



### function operator\* 

_Multiplies the_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _by a_[_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _._
```C++
StateTransitionMatrixRate astrea::astro::Jacobian::operator* (
    const StateTransitionMatrix & stm
) const
```





**Parameters:**


* `stm` [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md) to multiply with 



**Returns:**

Resultant [**StateTransitionMatrixRate**](classastrea_1_1astro_1_1StateTransitionMatrixRate.md) after multiplication. 





        

<hr>



### function operator\*= 

_Multiplies the_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _by a scalar._
```C++
Jacobian & astrea::astro::Jacobian::operator*= (
    const Unitless & multiplier
) 
```





**Parameters:**


* `multiplier` Scalar value to multiply with 



**Returns:**

Reference to the current [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) object after multiplication. 





        

<hr>



### function operator+ 

_Adds two_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _objects._
```C++
Jacobian astrea::astro::Jacobian::operator+ (
    const Jacobian & other
) const
```





**Parameters:**


* `other` Another [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) object 



**Returns:**

Resultant [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) sum. 





        

<hr>



### function operator+= 

_Adds another_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _object to the current one._
```C++
Jacobian & astrea::astro::Jacobian::operator+= (
    const Jacobian & other
) 
```





**Parameters:**


* `other` Another [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) object 



**Returns:**

Reference to the current [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) object after addition. 





        

<hr>



### function operator- 

_Subtracts another_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _object from the current one._
```C++
Jacobian astrea::astro::Jacobian::operator- (
    const Jacobian & other
) const
```





**Parameters:**


* `other` Another [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) object 



**Returns:**

Resultant [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) difference. 





        

<hr>



### function operator-= 

_Subtracts another_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _object from the current one._
```C++
Jacobian & astrea::astro::Jacobian::operator-= (
    const Jacobian & other
) 
```





**Parameters:**


* `other` Another [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) object 



**Returns:**

Reference to the current [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) object after subtraction. 





        

<hr>



### function operator/ 

_Divides the_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _by a scalar._
```C++
Jacobian astrea::astro::Jacobian::operator/ (
    const Unitless & divisor
) const
```





**Parameters:**


* `divisor` Scalar value to divide with 



**Returns:**

Resultant [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) after division. 





        

<hr>



### function operator/= 

_Divides the_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _by a scalar._
```C++
Jacobian & astrea::astro::Jacobian::operator/= (
    const Unitless & divisor
) 
```





**Parameters:**


* `divisor` Scalar value to divide with 



**Returns:**

Reference to the current [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) object after division. 





        

<hr>



### function operator== 

_Compares two_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _objects for equality._
```C++
bool astrea::astro::Jacobian::operator== (
    const Jacobian & other
) const
```





**Parameters:**


* `other` Another [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) object to compare with. 



**Returns:**

true if the two [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) objects are equal 




**Returns:**

false if the two [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) objects are not equal 





        

<hr>



### function ~Jacobian 

_Default destructor for_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _._
```C++
astrea::astro::Jacobian::~Jacobian () = default
```




<hr>
## Public Static Functions Documentation




### function get\_set\_id 

_Returns the set ID for a specific type of_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _._
```C++
template<typename T>
static inline std::size_t astrea::astro::Jacobian::get_set_id () 
```





**Template parameters:**


* `T` The type of [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md). 



**Returns:**

std::size\_t The set ID for the specified type. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/dynamics/Jacobian.hpp`

