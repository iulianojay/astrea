

# Class astrea::astro::CovarianceRate



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md)



_Wrapper class representing a covariance matrix for orbital elements._ [More...](#detailed-description)

* `#include <CovarianceRate.hpp>`





































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**CovarianceRate**](#function-covariancerate-14) () <br>_Default constructor initializing to_ [_**CartesianCovarianceRate&lt;frames::primary&gt;**_](namespaceastrea_1_1astro.md#typedef-cartesiancovariancerate) _._ |
|   | [**CovarianceRate**](#function-covariancerate-24) ([**CartesianCovarianceRate**](namespaceastrea_1_1astro.md#typedef-cartesiancovariancerate)&lt; frame &gt; covariance) <br>_Constructor initializing with_ [_**CartesianCovarianceRate&lt;frame&gt;**_](namespaceastrea_1_1astro.md#typedef-cartesiancovariancerate) _._ |
|   | [**CovarianceRate**](#function-covariancerate-34) ([**KeplerianCovarianceRate**](namespaceastrea_1_1astro.md#typedef-kepleriancovariancerate)&lt; frame &gt; covariance) <br>_Constructor initializing with_ [_**KeplerianCovarianceRate&lt;frame&gt;**_](namespaceastrea_1_1astro.md#typedef-kepleriancovariancerate) _._ |
|   | [**CovarianceRate**](#function-covariancerate-44) ([**EquinoctialCovarianceRate**](namespaceastrea_1_1astro.md#typedef-equinoctialcovariancerate)&lt; frame &gt; covariance) <br>_Constructor initializing with_ [_**EquinoctialCovarianceRate&lt;frame&gt;**_](namespaceastrea_1_1astro.md#typedef-equinoctialcovariancerate) _._ |
|  const VariantType & | [**extract**](#function-extract-12) () const<br>_Extracts the underlying covariance matrix as a variant._  |
|  VariantType & | [**extract**](#function-extract-22) () <br>_Extracts the underlying covariance matrix as a variant._  |
|  std::vector&lt; double &gt; | [**force\_to\_double\_vector**](#function-force_to_double_vector) () const<br>_Converts the_ [_**CovarianceRate**_](classastrea_1_1astro_1_1CovarianceRate.md) _to a vector of double values._ |
|  std::size\_t | [**index**](#function-index) () const<br>_Returns the index of the current covariance matrix in the variant._  |
|  [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md#function-covariancerate-14) | [**operator\***](#function-operator) (const Unitless & multiplier) const<br>_Multiplies the_ [_**CovarianceRate**_](classastrea_1_1astro_1_1CovarianceRate.md) _by a scalar._ |
|  [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md#function-covariancerate-14) & | [**operator\*=**](#function-operator_1) (const Unitless & multiplier) <br>_Multiplies the_ [_**CovarianceRate**_](classastrea_1_1astro_1_1CovarianceRate.md) _by a scalar._ |
|  [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md#function-covariancerate-14) | [**operator+**](#function-operator_2) (const [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md#function-covariancerate-14) & other) const<br>_Adds two_ [_**CovarianceRate**_](classastrea_1_1astro_1_1CovarianceRate.md) _objects._ |
|  [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md#function-covariancerate-14) & | [**operator+=**](#function-operator_3) (const [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md#function-covariancerate-14) & other) <br>_Adds another_ [_**CovarianceRate**_](classastrea_1_1astro_1_1CovarianceRate.md) _object to the current one._ |
|  [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md#function-covariancerate-14) | [**operator-**](#function-operator-) (const [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md#function-covariancerate-14) & other) const<br>_Subtracts another_ [_**CovarianceRate**_](classastrea_1_1astro_1_1CovarianceRate.md) _object from the current one._ |
|  [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md#function-covariancerate-14) & | [**operator-=**](#function-operator-_1) (const [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md#function-covariancerate-14) & other) <br>_Subtracts another_ [_**CovarianceRate**_](classastrea_1_1astro_1_1CovarianceRate.md) _object from the current one._ |
|  [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md#function-covariancerate-14) | [**operator/**](#function-operator_4) (const Unitless & divisor) const<br>_Divides the_ [_**CovarianceRate**_](classastrea_1_1astro_1_1CovarianceRate.md) _by a scalar._ |
|  [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md#function-covariancerate-14) & | [**operator/=**](#function-operator_5) (const Unitless & divisor) <br>_Divides the_ [_**CovarianceRate**_](classastrea_1_1astro_1_1CovarianceRate.md) _by a scalar._ |
|  bool | [**operator==**](#function-operator_6) (const [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md#function-covariancerate-14) & other) const<br>_Compares two_ [_**CovarianceRate**_](classastrea_1_1astro_1_1CovarianceRate.md) _objects for equality._ |
|   | [**~CovarianceRate**](#function-covariancerate) () = default<br>_Default destructor for_ [_**CovarianceRate**_](classastrea_1_1astro_1_1CovarianceRate.md) _._ |


## Public Static Functions

| Type | Name |
| ---: | :--- |
|  std::size\_t | [**get\_set\_id**](#function-get_set_id) () <br>_Returns the set ID for a specific type of covariance matrix._  |


























## Detailed Description


This class encapsulates the covariance matrix associated with orbital elements, allowing for operations such as addition, subtraction, and scaling by a scalar. 


    
## Public Functions Documentation




### function CovarianceRate [1/4]

_Default constructor initializing to_ [_**CartesianCovarianceRate&lt;frames::primary&gt;**_](namespaceastrea_1_1astro.md#typedef-cartesiancovariancerate) _._
```C++
inline astrea::astro::CovarianceRate::CovarianceRate () 
```




<hr>



### function CovarianceRate [2/4]

_Constructor initializing with_ [_**CartesianCovarianceRate&lt;frame&gt;**_](namespaceastrea_1_1astro.md#typedef-cartesiancovariancerate) _._
```C++
template<IsFrame auto frame>
inline astrea::astro::CovarianceRate::CovarianceRate (
    CartesianCovarianceRate < frame > covariance
) 
```





**Template parameters:**


* `frame` The frame in which the covariance matrix is defined. 



**Parameters:**


* `covariance` The covariance matrix to initialize with. 




        

<hr>



### function CovarianceRate [3/4]

_Constructor initializing with_ [_**KeplerianCovarianceRate&lt;frame&gt;**_](namespaceastrea_1_1astro.md#typedef-kepleriancovariancerate) _._
```C++
template<IsFrame auto frame>
inline astrea::astro::CovarianceRate::CovarianceRate (
    KeplerianCovarianceRate < frame > covariance
) 
```





**Template parameters:**


* `frame` The frame in which the covariance matrix is defined. 



**Parameters:**


* `covariance` The covariance matrix to initialize with. 




        

<hr>



### function CovarianceRate [4/4]

_Constructor initializing with_ [_**EquinoctialCovarianceRate&lt;frame&gt;**_](namespaceastrea_1_1astro.md#typedef-equinoctialcovariancerate) _._
```C++
template<IsFrame auto frame>
inline astrea::astro::CovarianceRate::CovarianceRate (
    EquinoctialCovarianceRate < frame > covariance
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
const VariantType & astrea::astro::CovarianceRate::extract () const
```





**Returns:**

const VariantType& Reference to the underlying covariance matrix variant. 





        

<hr>



### function extract [2/2]

_Extracts the underlying covariance matrix as a variant._ 
```C++
VariantType & astrea::astro::CovarianceRate::extract () 
```





**Returns:**

VariantType& Reference to the underlying covariance matrix variant. 





        

<hr>



### function force\_to\_double\_vector 

_Converts the_ [_**CovarianceRate**_](classastrea_1_1astro_1_1CovarianceRate.md) _to a vector of double values._
```C++
std::vector< double > astrea::astro::CovarianceRate::force_to_double_vector () const
```





**Returns:**

std::vector&lt;double&gt; Vector containing the covariance matrix as double values. 





        

<hr>



### function index 

_Returns the index of the current covariance matrix in the variant._ 
```C++
inline std::size_t astrea::astro::CovarianceRate::index () const
```





**Returns:**

std::size\_t The index of the current covariance matrix in the variant. 





        

<hr>



### function operator\* 

_Multiplies the_ [_**CovarianceRate**_](classastrea_1_1astro_1_1CovarianceRate.md) _by a scalar._
```C++
CovarianceRate astrea::astro::CovarianceRate::operator* (
    const Unitless & multiplier
) const
```





**Parameters:**


* `multiplier` Scalar value to multiply with 



**Returns:**

Resultant [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md) after multiplication. 





        

<hr>



### function operator\*= 

_Multiplies the_ [_**CovarianceRate**_](classastrea_1_1astro_1_1CovarianceRate.md) _by a scalar._
```C++
CovarianceRate & astrea::astro::CovarianceRate::operator*= (
    const Unitless & multiplier
) 
```





**Parameters:**


* `multiplier` Scalar value to multiply with 



**Returns:**

Reference to the current [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md) object after multiplication. 





        

<hr>



### function operator+ 

_Adds two_ [_**CovarianceRate**_](classastrea_1_1astro_1_1CovarianceRate.md) _objects._
```C++
CovarianceRate astrea::astro::CovarianceRate::operator+ (
    const CovarianceRate & other
) const
```





**Parameters:**


* `other` Another [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md) object 



**Returns:**

Resultant [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md) sum. 





        

<hr>



### function operator+= 

_Adds another_ [_**CovarianceRate**_](classastrea_1_1astro_1_1CovarianceRate.md) _object to the current one._
```C++
CovarianceRate & astrea::astro::CovarianceRate::operator+= (
    const CovarianceRate & other
) 
```





**Parameters:**


* `other` Another [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md) object 



**Returns:**

Reference to the current [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md) object after addition. 





        

<hr>



### function operator- 

_Subtracts another_ [_**CovarianceRate**_](classastrea_1_1astro_1_1CovarianceRate.md) _object from the current one._
```C++
CovarianceRate astrea::astro::CovarianceRate::operator- (
    const CovarianceRate & other
) const
```





**Parameters:**


* `other` Another [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md) object 



**Returns:**

Resultant [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md) difference. 





        

<hr>



### function operator-= 

_Subtracts another_ [_**CovarianceRate**_](classastrea_1_1astro_1_1CovarianceRate.md) _object from the current one._
```C++
CovarianceRate & astrea::astro::CovarianceRate::operator-= (
    const CovarianceRate & other
) 
```





**Parameters:**


* `other` Another [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md) object 



**Returns:**

Reference to the current [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md) object after subtraction. 





        

<hr>



### function operator/ 

_Divides the_ [_**CovarianceRate**_](classastrea_1_1astro_1_1CovarianceRate.md) _by a scalar._
```C++
CovarianceRate astrea::astro::CovarianceRate::operator/ (
    const Unitless & divisor
) const
```





**Parameters:**


* `divisor` Scalar value to divide with 



**Returns:**

Resultant [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md) after division. 





        

<hr>



### function operator/= 

_Divides the_ [_**CovarianceRate**_](classastrea_1_1astro_1_1CovarianceRate.md) _by a scalar._
```C++
CovarianceRate & astrea::astro::CovarianceRate::operator/= (
    const Unitless & divisor
) 
```





**Parameters:**


* `divisor` Scalar value to divide with 



**Returns:**

Reference to the current [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md) object after division. 





        

<hr>



### function operator== 

_Compares two_ [_**CovarianceRate**_](classastrea_1_1astro_1_1CovarianceRate.md) _objects for equality._
```C++
bool astrea::astro::CovarianceRate::operator== (
    const CovarianceRate & other
) const
```





**Parameters:**


* `other` Another [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md) object to compare with. 



**Returns:**

true if the two [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md) objects are equal 




**Returns:**

false if the two [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md) objects are not equal 





        

<hr>



### function ~CovarianceRate 

_Default destructor for_ [_**CovarianceRate**_](classastrea_1_1astro_1_1CovarianceRate.md) _._
```C++
astrea::astro::CovarianceRate::~CovarianceRate () = default
```




<hr>
## Public Static Functions Documentation




### function get\_set\_id 

_Returns the set ID for a specific type of covariance matrix._ 
```C++
template<typename T>
static inline std::size_t astrea::astro::CovarianceRate::get_set_id () 
```





**Template parameters:**


* `T` The type of covariance matrix. 



**Returns:**

std::size\_t The set ID for the specified type. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/dynamics/CovarianceRate.hpp`

