

# Class astrea::astro::AngularElementsInterface

**template &lt;typename Derived\_T, IsCelestialBody auto \_body\_, typename... Elements\_T&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**AngularElementsInterface**](classastrea_1_1astro_1_1AngularElementsInterface.md)






















## Public Types

| Type | Name |
| ---: | :--- |
| typedef void | [**AngularElementsTag**](#typedef-angularelementstag)  <br>_Tag type used by_ IsAngularElementsImpl _concept detection._ |
| typedef [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md)&lt; sizeof...(Elements\_T), 1, Elements\_T... &gt; | [**ArrayType**](#typedef-arraytype)  <br>_The underlying array type representing the orbital elements._  |






## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  auto | [**\_fixed\_frame\_**](#variable-_fixed_frame_)   = `[**get\_body\_fixed\_frame**](namespaceastrea_1_1astro.md#function-get_body_fixed_frame)&lt;\_body\_&gt;()`<br>_Body-fixed rotating frame._  |
|  auto | [**\_icrf\_frame\_**](#variable-_icrf_frame_)   = `make\_frame(\_body\_, [**axes::icrf**](structastrea_1_1astro_1_1axes_1_1icrf.md))`<br>_Inertial frame for the body._  |
|  auto | [**body**](#variable-body)   = `\_body\_`<br>_The central body of this angular element set._  |














## Public Functions

| Type | Name |
| ---: | :--- |
|  constexpr | [**AngularElementsInterface**](#function-angularelementsinterface-17) () = default<br>_Default constructor for AngularElements._  |
|  constexpr | [**AngularElementsInterface**](#function-angularelementsinterface-27) (const Elements\_T &... elements) <br>_Constructor for AngularElements with specified elements._  |
|  constexpr | [**AngularElementsInterface**](#function-angularelementsinterface-37) (const [**ArrayType**](classastrea_1_1astro_1_1AngularElementsInterface.md#typedef-arraytype) & elements) <br>_Constructor for AngularElements with an existing array of elements._  |
|  constexpr | [**AngularElementsInterface**](#function-angularelementsinterface-47) ([**ArrayType**](classastrea_1_1astro_1_1AngularElementsInterface.md#typedef-arraytype) && elements) <br>_Constructor for AngularElements by moving an existing array of elements._  |
|   | [**AngularElementsInterface**](#function-angularelementsinterface-57) (const [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; \_frame\_ &gt; & r, const [**Date**](classastrea_1_1astro_1_1Date.md) & date) <br>_Constructor for Derived\_T from any inertial radius vector centred on the same body._  |
|   | [**AngularElementsInterface**](#function-angularelementsinterface-67) (const [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; [**\_fixed\_frame\_**](classastrea_1_1astro_1_1AngularElementsInterface.md#variable-_fixed_frame_) &gt; & r) <br>_Constructor for Derived\_T from a body-fixed radius vector._  |
|   | [**AngularElementsInterface**](#function-angularelementsinterface-77) (const T & elements, const [**Date**](classastrea_1_1astro_1_1Date.md) & date) <br>_Constructor for Derived\_T from orbital elements._  |
|  auto | [**dot**](#function-dot) (const Derived\_U & other) const<br>_Dot product between compatible Derived\_Ts._  |
|  auto | [**force\_to\_double\_vector**](#function-force_to_double_vector) () const<br>_Flatten the Derived\_T to a 1D vector of doubles._  |
|  auto | [**force\_to\_element\_array**](#function-force_to_element_array) () const<br>_Convert the Derived\_T to a raw_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |
|  [**ArrayType::TupleType**](structastrea_1_1astro_1_1ElementMatrix.md#typedef-tupletype) | [**force\_to\_tuple**](#function-force_to_tuple) () const<br>_Convert the Derived\_T to a raw tuple._  |
|  auto & | [**get**](#function-get-12) () <br>_Access an element of the array by its flat index._  |
|  const auto & | [**get**](#function-get-22) () const<br>_Access an element of the array by its flat index (const version)._  |
|  [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; [**\_fixed\_frame\_**](classastrea_1_1astro_1_1AngularElementsInterface.md#variable-_fixed_frame_) &gt; | [**get\_position**](#function-get_position-12) () const<br>_Converts the Derived\_T state to a body-fixed radius vector._  |
|  [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; [**\_icrf\_frame\_**](classastrea_1_1astro_1_1AngularElementsInterface.md#variable-_icrf_frame_) &gt; | [**get\_position**](#function-get_position-22) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) const<br>_Converts the Derived\_T state to an inertial radius vector._  |
|  Derived\_T | [**interpolate**](#function-interpolate) (const Time & thisTime, const Time & otherTime, const Derived\_T & other, const Time & targetTime) const<br>_Interpolates between two_ [_**AngularElementsInterface**_](classastrea_1_1astro_1_1AngularElementsInterface.md) _states at a given time._ |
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
| virtual constexpr | [**~AngularElementsInterface**](#function-angularelementsinterface) () = default<br>_Virtual destructor for AngularElements._  |


## Public Static Functions

| Type | Name |
| ---: | :--- |
|  Derived\_T | [**from\_double\_vector**](#function-from_double_vector) (const std::vector&lt; double &gt; & vec) <br>_Create a Derived\_T from a std::vector of doubles._  |






## Protected Attributes

| Type | Name |
| ---: | :--- |
|  [**ArrayType**](classastrea_1_1astro_1_1AngularElementsInterface.md#typedef-arraytype) | [**\_elements**](#variable-_elements)  <br>_The underlying Derived\_T representing the orbital elements._  |




















## Public Types Documentation




### typedef AngularElementsTag 

_Tag type used by_ IsAngularElementsImpl _concept detection._
```C++
using astrea::astro::AngularElementsInterface< Derived_T, _body_, Elements_T >::AngularElementsTag =  void;
```




<hr>



### typedef ArrayType 

_The underlying array type representing the orbital elements._ 
```C++
using astrea::astro::AngularElementsInterface< Derived_T, _body_, Elements_T >::ArrayType =  ElementMatrix<sizeof...(Elements_T), 1, Elements_T...>;
```




<hr>
## Public Static Attributes Documentation




### variable \_fixed\_frame\_ 

_Body-fixed rotating frame._ 
```C++
auto astrea::astro::AngularElementsInterface< Derived_T, _body_, Elements_T >::_fixed_frame_;
```




<hr>



### variable \_icrf\_frame\_ 

_Inertial frame for the body._ 
```C++
auto astrea::astro::AngularElementsInterface< Derived_T, _body_, Elements_T >::_icrf_frame_;
```




<hr>



### variable body 

_The central body of this angular element set._ 
```C++
auto astrea::astro::AngularElementsInterface< Derived_T, _body_, Elements_T >::body;
```




<hr>
## Public Functions Documentation




### function AngularElementsInterface [1/7]

_Default constructor for AngularElements._ 
```C++
inline constexpr astrea::astro::AngularElementsInterface::AngularElementsInterface () = default
```



Initializes the AngularElements with default values. 


        

<hr>



### function AngularElementsInterface [2/7]

_Constructor for AngularElements with specified elements._ 
```C++
inline constexpr astrea::astro::AngularElementsInterface::AngularElementsInterface (
    const Elements_T &... elements
) 
```





**Parameters:**


* `elements` The elements to initialize the AngularElements with. 




        

<hr>



### function AngularElementsInterface [3/7]

_Constructor for AngularElements with an existing array of elements._ 
```C++
inline constexpr astrea::astro::AngularElementsInterface::AngularElementsInterface (
    const ArrayType & elements
) 
```





**Parameters:**


* `elements` The array of elements to initialize the AngularElements with. 




        

<hr>



### function AngularElementsInterface [4/7]

_Constructor for AngularElements by moving an existing array of elements._ 
```C++
inline constexpr astrea::astro::AngularElementsInterface::AngularElementsInterface (
    ArrayType && elements
) 
```





**Parameters:**


* `elements` The array of elements to move into the AngularElements. 




        

<hr>



### function AngularElementsInterface [5/7]

_Constructor for Derived\_T from any inertial radius vector centred on the same body._ 
```C++
template<auto _frame_>
inline astrea::astro::AngularElementsInterface::AngularElementsInterface (
    const RadiusVector < _frame_ > & r,
    const Date & date
) 
```



Accepts any frame whose origin matches _body_ and whose axis is the ICRF axis.




**Template parameters:**


* `_frame_` The inertial frame of the radius vector. 



**Parameters:**


* `r` Radius vector in an ICRF-axis frame centred on the body. 
* `date` [**Date**](classastrea_1_1astro_1_1Date.md) for the frame transformation. 




        

<hr>



### function AngularElementsInterface [6/7]

_Constructor for Derived\_T from a body-fixed radius vector._ 
```C++
inline astrea::astro::AngularElementsInterface::AngularElementsInterface (
    const RadiusVector < _fixed_frame_ > & r
) 
```





**Parameters:**


* `r` Radius vector in the body-fixed frame 




        

<hr>



### function AngularElementsInterface [7/7]

_Constructor for Derived\_T from orbital elements._ 
```C++
template<IsOrbitalElements T>
inline astrea::astro::AngularElementsInterface::AngularElementsInterface (
    const T & elements,
    const Date & date
) 
```





**Parameters:**


* `elements` Orbital elements 
* `date` [**Date**](classastrea_1_1astro_1_1Date.md) for the frame transformation 




        

<hr>



### function dot 

_Dot product between compatible Derived\_Ts._ 
```C++
template<typename Derived_U>
inline auto astrea::astro::AngularElementsInterface::dot (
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
inline auto astrea::astro::AngularElementsInterface::force_to_double_vector () const
```





**Returns:**

A std::vector&lt;double&gt; representing the flattened version of the original array. 





        

<hr>



### function force\_to\_element\_array 

_Convert the Derived\_T to a raw_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._
```C++
inline auto astrea::astro::AngularElementsInterface::force_to_element_array () const
```





**Returns:**

An [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) containing the elements of the array. 





        

<hr>



### function force\_to\_tuple 

_Convert the Derived\_T to a raw tuple._ 
```C++
inline ArrayType::TupleType astrea::astro::AngularElementsInterface::force_to_tuple () const
```





**Returns:**

A tuple containing the elements of the array. 





        

<hr>



### function get [1/2]

_Access an element of the array by its flat index._ 
```C++
template<std::size_t idx>
inline auto & astrea::astro::AngularElementsInterface::get () 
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
inline const auto & astrea::astro::AngularElementsInterface::get () const
```





**Template parameters:**


* `idx` The flat index of the element to access. 



**Returns:**

The element at the specified index. 





        

<hr>



### function get\_position [1/2]

_Converts the Derived\_T state to a body-fixed radius vector._ 
```C++
inline RadiusVector < _fixed_frame_ > astrea::astro::AngularElementsInterface::get_position () const
```




<hr>



### function get\_position [2/2]

_Converts the Derived\_T state to an inertial radius vector._ 
```C++
inline RadiusVector < _icrf_frame_ > astrea::astro::AngularElementsInterface::get_position (
    const Date & date
) const
```





**Parameters:**


* `date` [**Date**](classastrea_1_1astro_1_1Date.md) for the frame transformation 




        

<hr>



### function interpolate 

_Interpolates between two_ [_**AngularElementsInterface**_](classastrea_1_1astro_1_1AngularElementsInterface.md) _states at a given time._
```C++
inline Derived_T astrea::astro::AngularElementsInterface::interpolate (
    const Time & thisTime,
    const Time & otherTime,
    const Derived_T & other,
    const Time & targetTime
) const
```





**Parameters:**


* `thisTime` Time of the current state 
* `otherTime` Time of the other state 
* `other` Other [**AngularElementsInterface**](classastrea_1_1astro_1_1AngularElementsInterface.md) state to interpolate with 
* `targetTime` Target time for interpolation 



**Returns:**

[**AngularElementsInterface**](classastrea_1_1astro_1_1AngularElementsInterface.md) Interpolated [**AngularElementsInterface**](classastrea_1_1astro_1_1AngularElementsInterface.md) state at the target time. 





        

<hr>



### function operator\* 

_Inequality comparison between equivalent Derived\_Ts._ 
```C++
template<typename T>
inline Derived_T astrea::astro::AngularElementsInterface::operator* (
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
inline auto astrea::astro::AngularElementsInterface::operator* (
    const T & scalar
) const
```




<hr>



### function operator\*= 

_Multiplication assignment by a scalar._ 
```C++
template<typename T>
inline Derived_T & astrea::astro::AngularElementsInterface::operator*= (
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
inline Derived_T astrea::astro::AngularElementsInterface::operator+ (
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
inline Derived_T & astrea::astro::AngularElementsInterface::operator+= (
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
inline Derived_T astrea::astro::AngularElementsInterface::operator- () const
```





**Returns:**

A new Derived\_T with all elements negated. 





        

<hr>



### function operator- 

_Subtraction between equivalent Derived\_Ts._ 
```C++
template<typename Derived_U>
inline Derived_T astrea::astro::AngularElementsInterface::operator- (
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
inline Derived_T & astrea::astro::AngularElementsInterface::operator-= (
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
inline Derived_T astrea::astro::AngularElementsInterface::operator/ (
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
inline auto astrea::astro::AngularElementsInterface::operator/ (
    const T & scalar
) const
```




<hr>



### function operator/= 

_Division assignment by a scalar._ 
```C++
template<typename T>
inline Derived_T & astrea::astro::AngularElementsInterface::operator/= (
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
inline Derived_T & astrea::astro::AngularElementsInterface::operator= (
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
inline Derived_T & astrea::astro::AngularElementsInterface::operator= (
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
inline Derived_T & astrea::astro::AngularElementsInterface::operator= (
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
inline Derived_T & astrea::astro::AngularElementsInterface::operator= (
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
inline auto astrea::astro::AngularElementsInterface::transpose () const
```





**Returns:**

A new Derived\_T representing the transpose of the original array. 





        

<hr>



### function ~AngularElementsInterface 

_Virtual destructor for AngularElements._ 
```C++
inline virtual constexpr astrea::astro::AngularElementsInterface::~AngularElementsInterface () = default
```




<hr>
## Public Static Functions Documentation




### function from\_double\_vector 

_Create a Derived\_T from a std::vector of doubles._ 
```C++
static inline Derived_T astrea::astro::AngularElementsInterface::from_double_vector (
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
ArrayType astrea::astro::AngularElementsInterface< Derived_T, _body_, Elements_T >::_elements;
```




<hr>## Friends Documentation





### friend operator== 

_Equality comparison between equal Derived\_Ts._ 
```C++
inline bool astrea::astro::AngularElementsInterface::operator== (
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
inline bool astrea::astro::AngularElementsInterface::operator== (
    const Derived_T & lhs,
    const Derived_U & rhs
) 
```



Use a hidden-friend non-member to keep direct comparability without member-operator rewrite ambiguity. 


        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/framework/AngularElementsInterface.hpp`

