

# Class astrea::astro::StateTransitionMatrix



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md)



_Wrapper class representing a state transition matrix (STM)._ [More...](#detailed-description)

* `#include <StateTransitionMatrix.hpp>`





































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**StateTransitionMatrix**](#function-statetransitionmatrix-14) () <br>_Default constructor for_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _initializing to_[_**CartesianStm&lt;frames::primary&gt;**_](namespaceastrea_1_1astro.md#typedef-cartesianstm) _._ |
|   | [**StateTransitionMatrix**](#function-statetransitionmatrix-24) ([**CartesianStm**](namespaceastrea_1_1astro.md#typedef-cartesianstm)&lt; frame &gt; stm) <br>_Constructor initializing with a specific STM type._  |
|   | [**StateTransitionMatrix**](#function-statetransitionmatrix-34) ([**KeplerianStm**](namespaceastrea_1_1astro.md#typedef-keplerianstm)&lt; frame &gt; stm) <br>_Constructor initializing with a specific STM type._  |
|   | [**StateTransitionMatrix**](#function-statetransitionmatrix-44) ([**EquinoctialStm**](namespaceastrea_1_1astro.md#typedef-equinoctialstm)&lt; frame &gt; stm) <br>_Constructor initializing with a specific STM type._  |
|  const VariantType & | [**extract**](#function-extract-12) () const<br>_Extracts the underlying state transition matrix as a variant._  |
|  VariantType & | [**extract**](#function-extract-22) () <br>_Extracts the underlying state transition matrix as a variant._  |
|  std::vector&lt; double &gt; | [**force\_to\_double\_vector**](#function-force_to_double_vector) () const<br>_Converts the_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _to a vector of double._ |
|  std::size\_t | [**index**](#function-index) () const<br>_Returns the index of the current state transition matrix in the variant._  |
|  [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md#function-statetransitionmatrix-14) | [**operator\***](#function-operator) (const Unitless & multiplier) const<br>_Multiplies the_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _by a scalar._ |
|  [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) | [**operator\***](#function-operator_1) (const [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) & deltaState) const<br>_Multiplies the_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _by a_[_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _._ |
|  [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md#function-statetransitionmatrix-14) & | [**operator\*=**](#function-operator_2) (const Unitless & multiplier) <br>_Multiplies the_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _by a scalar._ |
|  [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md#function-statetransitionmatrix-14) | [**operator+**](#function-operator_3) (const [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md#function-statetransitionmatrix-14) & other) const<br>_Adds two_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _objects._ |
|  [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md#function-statetransitionmatrix-14) & | [**operator+=**](#function-operator_4) (const [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md#function-statetransitionmatrix-14) & other) <br>_Adds another_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _object to the current one._ |
|  [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md#function-statetransitionmatrix-14) | [**operator-**](#function-operator-) (const [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md#function-statetransitionmatrix-14) & other) const<br>_Subtracts another_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _object from the current one._ |
|  [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md#function-statetransitionmatrix-14) & | [**operator-=**](#function-operator-_1) (const [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md#function-statetransitionmatrix-14) & other) <br>_Subtracts another_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _object from the current one._ |
|  [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md#function-statetransitionmatrix-14) | [**operator/**](#function-operator_5) (const Unitless & divisor) const<br>_Divides the_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _by a scalar._ |
|  [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md#function-statetransitionmatrix-14) & | [**operator/=**](#function-operator_6) (const Unitless & divisor) <br>_Divides the_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _by a scalar._ |
|  bool | [**operator==**](#function-operator_7) (const [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md#function-statetransitionmatrix-14) & other) const<br>_Compares two_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _objects for equality._ |
|   | [**~StateTransitionMatrix**](#function-statetransitionmatrix) () = default<br>_Default destructor for_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _._ |


## Public Static Functions

| Type | Name |
| ---: | :--- |
|  std::size\_t | [**get\_set\_id**](#function-get_set_id) () <br>_Returns the set ID for a specific type of state transition matrix._  |
|  [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md#function-statetransitionmatrix-14) | [**identity**](#function-identity) (const [**State**](classastrea_1_1astro_1_1State.md) & state) <br>_Initializes a_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _from a given state as an identity matrix of the same type as the state elements._ |


























## Detailed Description


This class encapsulates a state transition matrix, which can be of different types ([**Cartesian**](classastrea_1_1astro_1_1Cartesian.md), [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md), [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md)) and can be defined in different frames. The underlying type is stored as a variant, allowing for flexible handling of different STM types. 


    
## Public Functions Documentation




### function StateTransitionMatrix [1/4]

_Default constructor for_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _initializing to_[_**CartesianStm&lt;frames::primary&gt;**_](namespaceastrea_1_1astro.md#typedef-cartesianstm) _._
```C++
inline astrea::astro::StateTransitionMatrix::StateTransitionMatrix () 
```




<hr>



### function StateTransitionMatrix [2/4]

_Constructor initializing with a specific STM type._ 
```C++
template<IsFrame auto frame>
inline astrea::astro::StateTransitionMatrix::StateTransitionMatrix (
    CartesianStm < frame > stm
) 
```





**Template parameters:**


* `frame` The frame in which the STM is defined. 



**Parameters:**


* `stm` The state transition matrix to initialize with. 




        

<hr>



### function StateTransitionMatrix [3/4]

_Constructor initializing with a specific STM type._ 
```C++
template<IsFrame auto frame>
inline astrea::astro::StateTransitionMatrix::StateTransitionMatrix (
    KeplerianStm < frame > stm
) 
```





**Template parameters:**


* `frame` The frame in which the STM is defined. 



**Parameters:**


* `stm` The state transition matrix to initialize with. 




        

<hr>



### function StateTransitionMatrix [4/4]

_Constructor initializing with a specific STM type._ 
```C++
template<IsFrame auto frame>
inline astrea::astro::StateTransitionMatrix::StateTransitionMatrix (
    EquinoctialStm < frame > stm
) 
```





**Template parameters:**


* `frame` The frame in which the STM is defined. 



**Parameters:**


* `stm` The state transition matrix to initialize with. 




        

<hr>



### function extract [1/2]

_Extracts the underlying state transition matrix as a variant._ 
```C++
const VariantType & astrea::astro::StateTransitionMatrix::extract () const
```





**Returns:**

const VariantType& Reference to the underlying state transition matrix variant. 





        

<hr>



### function extract [2/2]

_Extracts the underlying state transition matrix as a variant._ 
```C++
VariantType & astrea::astro::StateTransitionMatrix::extract () 
```





**Returns:**

VariantType& Reference to the underlying state transition matrix variant. 





        

<hr>



### function force\_to\_double\_vector 

_Converts the_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _to a vector of double._
```C++
std::vector< double > astrea::astro::StateTransitionMatrix::force_to_double_vector () const
```





**Returns:**

std::vector&lt;double&gt; Vector containing the STM as double values. 





        

<hr>



### function index 

_Returns the index of the current state transition matrix in the variant._ 
```C++
inline std::size_t astrea::astro::StateTransitionMatrix::index () const
```





**Returns:**

std::size\_t The index of the current state transition matrix in the variant. 





        

<hr>



### function operator\* 

_Multiplies the_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _by a scalar._
```C++
StateTransitionMatrix astrea::astro::StateTransitionMatrix::operator* (
    const Unitless & multiplier
) const
```





**Parameters:**


* `multiplier` Scalar value to multiply with 



**Returns:**

Resultant [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md) after multiplication. 





        

<hr>



### function operator\* 

_Multiplies the_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _by a_[_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _._
```C++
OrbitalElements astrea::astro::StateTransitionMatrix::operator* (
    const OrbitalElements & deltaState
) const
```





**Parameters:**


* `deltaState` Another [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md) object to multiply with 



**Returns:**

Resultant [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md) after multiplication. 





        

<hr>



### function operator\*= 

_Multiplies the_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _by a scalar._
```C++
StateTransitionMatrix & astrea::astro::StateTransitionMatrix::operator*= (
    const Unitless & multiplier
) 
```





**Parameters:**


* `multiplier` Scalar value to multiply with 



**Returns:**

Reference to the current [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md) object after multiplication. 





        

<hr>



### function operator+ 

_Adds two_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _objects._
```C++
StateTransitionMatrix astrea::astro::StateTransitionMatrix::operator+ (
    const StateTransitionMatrix & other
) const
```





**Parameters:**


* `other` Another [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md) object to add. 



**Returns:**

Resultant [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md) after addition. 





        

<hr>



### function operator+= 

_Adds another_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _object to the current one._
```C++
StateTransitionMatrix & astrea::astro::StateTransitionMatrix::operator+= (
    const StateTransitionMatrix & other
) 
```





**Parameters:**


* `other` Another [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md) object to add. 



**Returns:**

Reference to the current [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md) object after addition. 





        

<hr>



### function operator- 

_Subtracts another_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _object from the current one._
```C++
StateTransitionMatrix astrea::astro::StateTransitionMatrix::operator- (
    const StateTransitionMatrix & other
) const
```





**Parameters:**


* `other` Another [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md) object to subtract. 



**Returns:**

Resultant [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md) after subtraction. 





        

<hr>



### function operator-= 

_Subtracts another_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _object from the current one._
```C++
StateTransitionMatrix & astrea::astro::StateTransitionMatrix::operator-= (
    const StateTransitionMatrix & other
) 
```





**Parameters:**


* `other` Another [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md) object to subtract. 



**Returns:**

Reference to the current [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md) object after subtraction. 





        

<hr>



### function operator/ 

_Divides the_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _by a scalar._
```C++
StateTransitionMatrix astrea::astro::StateTransitionMatrix::operator/ (
    const Unitless & divisor
) const
```





**Parameters:**


* `divisor` Scalar value to divide with 



**Returns:**

Resultant [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md) after division. 





        

<hr>



### function operator/= 

_Divides the_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _by a scalar._
```C++
StateTransitionMatrix & astrea::astro::StateTransitionMatrix::operator/= (
    const Unitless & divisor
) 
```





**Parameters:**


* `divisor` Scalar value to divide with 



**Returns:**

Reference to the current [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md) object after division. 





        

<hr>



### function operator== 

_Compares two_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _objects for equality._
```C++
bool astrea::astro::StateTransitionMatrix::operator== (
    const StateTransitionMatrix & other
) const
```





**Parameters:**


* `other` Another [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md) object to compare with. 



**Returns:**

true if the two [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md) objects are equal 




**Returns:**

false if the two [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md) objects are not equal 





        

<hr>



### function ~StateTransitionMatrix 

_Default destructor for_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _._
```C++
astrea::astro::StateTransitionMatrix::~StateTransitionMatrix () = default
```




<hr>
## Public Static Functions Documentation




### function get\_set\_id 

_Returns the set ID for a specific type of state transition matrix._ 
```C++
template<typename T>
static inline std::size_t astrea::astro::StateTransitionMatrix::get_set_id () 
```





**Template parameters:**


* `T` The type of state transition matrix. 



**Returns:**

std::size\_t The set ID for the specified type. 





        

<hr>



### function identity 

_Initializes a_ [_**StateTransitionMatrix**_](classastrea_1_1astro_1_1StateTransitionMatrix.md) _from a given state as an identity matrix of the same type as the state elements._
```C++
static StateTransitionMatrix astrea::astro::StateTransitionMatrix::identity (
    const State & state
) 
```





**Parameters:**


* `state` The state from which to initialize the STM. 



**Returns:**

[**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md) The initialized state transition matrix. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/dynamics/StateTransitionMatrix.hpp`

