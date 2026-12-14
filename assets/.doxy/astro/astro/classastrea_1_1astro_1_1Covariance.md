

# Class astrea::astro::Covariance



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**Covariance**](classastrea_1_1astro_1_1Covariance.md)



_Wrapper class representing a covariance matrix for orbital elements._ [More...](#detailed-description)

* `#include <Covariance.hpp>`





































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**Covariance**](#function-covariance-14) () <br>_Default constructor initializing to_ [_**CartesianCovariance&lt;frames::primary&gt;**_](namespaceastrea_1_1astro.md#typedef-cartesiancovariance) _._ |
|   | [**Covariance**](#function-covariance-24) ([**CartesianCovariance**](namespaceastrea_1_1astro.md#typedef-cartesiancovariance)&lt; frame &gt; covariance) <br>_Constructor initializing with_ [_**CartesianCovariance&lt;frame&gt;**_](namespaceastrea_1_1astro.md#typedef-cartesiancovariance) _._ |
|   | [**Covariance**](#function-covariance-34) ([**KeplerianCovariance**](namespaceastrea_1_1astro.md#typedef-kepleriancovariance)&lt; frame &gt; covariance) <br>_Constructor initializing with_ [_**KeplerianCovariance&lt;frame&gt;**_](namespaceastrea_1_1astro.md#typedef-kepleriancovariance) _._ |
|   | [**Covariance**](#function-covariance-44) ([**EquinoctialCovariance**](namespaceastrea_1_1astro.md#typedef-equinoctialcovariance)&lt; frame &gt; covariance) <br>_Constructor initializing with_ [_**EquinoctialCovariance&lt;frame&gt;**_](namespaceastrea_1_1astro.md#typedef-equinoctialcovariance) _._ |
|  const VariantType & | [**extract**](#function-extract-12) () const<br>_Extracts the underlying covariance matrix as a variant._  |
|  VariantType & | [**extract**](#function-extract-22) () <br>_Extracts the underlying covariance matrix as a variant._  |
|  std::vector&lt; double &gt; | [**force\_to\_double\_vector**](#function-force_to_double_vector) () const<br>_Converts the_ [_**Covariance**_](classastrea_1_1astro_1_1Covariance.md) _to a vector of double values._ |
|  std::size\_t | [**index**](#function-index) () const<br>_Returns the index of the current covariance matrix in the variant._  |
|  [**Covariance**](classastrea_1_1astro_1_1Covariance.md#function-covariance-14) | [**operator\***](#function-operator) (const Unitless & multiplier) const<br>_Multiplies the_ [_**Covariance**_](classastrea_1_1astro_1_1Covariance.md) _by a scalar._ |
|  [**Covariance**](classastrea_1_1astro_1_1Covariance.md#function-covariance-14) & | [**operator\*=**](#function-operator_1) (const Unitless & multiplier) <br>_Multiplies the_ [_**Covariance**_](classastrea_1_1astro_1_1Covariance.md) _by a scalar._ |
|  [**Covariance**](classastrea_1_1astro_1_1Covariance.md#function-covariance-14) | [**operator+**](#function-operator_2) (const [**Covariance**](classastrea_1_1astro_1_1Covariance.md#function-covariance-14) & other) const<br>_Adds two_ [_**Covariance**_](classastrea_1_1astro_1_1Covariance.md) _objects._ |
|  [**Covariance**](classastrea_1_1astro_1_1Covariance.md#function-covariance-14) & | [**operator+=**](#function-operator_3) (const [**Covariance**](classastrea_1_1astro_1_1Covariance.md#function-covariance-14) & other) <br>_Adds another_ [_**Covariance**_](classastrea_1_1astro_1_1Covariance.md) _object to the current one._ |
|  [**Covariance**](classastrea_1_1astro_1_1Covariance.md#function-covariance-14) | [**operator-**](#function-operator-) (const [**Covariance**](classastrea_1_1astro_1_1Covariance.md#function-covariance-14) & other) const<br>_Subtracts another_ [_**Covariance**_](classastrea_1_1astro_1_1Covariance.md) _object from the current one._ |
|  [**Covariance**](classastrea_1_1astro_1_1Covariance.md#function-covariance-14) & | [**operator-=**](#function-operator-_1) (const [**Covariance**](classastrea_1_1astro_1_1Covariance.md#function-covariance-14) & other) <br>_Subtracts another_ [_**Covariance**_](classastrea_1_1astro_1_1Covariance.md) _object from the current one._ |
|  [**Covariance**](classastrea_1_1astro_1_1Covariance.md#function-covariance-14) | [**operator/**](#function-operator_4) (const Unitless & divisor) const<br>_Divides the_ [_**Covariance**_](classastrea_1_1astro_1_1Covariance.md) _by a scalar._ |
|  [**Covariance**](classastrea_1_1astro_1_1Covariance.md#function-covariance-14) & | [**operator/=**](#function-operator_5) (const Unitless & divisor) <br>_Divides the_ [_**Covariance**_](classastrea_1_1astro_1_1Covariance.md) _by a scalar._ |
|  bool | [**operator==**](#function-operator_6) (const [**Covariance**](classastrea_1_1astro_1_1Covariance.md#function-covariance-14) & other) const<br>_Compares two_ [_**Covariance**_](classastrea_1_1astro_1_1Covariance.md) _objects for equality._ |
|   | [**~Covariance**](#function-covariance) () = default<br>_Default destructor for_ [_**Covariance**_](classastrea_1_1astro_1_1Covariance.md) _._ |


## Public Static Functions

| Type | Name |
| ---: | :--- |
|  std::size\_t | [**get\_set\_id**](#function-get_set_id) () <br>_Returns the set ID for a specific type of covariance matrix._  |


























## Detailed Description


This class encapsulates the covariance matrix associated with orbital elements, allowing for operations such as addition, subtraction, and scaling by a scalar. 


    
## Public Functions Documentation




### function Covariance [1/4]

_Default constructor initializing to_ [_**CartesianCovariance&lt;frames::primary&gt;**_](namespaceastrea_1_1astro.md#typedef-cartesiancovariance) _._
```C++
inline astrea::astro::Covariance::Covariance () 
```




<hr>



### function Covariance [2/4]

_Constructor initializing with_ [_**CartesianCovariance&lt;frame&gt;**_](namespaceastrea_1_1astro.md#typedef-cartesiancovariance) _._
```C++
template<IsFrame auto frame>
inline astrea::astro::Covariance::Covariance (
    CartesianCovariance < frame > covariance
) 
```





**Template parameters:**


* `frame` The frame in which the covariance matrix is defined. 



**Parameters:**


* `covariance` The covariance matrix to initialize with. 




        

<hr>



### function Covariance [3/4]

_Constructor initializing with_ [_**KeplerianCovariance&lt;frame&gt;**_](namespaceastrea_1_1astro.md#typedef-kepleriancovariance) _._
```C++
template<IsFrame auto frame>
inline astrea::astro::Covariance::Covariance (
    KeplerianCovariance < frame > covariance
) 
```





**Template parameters:**


* `frame` The frame in which the covariance matrix is defined. 



**Parameters:**


* `covariance` The covariance matrix to initialize with. 




        

<hr>



### function Covariance [4/4]

_Constructor initializing with_ [_**EquinoctialCovariance&lt;frame&gt;**_](namespaceastrea_1_1astro.md#typedef-equinoctialcovariance) _._
```C++
template<IsFrame auto frame>
inline astrea::astro::Covariance::Covariance (
    EquinoctialCovariance < frame > covariance
) 
```





**Template parameters:**


* `frame` The frame in which the covariance matrix is defined. 



**Parameters:**


* `covariance` The covariance matrix to initialize with. 




        

<hr>



### function extract [1/2]

_Extracts the underlying covariance matrix as a variant._ 
```C++
const VariantType & astrea::astro::Covariance::extract () const
```





**Returns:**

const VariantType& Reference to the underlying covariance matrix variant. 





        

<hr>



### function extract [2/2]

_Extracts the underlying covariance matrix as a variant._ 
```C++
VariantType & astrea::astro::Covariance::extract () 
```





**Returns:**

VariantType& Reference to the underlying covariance matrix variant. 





        

<hr>



### function force\_to\_double\_vector 

_Converts the_ [_**Covariance**_](classastrea_1_1astro_1_1Covariance.md) _to a vector of double values._
```C++
std::vector< double > astrea::astro::Covariance::force_to_double_vector () const
```





**Returns:**

std::vector&lt;double&gt; Vector containing the covariance matrix as double values. 





        

<hr>



### function index 

_Returns the index of the current covariance matrix in the variant._ 
```C++
inline std::size_t astrea::astro::Covariance::index () const
```





**Returns:**

std::size\_t The index of the current covariance matrix in the variant. 





        

<hr>



### function operator\* 

_Multiplies the_ [_**Covariance**_](classastrea_1_1astro_1_1Covariance.md) _by a scalar._
```C++
Covariance astrea::astro::Covariance::operator* (
    const Unitless & multiplier
) const
```





**Parameters:**


* `multiplier` Scalar value to multiply with 



**Returns:**

Resultant [**Covariance**](classastrea_1_1astro_1_1Covariance.md) after multiplication. 





        

<hr>



### function operator\*= 

_Multiplies the_ [_**Covariance**_](classastrea_1_1astro_1_1Covariance.md) _by a scalar._
```C++
Covariance & astrea::astro::Covariance::operator*= (
    const Unitless & multiplier
) 
```





**Parameters:**


* `multiplier` Scalar value to multiply with 



**Returns:**

Reference to the current [**Covariance**](classastrea_1_1astro_1_1Covariance.md) object after multiplication. 





        

<hr>



### function operator+ 

_Adds two_ [_**Covariance**_](classastrea_1_1astro_1_1Covariance.md) _objects._
```C++
Covariance astrea::astro::Covariance::operator+ (
    const Covariance & other
) const
```





**Parameters:**


* `other` Another [**Covariance**](classastrea_1_1astro_1_1Covariance.md) object 



**Returns:**

Resultant [**Covariance**](classastrea_1_1astro_1_1Covariance.md) sum. 





        

<hr>



### function operator+= 

_Adds another_ [_**Covariance**_](classastrea_1_1astro_1_1Covariance.md) _object to the current one._
```C++
Covariance & astrea::astro::Covariance::operator+= (
    const Covariance & other
) 
```





**Parameters:**


* `other` Another [**Covariance**](classastrea_1_1astro_1_1Covariance.md) object 



**Returns:**

Reference to the current [**Covariance**](classastrea_1_1astro_1_1Covariance.md) object after addition. 





        

<hr>



### function operator- 

_Subtracts another_ [_**Covariance**_](classastrea_1_1astro_1_1Covariance.md) _object from the current one._
```C++
Covariance astrea::astro::Covariance::operator- (
    const Covariance & other
) const
```





**Parameters:**


* `other` Another [**Covariance**](classastrea_1_1astro_1_1Covariance.md) object 



**Returns:**

Resultant [**Covariance**](classastrea_1_1astro_1_1Covariance.md) difference. 





        

<hr>



### function operator-= 

_Subtracts another_ [_**Covariance**_](classastrea_1_1astro_1_1Covariance.md) _object from the current one._
```C++
Covariance & astrea::astro::Covariance::operator-= (
    const Covariance & other
) 
```





**Parameters:**


* `other` Another [**Covariance**](classastrea_1_1astro_1_1Covariance.md) object 



**Returns:**

Reference to the current [**Covariance**](classastrea_1_1astro_1_1Covariance.md) object after subtraction. 





        

<hr>



### function operator/ 

_Divides the_ [_**Covariance**_](classastrea_1_1astro_1_1Covariance.md) _by a scalar._
```C++
Covariance astrea::astro::Covariance::operator/ (
    const Unitless & divisor
) const
```





**Parameters:**


* `divisor` Scalar value to divide with 



**Returns:**

Resultant [**Covariance**](classastrea_1_1astro_1_1Covariance.md) after division. 





        

<hr>



### function operator/= 

_Divides the_ [_**Covariance**_](classastrea_1_1astro_1_1Covariance.md) _by a scalar._
```C++
Covariance & astrea::astro::Covariance::operator/= (
    const Unitless & divisor
) 
```





**Parameters:**


* `divisor` Scalar value to divide with 



**Returns:**

Reference to the current [**Covariance**](classastrea_1_1astro_1_1Covariance.md) object after division. 





        

<hr>



### function operator== 

_Compares two_ [_**Covariance**_](classastrea_1_1astro_1_1Covariance.md) _objects for equality._
```C++
bool astrea::astro::Covariance::operator== (
    const Covariance & other
) const
```





**Parameters:**


* `other` Another [**Covariance**](classastrea_1_1astro_1_1Covariance.md) object to compare with. 



**Returns:**

true if the two [**Covariance**](classastrea_1_1astro_1_1Covariance.md) objects are equal 




**Returns:**

false if the two [**Covariance**](classastrea_1_1astro_1_1Covariance.md) objects are not equal 





        

<hr>



### function ~Covariance 

_Default destructor for_ [_**Covariance**_](classastrea_1_1astro_1_1Covariance.md) _._
```C++
astrea::astro::Covariance::~Covariance () = default
```




<hr>
## Public Static Functions Documentation




### function get\_set\_id 

_Returns the set ID for a specific type of covariance matrix._ 
```C++
template<typename T>
static inline std::size_t astrea::astro::Covariance::get_set_id () 
```





**Template parameters:**


* `T` The type of covariance matrix. 



**Returns:**

std::size\_t The set ID for the specified type. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/dynamics/Covariance.hpp`

