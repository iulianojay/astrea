

# Class astrea::astro::UserDefinedState



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md)



_Type-erased wrapper for user-defined state extensions._ [More...](#detailed-description)

* `#include <UserDefinedState.hpp>`





































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**UserDefinedState**](#function-userdefinedstate-15) () <br>_Default constructor that initializes the_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _with a NullUserDefinedState._ |
|   | [**UserDefinedState**](#function-userdefinedstate-25) (T && x) <br>_Constructs a_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _from a user-defined state type that satisfies the_IsGenericallyConstructableUserDefinedState _concept._ |
|   | [**UserDefinedState**](#function-userdefinedstate-35) (const UserDefinedState & other) <br>_Copy constructor for_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _._ |
|   | [**UserDefinedState**](#function-userdefinedstate-45) (UserDefinedState && other) noexcept<br>_Move constructor for_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _._ |
|  const T \* | [**extract**](#function-extract) () noexcept const<br>_Extracts a pointer to the underlying user-defined state of type T._  |
|  T \* | [**extract\_mutable\_reference**](#function-extract_mutable_reference) () noexcept<br>_Extracts a mutable pointer to the underlying user-defined state of type T._  |
|  std::vector&lt; double &gt; | [**force\_to\_double\_vector**](#function-force_to_double_vector) () const<br>_Forces the user-defined state to a vector of double values._  |
|  [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md#function-userdefinedstate-15) & | [**from\_double\_vector**](#function-from_double_vector) (const std::vector&lt; double &gt; & vec) <br>_Mutates the user-defined state from a vector of double values._  |
|  std::string | [**get\_name**](#function-get_name) () const<br>_Gets the name of the user-defined state type._  |
|  const void \* | [**get\_ptr**](#function-get_ptr-12) () const<br>_Gets a pointer to the underlying user-defined state._  |
|  void \* | [**get\_ptr**](#function-get_ptr-22) () <br>_Gets a mutable pointer to the underlying user-defined state._  |
|  [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md#function-userdefinedstate-15) | [**operator\***](#function-operator) (const Unitless & scalar) const<br>_Multiplies the_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _by a scalar._ |
|  [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md#function-userdefinedstate-15) & | [**operator\*=**](#function-operator_1) (const Unitless & scalar) <br>_Multiplies the_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _by a scalar in place._ |
|  [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md#function-userdefinedstate-15) | [**operator+**](#function-operator_2) (const [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md#function-userdefinedstate-15) & other) const<br>_Gets the name of the user-defined state type._  |
|  [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md#function-userdefinedstate-15) & | [**operator+=**](#function-operator_3) (const [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md#function-userdefinedstate-15) & other) <br>_Adds another_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _to this_[_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _in place._ |
|  [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md#function-userdefinedstate-15) | [**operator-**](#function-operator-) (const [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md#function-userdefinedstate-15) & other) const<br>_Subtracts another_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _from this_[_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _._ |
|  [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md#function-userdefinedstate-15) & | [**operator-=**](#function-operator-_1) (const [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md#function-userdefinedstate-15) & other) <br>_Subtracts another_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _from this_[_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _in place._ |
|  [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md#function-userdefinedstate-15) | [**operator/**](#function-operator_4) (const Unitless & scalar) const<br>_Divides the_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _by a scalar._ |
|  [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) | [**operator/**](#function-operator_5) (const Time & divisor) const<br>_Divides the_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _by Time to produce a_[_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _._ |
|  [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md#function-userdefinedstate-15) & | [**operator/=**](#function-operator_6) (const Unitless & scalar) <br>_Divides the_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _by a scalar in place._ |
|  [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md#function-userdefinedstate-15) & | [**operator=**](#function-operator_7) ([**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md#function-userdefinedstate-15) && other) noexcept<br>_Copy assignment operator for_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _._ |
|  [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md#function-userdefinedstate-15) & | [**operator=**](#function-operator_8) (const [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md#function-userdefinedstate-15) & other) <br>_Copy assignment operator for_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _._ |
|  [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md#function-userdefinedstate-15) & | [**operator=**](#function-operator_9) (T && x) <br>_Assignment operator for user-defined state types that satisfy the_ IsGenericallyConstructableUserDefinedState _concept._ |
|  bool | [**operator==**](#function-operator_10) (const [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md#function-userdefinedstate-15) & other) const<br>_Checks if two_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _instances are equal._ |




























## Detailed Description


This class allows users to define their own state extensions while providing a consistent interface for operations such as addition, subtraction, multiplication, and division. It uses type erasure to store any user-defined state type that satisfies the IsUserDefinedStateType concept. 


    
## Public Functions Documentation




### function UserDefinedState [1/5]

_Default constructor that initializes the_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _with a NullUserDefinedState._
```C++
inline astrea::astro::UserDefinedState::UserDefinedState () 
```




<hr>



### function UserDefinedState [2/5]

_Constructs a_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _from a user-defined state type that satisfies the_IsGenericallyConstructableUserDefinedState _concept._
```C++
template<IsGenericallyConstructableUserDefinedState T>
inline explicit astrea::astro::UserDefinedState::UserDefinedState (
    T && x
) 
```





**Template parameters:**


* `T` The type of the user-defined state. 



**Parameters:**


* `x` The user-defined state instance to wrap. 




        

<hr>



### function UserDefinedState [3/5]

_Copy constructor for_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _._
```C++
inline astrea::astro::UserDefinedState::UserDefinedState (
    const UserDefinedState & other
) 
```





**Parameters:**


* `other` The [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) instance to copy from. 




        

<hr>



### function UserDefinedState [4/5]

_Move constructor for_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _._
```C++
astrea::astro::UserDefinedState::UserDefinedState (
    UserDefinedState && other
) noexcept
```





**Parameters:**


* `other` The [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) instance to move from. 




        

<hr>



### function extract 

_Extracts a pointer to the underlying user-defined state of type T._ 
```C++
template<IsGenericallyConstructableUserDefinedState T>
inline const T * astrea::astro::UserDefinedState::extract () noexcept const
```





**Template parameters:**


* `T` The type of the user-defined state to extract. 



**Returns:**

const T\* Pointer to the underlying user-defined state if it matches type T, otherwise nullptr. 





        

<hr>



### function extract\_mutable\_reference 

_Extracts a mutable pointer to the underlying user-defined state of type T._ 
```C++
template<IsGenericallyConstructableUserDefinedState T>
inline T * astrea::astro::UserDefinedState::extract_mutable_reference () noexcept
```





**Template parameters:**


* `T` The type of the user-defined state to extract. 



**Returns:**

T\* Pointer to the underlying user-defined state if it matches type T, otherwise nullptr. 





        

<hr>



### function force\_to\_double\_vector 

_Forces the user-defined state to a vector of double values._ 
```C++
inline std::vector< double > astrea::astro::UserDefinedState::force_to_double_vector () const
```





**Returns:**

std::vector&lt;double&gt; Vector containing the user-defined state as double values. 





        

<hr>



### function from\_double\_vector 

_Mutates the user-defined state from a vector of double values._ 
```C++
inline UserDefinedState & astrea::astro::UserDefinedState::from_double_vector (
    const std::vector< double > & vec
) 
```





**Parameters:**


* `vec` The vector of double values to set the user-defined state from. 



**Returns:**

[**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md)& Reference to the current instance after mutation. 





        

<hr>



### function get\_name 

_Gets the name of the user-defined state type._ 
```C++
inline std::string astrea::astro::UserDefinedState::get_name () const
```





**Returns:**

std::string The name of the user-defined state type. 





        

<hr>



### function get\_ptr [1/2]

_Gets a pointer to the underlying user-defined state._ 
```C++
inline const void * astrea::astro::UserDefinedState::get_ptr () const
```





**Returns:**

const void\* Pointer to the underlying user-defined state. 





        

<hr>



### function get\_ptr [2/2]

_Gets a mutable pointer to the underlying user-defined state._ 
```C++
inline void * astrea::astro::UserDefinedState::get_ptr () 
```





**Returns:**

void\* Mutable pointer to the underlying user-defined state. 





        

<hr>



### function operator\* 

_Multiplies the_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _by a scalar._
```C++
inline UserDefinedState astrea::astro::UserDefinedState::operator* (
    const Unitless & scalar
) const
```





**Parameters:**


* `scalar` The scalar to multiply with. 



**Returns:**

[**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) The resulting [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) after multiplication. 





        

<hr>



### function operator\*= 

_Multiplies the_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _by a scalar in place._
```C++
inline UserDefinedState & astrea::astro::UserDefinedState::operator*= (
    const Unitless & scalar
) 
```





**Parameters:**


* `scalar` The scalar to multiply with. 



**Returns:**

Reference to the current [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) after multiplication. 





        

<hr>



### function operator+ 

_Gets the name of the user-defined state type._ 
```C++
inline UserDefinedState astrea::astro::UserDefinedState::operator+ (
    const UserDefinedState & other
) const
```





**Returns:**

std::string The name of the user-defined state type. 





        

<hr>



### function operator+= 

_Adds another_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _to this_[_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _in place._
```C++
inline UserDefinedState & astrea::astro::UserDefinedState::operator+= (
    const UserDefinedState & other
) 
```





**Parameters:**


* `other` The other [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) to add. 



**Returns:**

Reference to the current [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) after addition. 





        

<hr>



### function operator- 

_Subtracts another_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _from this_[_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _._
```C++
inline UserDefinedState astrea::astro::UserDefinedState::operator- (
    const UserDefinedState & other
) const
```





**Parameters:**


* `other` The other [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) to subtract. 



**Returns:**

[**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) The resulting [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) after subtraction. 





        

<hr>



### function operator-= 

_Subtracts another_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _from this_[_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _in place._
```C++
inline UserDefinedState & astrea::astro::UserDefinedState::operator-= (
    const UserDefinedState & other
) 
```





**Parameters:**


* `other` The other [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) to subtract. 



**Returns:**

Reference to the current [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) after subtraction. 





        

<hr>



### function operator/ 

_Divides the_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _by a scalar._
```C++
inline UserDefinedState astrea::astro::UserDefinedState::operator/ (
    const Unitless & scalar
) const
```





**Parameters:**


* `scalar` The scalar to divide by. 



**Returns:**

[**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) The resulting [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) after division. 





        

<hr>



### function operator/ 

_Divides the_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _by Time to produce a_[_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _._
```C++
inline UserDefinedStatePartial astrea::astro::UserDefinedState::operator/ (
    const Time & divisor
) const
```





**Parameters:**


* `divisor` The time divisor. 



**Returns:**

[**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) The resulting user-defined state partial. 





        

<hr>



### function operator/= 

_Divides the_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _by a scalar in place._
```C++
inline UserDefinedState & astrea::astro::UserDefinedState::operator/= (
    const Unitless & scalar
) 
```





**Parameters:**


* `scalar` The scalar to divide by. 



**Returns:**

Reference to the current [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) after division. 





        

<hr>



### function operator= 

_Copy assignment operator for_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _._
```C++
UserDefinedState & astrea::astro::UserDefinedState::operator= (
    UserDefinedState && other
) noexcept
```





**Parameters:**


* `other` The [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) instance to copy from. 



**Returns:**

[**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md)& Reference to the current instance after assignment. 





        

<hr>



### function operator= 

_Copy assignment operator for_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _._
```C++
inline UserDefinedState & astrea::astro::UserDefinedState::operator= (
    const UserDefinedState & other
) 
```





**Parameters:**


* `other` The [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) instance to copy from. 



**Returns:**

[**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md)& Reference to the current instance after assignment. 





        

<hr>



### function operator= 

_Assignment operator for user-defined state types that satisfy the_ IsGenericallyConstructableUserDefinedState _concept._
```C++
template<IsGenericallyConstructableUserDefinedState T>
inline UserDefinedState & astrea::astro::UserDefinedState::operator= (
    T && x
) 
```





**Template parameters:**


* `T` The type of the user-defined state. 



**Parameters:**


* `x` The user-defined state instance to assign from. 



**Returns:**

[**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md)& Reference to the current instance after assignment. 





        

<hr>



### function operator== 

_Checks if two_ [_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _instances are equal._
```C++
inline bool astrea::astro::UserDefinedState::operator== (
    const UserDefinedState & other
) const
```





**Parameters:**


* `other` The other [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) to compare with. 



**Returns:**

true if the two instances are equal, false otherwise. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/UserDefinedState.hpp`

