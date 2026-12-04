

# Class astrea::astro::UserDefinedStatePartial



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md)



_Type-erased wrapper for user-defined state partial extensions._ 

* `#include <UserDefinedStatePartial.hpp>`





































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**UserDefinedStatePartial**](#function-userdefinedstatepartial-15) () <br>_Default constructor that initializes with a NullUserDefinedStatePartial._  |
|   | [**UserDefinedStatePartial**](#function-userdefinedstatepartial-25) (T && x) <br>_Constructs a_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _from a user-defined partial type._ |
|   | [**UserDefinedStatePartial**](#function-userdefinedstatepartial-35) (const UserDefinedStatePartial & other) <br>_Copy constructor for_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _._ |
|   | [**UserDefinedStatePartial**](#function-userdefinedstatepartial-45) (UserDefinedStatePartial && other) noexcept<br>_Move constructor for_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _._ |
|  const T \* | [**extract**](#function-extract) () noexcept const<br>_Extracts a pointer to the underlying user-defined state partial of type T._  |
|  T \* | [**extract\_mutable\_reference**](#function-extract_mutable_reference) () noexcept<br>_Extracts a mutable pointer to the underlying user-defined state partial of type T._  |
|  std::vector&lt; double &gt; | [**force\_to\_double\_vector**](#function-force_to_double_vector) () const<br>_Forces the user-defined state partial to a vector of double values._  |
|  [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md#function-userdefinedstatepartial-15) & | [**from\_double\_vector**](#function-from_double_vector) (const std::vector&lt; double &gt; & vec) <br>_Mutates the user-defined state partial from a vector of double values._  |
|  std::string | [**get\_name**](#function-get_name) () const<br>_Gets the name of the user-defined state partial type._  |
|  const void \* | [**get\_ptr**](#function-get_ptr-12) () const<br>_Gets a pointer to the underlying user-defined state partial._  |
|  void \* | [**get\_ptr**](#function-get_ptr-22) () <br>_Gets a mutable pointer to the underlying user-defined state partial._  |
|  [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md#function-userdefinedstatepartial-15) | [**operator\***](#function-operator) (const Unitless & scalar) const<br>_Multiplies the_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _by a scalar._ |
|  [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) | [**operator\***](#function-operator_1) (const Time & time) const<br>_Multiplies the_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _by Time to produce a_[_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _._ |
|  [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md#function-userdefinedstatepartial-15) & | [**operator\*=**](#function-operator_2) (const Unitless & scalar) <br>_Multiplies the_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _by a scalar in place._ |
|  [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md#function-userdefinedstatepartial-15) | [**operator+**](#function-operator_3) (const [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md#function-userdefinedstatepartial-15) & other) const<br>_Adds another_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _to this_[_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _._ |
|  [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md#function-userdefinedstatepartial-15) & | [**operator+=**](#function-operator_4) (const [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md#function-userdefinedstatepartial-15) & other) <br>_Adds another_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _to this_[_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _in place._ |
|  [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md#function-userdefinedstatepartial-15) | [**operator-**](#function-operator-) (const [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md#function-userdefinedstatepartial-15) & other) const<br>_Subtracts another_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _from this_[_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _._ |
|  [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md#function-userdefinedstatepartial-15) & | [**operator-=**](#function-operator-_1) (const [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md#function-userdefinedstatepartial-15) & other) <br>_Subtracts another_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _from this_[_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _in place._ |
|  [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md#function-userdefinedstatepartial-15) | [**operator/**](#function-operator_5) (const Unitless & scalar) const<br>_Divides the_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _by a scalar._ |
|  [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md#function-userdefinedstatepartial-15) & | [**operator/=**](#function-operator_6) (const Unitless & scalar) <br>_Divides the_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _by a scalar in place._ |
|  [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md#function-userdefinedstatepartial-15) & | [**operator=**](#function-operator_7) ([**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md#function-userdefinedstatepartial-15) && other) noexcept<br>_Move assignment operator for_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _._ |
|  [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md#function-userdefinedstatepartial-15) & | [**operator=**](#function-operator_8) (const [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md#function-userdefinedstatepartial-15) & other) <br>_Copy assignment operator for_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _._ |
|  [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md#function-userdefinedstatepartial-15) & | [**operator=**](#function-operator_9) (T && x) <br>_Assignment operator for user-defined partial types._  |
|  bool | [**operator==**](#function-operator_10) (const [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md#function-userdefinedstatepartial-15) & other) const<br>_Checks if two_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _instances are equal._ |




























## Public Functions Documentation




### function UserDefinedStatePartial [1/5]

_Default constructor that initializes with a NullUserDefinedStatePartial._ 
```C++
inline astrea::astro::UserDefinedStatePartial::UserDefinedStatePartial () 
```




<hr>



### function UserDefinedStatePartial [2/5]

_Constructs a_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _from a user-defined partial type._
```C++
template<IsGenericallyConstructableUserDefinedStatePartial T>
inline explicit astrea::astro::UserDefinedStatePartial::UserDefinedStatePartial (
    T && x
) 
```





**Template parameters:**


* `T` The type of the user-defined state partial. 



**Parameters:**


* `x` The user-defined state partial instance to wrap. 




        

<hr>



### function UserDefinedStatePartial [3/5]

_Copy constructor for_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _._
```C++
inline astrea::astro::UserDefinedStatePartial::UserDefinedStatePartial (
    const UserDefinedStatePartial & other
) 
```





**Parameters:**


* `other` The [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) instance to copy from. 




        

<hr>



### function UserDefinedStatePartial [4/5]

_Move constructor for_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _._
```C++
astrea::astro::UserDefinedStatePartial::UserDefinedStatePartial (
    UserDefinedStatePartial && other
) noexcept
```





**Parameters:**


* `other` The [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) instance to move from. 




        

<hr>



### function extract 

_Extracts a pointer to the underlying user-defined state partial of type T._ 
```C++
template<IsGenericallyConstructableUserDefinedStatePartial T>
inline const T * astrea::astro::UserDefinedStatePartial::extract () noexcept const
```





**Template parameters:**


* `T` The type of the user-defined state partial to extract. 



**Returns:**

const T\* Pointer to the underlying user-defined state partial if it matches type T, otherwise nullptr. 





        

<hr>



### function extract\_mutable\_reference 

_Extracts a mutable pointer to the underlying user-defined state partial of type T._ 
```C++
template<IsGenericallyConstructableUserDefinedStatePartial T>
inline T * astrea::astro::UserDefinedStatePartial::extract_mutable_reference () noexcept
```





**Template parameters:**


* `T` The type of the user-defined state partial to extract. 



**Returns:**

T\* Pointer to the underlying user-defined state partial if it matches type T, otherwise nullptr. 





        

<hr>



### function force\_to\_double\_vector 

_Forces the user-defined state partial to a vector of double values._ 
```C++
inline std::vector< double > astrea::astro::UserDefinedStatePartial::force_to_double_vector () const
```





**Returns:**

std::vector&lt;double&gt; Vector containing the user-defined state partial as double values. 





        

<hr>



### function from\_double\_vector 

_Mutates the user-defined state partial from a vector of double values._ 
```C++
inline UserDefinedStatePartial & astrea::astro::UserDefinedStatePartial::from_double_vector (
    const std::vector< double > & vec
) 
```





**Parameters:**


* `vec` The vector of double values to set the user-defined state partial from. 



**Returns:**

[**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md)& Reference to the current instance after mutation. 





        

<hr>



### function get\_name 

_Gets the name of the user-defined state partial type._ 
```C++
inline std::string astrea::astro::UserDefinedStatePartial::get_name () const
```





**Returns:**

std::string The name of the user-defined state partial type. 





        

<hr>



### function get\_ptr [1/2]

_Gets a pointer to the underlying user-defined state partial._ 
```C++
inline const void * astrea::astro::UserDefinedStatePartial::get_ptr () const
```





**Returns:**

const void\* Pointer to the underlying user-defined state partial. 





        

<hr>



### function get\_ptr [2/2]

_Gets a mutable pointer to the underlying user-defined state partial._ 
```C++
inline void * astrea::astro::UserDefinedStatePartial::get_ptr () 
```





**Returns:**

void\* Mutable pointer to the underlying user-defined state partial. 





        

<hr>



### function operator\* 

_Multiplies the_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _by a scalar._
```C++
inline UserDefinedStatePartial astrea::astro::UserDefinedStatePartial::operator* (
    const Unitless & scalar
) const
```





**Parameters:**


* `scalar` The scalar to multiply with. 



**Returns:**

[**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) The resulting [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) after multiplication. 





        

<hr>



### function operator\* 

_Multiplies the_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _by Time to produce a_[_**UserDefinedState**_](classastrea_1_1astro_1_1UserDefinedState.md) _._
```C++
inline UserDefinedState astrea::astro::UserDefinedStatePartial::operator* (
    const Time & time
) const
```





**Parameters:**


* `time` The time multiplier. 



**Returns:**

[**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) The resulting user-defined state. 





        

<hr>



### function operator\*= 

_Multiplies the_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _by a scalar in place._
```C++
inline UserDefinedStatePartial & astrea::astro::UserDefinedStatePartial::operator*= (
    const Unitless & scalar
) 
```





**Parameters:**


* `scalar` The scalar to multiply with. 



**Returns:**

[**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md)& Reference to the current [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) after multiplication. 





        

<hr>



### function operator+ 

_Adds another_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _to this_[_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _._
```C++
inline UserDefinedStatePartial astrea::astro::UserDefinedStatePartial::operator+ (
    const UserDefinedStatePartial & other
) const
```





**Parameters:**


* `other` The other [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) to add. 



**Returns:**

[**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) The resulting [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) after addition. 





        

<hr>



### function operator+= 

_Adds another_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _to this_[_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _in place._
```C++
inline UserDefinedStatePartial & astrea::astro::UserDefinedStatePartial::operator+= (
    const UserDefinedStatePartial & other
) 
```





**Parameters:**


* `other` The other [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) to add. 



**Returns:**

[**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md)& Reference to the current [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) after addition. 





        

<hr>



### function operator- 

_Subtracts another_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _from this_[_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _._
```C++
inline UserDefinedStatePartial astrea::astro::UserDefinedStatePartial::operator- (
    const UserDefinedStatePartial & other
) const
```





**Parameters:**


* `other` The other [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) to subtract. 



**Returns:**

[**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) The resulting [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) after subtraction. 





        

<hr>



### function operator-= 

_Subtracts another_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _from this_[_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _in place._
```C++
inline UserDefinedStatePartial & astrea::astro::UserDefinedStatePartial::operator-= (
    const UserDefinedStatePartial & other
) 
```





**Parameters:**


* `other` The other [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) to subtract. 



**Returns:**

[**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md)& Reference to the current [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) after subtraction. 





        

<hr>



### function operator/ 

_Divides the_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _by a scalar._
```C++
inline UserDefinedStatePartial astrea::astro::UserDefinedStatePartial::operator/ (
    const Unitless & scalar
) const
```





**Parameters:**


* `scalar` The scalar to divide by. 



**Returns:**

[**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) The resulting [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) after division. 





        

<hr>



### function operator/= 

_Divides the_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _by a scalar in place._
```C++
inline UserDefinedStatePartial & astrea::astro::UserDefinedStatePartial::operator/= (
    const Unitless & scalar
) 
```





**Parameters:**


* `scalar` The scalar to divide by. 



**Returns:**

[**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md)& Reference to the current [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) after division. 





        

<hr>



### function operator= 

_Move assignment operator for_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _._
```C++
UserDefinedStatePartial & astrea::astro::UserDefinedStatePartial::operator= (
    UserDefinedStatePartial && other
) noexcept
```





**Parameters:**


* `other` The [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) instance to move from. 



**Returns:**

[**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md)& Reference to the current instance after assignment. 





        

<hr>



### function operator= 

_Copy assignment operator for_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _._
```C++
inline UserDefinedStatePartial & astrea::astro::UserDefinedStatePartial::operator= (
    const UserDefinedStatePartial & other
) 
```





**Parameters:**


* `other` The [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) instance to copy from. 



**Returns:**

[**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md)& Reference to the current instance after assignment. 





        

<hr>



### function operator= 

_Assignment operator for user-defined partial types._ 
```C++
template<IsGenericallyConstructableUserDefinedStatePartial T>
inline UserDefinedStatePartial & astrea::astro::UserDefinedStatePartial::operator= (
    T && x
) 
```





**Template parameters:**


* `T` The type of the user-defined partial. 



**Parameters:**


* `x` The user-defined partial instance to assign from. 



**Returns:**

[**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md)& Reference to the current instance after assignment. 





        

<hr>



### function operator== 

_Checks if two_ [_**UserDefinedStatePartial**_](classastrea_1_1astro_1_1UserDefinedStatePartial.md) _instances are equal._
```C++
inline bool astrea::astro::UserDefinedStatePartial::operator== (
    const UserDefinedStatePartial & other
) const
```





**Parameters:**


* `other` The other [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) to compare with. 



**Returns:**

true if the two instances are equal, false otherwise. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/UserDefinedStatePartial.hpp`

