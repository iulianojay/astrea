

# Class astrea::astro::OrbitalElementsInterface

**template &lt;typename Derived\_T, typename... Elements\_T&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**OrbitalElementsInterface**](classastrea_1_1astro_1_1OrbitalElementsInterface.md)






















## Public Types

| Type | Name |
| ---: | :--- |
| typedef [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md)&lt; sizeof...(Elements\_T), 1, Elements\_T... &gt; | [**ArrayType**](#typedef-arraytype)  <br>_The underlying array type representing the orbital elements._  |
| typedef void | [**OrbitalElementsTag**](#typedef-orbitalelementstag)  <br>_Tag type used by_ IsOrbitalElementsImpl _concept detection._ |




















## Public Functions

| Type | Name |
| ---: | :--- |
|  constexpr | [**OrbitalElementsInterface**](#function-orbitalelementsinterface-14) () = default<br>_Default constructor for_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _._ |
|  constexpr | [**OrbitalElementsInterface**](#function-orbitalelementsinterface-24) (const Elements\_T &... elements) <br>_Constructor for_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _with specified elements._ |
|  constexpr | [**OrbitalElementsInterface**](#function-orbitalelementsinterface-34) (const [**ArrayType**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#typedef-arraytype) & elements) <br>_Constructor for_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _with an existing array of elements._ |
|  constexpr | [**OrbitalElementsInterface**](#function-orbitalelementsinterface-44) ([**ArrayType**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#typedef-arraytype) && elements) <br>_Constructor for_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _by moving an existing array of elements._ |
|  auto | [**dot**](#function-dot) (const Derived\_U & other) const<br>_Dot product between compatible Derived\_Ts._  |
|  auto | [**force\_to\_double\_vector**](#function-force_to_double_vector) () const<br>_Flatten the Derived\_T to a 1D vector of doubles._  |
|  auto | [**force\_to\_element\_array**](#function-force_to_element_array) () const<br>_Convert the Derived\_T to a raw_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |
|  [**ArrayType::TupleType**](structastrea_1_1astro_1_1ElementMatrix.md#typedef-tupletype) | [**force\_to\_tuple**](#function-force_to_tuple) () const<br>_Convert the Derived\_T to a raw tuple._  |
|  auto & | [**get**](#function-get-12) () <br>_Access an element of the array by its flat index._  |
|  const auto & | [**get**](#function-get-22) () const<br>_Access an element of the array by its flat index (const version)._  |
|  Derived\_T | [**interpolate**](#function-interpolate) (const Time & thisTime, const Time & otherTime, const Derived\_T & other, const Time & targetTime) const<br>_Interpolates between two_ [_**OrbitalElementsInterface**_](classastrea_1_1astro_1_1OrbitalElementsInterface.md) _states at a given time._ |
|  Derived\_T | [**operator\***](#function-operator) (const T & scalar) const<br>_Inequality comparison between equivalent Derived\_Ts._  |
|  auto | [**operator\***](#function-operator_1) (const T & scalar) const<br> |
|  Derived\_T & | [**operator\*=**](#function-operator_2) (const T & scalar) <br>_Multiplication assignment by a scalar._  |
|  Derived\_T | [**operator+**](#function-operator_3) (const Derived\_U & other) const<br>_Addition between equivalent Derived\_Ts._  |
|  Derived\_T & | [**operator+=**](#function-operator_4) (const Derived\_U & other) <br>_Addition assignment between equivalent Derived\_Ts._  |
|  Derived\_T | [**operator-**](#function-operator-) () const<br>_Unary negation of the Derived\_T._  |
|  Derived\_T | [**operator-**](#function-operator-_1) (const Derived\_U & other) const<br>_Subtraction between equivalent Derived\_Ts._  |
|  Derived\_T & | [**operator-=**](#function-operator-_2) (const Derived\_U & other) <br>_Subtraction assignment between equivalent Derived\_Ts._  |
|  Derived\_T | [**operator/**](#function-operator_5) (const T & scalar) const<br>_Division by a scalar._  |
|  auto | [**operator/**](#function-operator_6) (const T & scalar) const<br> |
|  Derived\_T & | [**operator/=**](#function-operator_7) (const T & scalar) <br>_Division assignment by a scalar._  |
|  Derived\_T & | [**operator=**](#function-operator_8) (const Derived\_T & other) <br>_Copy assignment operator for the Derived\_T._  |
|  Derived\_T & | [**operator=**](#function-operator_9) (Derived\_T && other) noexcept<br>_Move assignment operator for the Derived\_T._  |
|  Derived\_T & | [**operator=**](#function-operator_10) (const Derived\_U & other) <br>_Copy assignment operator for compatible Derived\_Ts._  |
|  Derived\_T & | [**operator=**](#function-operator_11) (Derived\_U && other) noexcept<br>_Move assignment operator for compatible Derived\_Ts._  |
|  auto | [**transpose**](#function-transpose) () const<br>_Transpose of the Derived\_T._  |
| virtual constexpr | [**~OrbitalElementsInterface**](#function-orbitalelementsinterface) () = default<br>_Virtual destructor for_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _._ |


## Public Static Functions

| Type | Name |
| ---: | :--- |
|  Derived\_T | [**from\_double\_vector**](#function-from_double_vector) (const std::vector&lt; double &gt; & vec) <br>_Create a Derived\_T from a std::vector of doubles._  |






## Protected Attributes

| Type | Name |
| ---: | :--- |
|  [**ArrayType**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#typedef-arraytype) | [**\_elements**](#variable-_elements)  <br>_The underlying Derived\_T representing the orbital elements._  |




















## Public Types Documentation




### typedef ArrayType 

_The underlying array type representing the orbital elements._ 
```C++
using astrea::astro::OrbitalElementsInterface< Derived_T, Elements_T >::ArrayType =  ElementMatrix<sizeof...(Elements_T), 1, Elements_T...>;
```




<hr>



### typedef OrbitalElementsTag 

_Tag type used by_ IsOrbitalElementsImpl _concept detection._
```C++
using astrea::astro::OrbitalElementsInterface< Derived_T, Elements_T >::OrbitalElementsTag =  void;
```




<hr>
## Public Functions Documentation




### function OrbitalElementsInterface [1/4]

_Default constructor for_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _._
```C++
inline constexpr astrea::astro::OrbitalElementsInterface::OrbitalElementsInterface () = default
```



Initializes the [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) with default values. 


        

<hr>



### function OrbitalElementsInterface [2/4]

_Constructor for_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _with specified elements._
```C++
inline constexpr astrea::astro::OrbitalElementsInterface::OrbitalElementsInterface (
    const Elements_T &... elements
) 
```





**Parameters:**


* `elements` The elements to initialize the [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) with. 




        

<hr>



### function OrbitalElementsInterface [3/4]

_Constructor for_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _with an existing array of elements._
```C++
inline constexpr astrea::astro::OrbitalElementsInterface::OrbitalElementsInterface (
    const ArrayType & elements
) 
```





**Parameters:**


* `elements` The array of elements to initialize the [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) with. 




        

<hr>



### function OrbitalElementsInterface [4/4]

_Constructor for_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _by moving an existing array of elements._
```C++
inline constexpr astrea::astro::OrbitalElementsInterface::OrbitalElementsInterface (
    ArrayType && elements
) 
```





**Parameters:**


* `elements` The array of elements to move into the [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md). 




        

<hr>



### function dot 

_Dot product between compatible Derived\_Ts._ 
```C++
template<typename Derived_U>
inline auto astrea::astro::OrbitalElementsInterface::dot (
    const Derived_U & other
) const
```





**Template parameters:**


* `n_row_u` The number of rows in the other array. 
* `n_col_u` The number of columns in the other array. 
* `elements_u` The types of the elements in the other array. 



**Parameters:**


* `other` The other Derived\_T to compute the dot product with. 



**Returns:**

The result of the dot product. 





        

<hr>



### function force\_to\_double\_vector 

_Flatten the Derived\_T to a 1D vector of doubles._ 
```C++
inline auto astrea::astro::OrbitalElementsInterface::force_to_double_vector () const
```





**Returns:**

A std::vector&lt;double&gt; representing the flattened version of the original array. 





        

<hr>



### function force\_to\_element\_array 

_Convert the Derived\_T to a raw_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._
```C++
inline auto astrea::astro::OrbitalElementsInterface::force_to_element_array () const
```





**Returns:**

An [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) containing the elements of the array. 





        

<hr>



### function force\_to\_tuple 

_Convert the Derived\_T to a raw tuple._ 
```C++
inline ArrayType::TupleType astrea::astro::OrbitalElementsInterface::force_to_tuple () const
```





**Returns:**

A tuple containing the elements of the array. 





        

<hr>



### function get [1/2]

_Access an element of the array by its flat index._ 
```C++
template<std::size_t idx>
inline auto & astrea::astro::OrbitalElementsInterface::get () 
```





**Template parameters:**


* `idx` The flat index of the element to access. 



**Returns:**

The element at the specified index. 





        

<hr>



### function get [2/2]

_Access an element of the array by its flat index (const version)._ 
```C++
template<std::size_t idx>
inline const auto & astrea::astro::OrbitalElementsInterface::get () const
```





**Template parameters:**


* `idx` The flat index of the element to access. 



**Returns:**

The element at the specified index. 





        

<hr>



### function interpolate 

_Interpolates between two_ [_**OrbitalElementsInterface**_](classastrea_1_1astro_1_1OrbitalElementsInterface.md) _states at a given time._
```C++
inline Derived_T astrea::astro::OrbitalElementsInterface::interpolate (
    const Time & thisTime,
    const Time & otherTime,
    const Derived_T & other,
    const Time & targetTime
) const
```





**Parameters:**


* `thisTime` Time of the current state 
* `otherTime` Time of the other state 
* `other` Other [**OrbitalElementsInterface**](classastrea_1_1astro_1_1OrbitalElementsInterface.md) state to interpolate with 
* `targetTime` Target time for interpolation 



**Returns:**

[**OrbitalElementsInterface**](classastrea_1_1astro_1_1OrbitalElementsInterface.md) Interpolated [**OrbitalElementsInterface**](classastrea_1_1astro_1_1OrbitalElementsInterface.md) state at the target time. 





        

<hr>



### function operator\* 

_Inequality comparison between equivalent Derived\_Ts._ 
```C++
template<typename T>
inline Derived_T astrea::astro::OrbitalElementsInterface::operator* (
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



### function operator\* 

```C++
template<typename T>
inline auto astrea::astro::OrbitalElementsInterface::operator* (
    const T & scalar
) const
```




<hr>



### function operator\*= 

_Multiplication assignment by a scalar._ 
```C++
template<typename T>
inline Derived_T & astrea::astro::OrbitalElementsInterface::operator*= (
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

_Addition between equivalent Derived\_Ts._ 
```C++
template<typename Derived_U>
inline Derived_T astrea::astro::OrbitalElementsInterface::operator+ (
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

_Addition assignment between equivalent Derived\_Ts._ 
```C++
template<typename Derived_U>
inline Derived_T & astrea::astro::OrbitalElementsInterface::operator+= (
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

_Unary negation of the Derived\_T._ 
```C++
inline Derived_T astrea::astro::OrbitalElementsInterface::operator- () const
```





**Returns:**

A new Derived\_T with all elements negated. 





        

<hr>



### function operator- 

_Subtraction between equivalent Derived\_Ts._ 
```C++
template<typename Derived_U>
inline Derived_T astrea::astro::OrbitalElementsInterface::operator- (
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

_Subtraction assignment between equivalent Derived\_Ts._ 
```C++
template<typename Derived_U>
inline Derived_T & astrea::astro::OrbitalElementsInterface::operator-= (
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
template<typename T>
inline Derived_T astrea::astro::OrbitalElementsInterface::operator/ (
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



### function operator/ 

```C++
template<typename T>
inline auto astrea::astro::OrbitalElementsInterface::operator/ (
    const T & scalar
) const
```




<hr>



### function operator/= 

_Division assignment by a scalar._ 
```C++
template<typename T>
inline Derived_T & astrea::astro::OrbitalElementsInterface::operator/= (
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
inline Derived_T & astrea::astro::OrbitalElementsInterface::operator= (
    const Derived_T & other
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
inline Derived_T & astrea::astro::OrbitalElementsInterface::operator= (
    Derived_T && other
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
template<typename Derived_U>
inline Derived_T & astrea::astro::OrbitalElementsInterface::operator= (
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
template<typename Derived_U>
inline Derived_T & astrea::astro::OrbitalElementsInterface::operator= (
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



### function transpose 

_Transpose of the Derived\_T._ 
```C++
inline auto astrea::astro::OrbitalElementsInterface::transpose () const
```





**Returns:**

A new Derived\_T representing the transpose of the original array. 





        

<hr>



### function ~OrbitalElementsInterface 

_Virtual destructor for_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _._
```C++
inline virtual constexpr astrea::astro::OrbitalElementsInterface::~OrbitalElementsInterface () = default
```




<hr>
## Public Static Functions Documentation




### function from\_double\_vector 

_Create a Derived\_T from a std::vector of doubles._ 
```C++
static inline Derived_T astrea::astro::OrbitalElementsInterface::from_double_vector (
    const std::vector< double > & vec
) 
```





**Parameters:**


* `vec` The std::vector&lt;double&gt; to convert. 



**Returns:**

A new Derived\_T representing the elements in the vector. 





        

<hr>
## Protected Attributes Documentation




### variable \_elements 

_The underlying Derived\_T representing the orbital elements._ 
```C++
ArrayType astrea::astro::OrbitalElementsInterface< Derived_T, Elements_T >::_elements;
```




<hr>## Friends Documentation





### friend operator== 

_Equality comparison between equal Derived\_Ts._ 
```C++
inline bool astrea::astro::OrbitalElementsInterface::operator== (
    const Derived_T & lhs,
    const Derived_T & rhs
) 
```



Use a hidden-friend non-member to avoid C++20 rewritten-member ambiguity warnings with `x == y`. 


        

<hr>



### friend operator== 

_Equality comparison between equivalent orbital element types._ 
```C++
template<typename Derived_U>
inline bool astrea::astro::OrbitalElementsInterface::operator== (
    const Derived_T & lhs,
    const Derived_U & rhs
) 
```



Use a hidden-friend non-member to keep direct comparability without member-operator rewrite ambiguity. 


        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/framework/OrbitalElementsInterface.hpp`

