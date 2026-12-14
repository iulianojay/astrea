

# Struct astrea::astro::JacobianBaseImpl&lt; Derived\_T, ElementMatrix&lt; \_size\_, \_size\_, Elements\_T... &gt; &gt;

**template &lt;typename Derived\_T, std::size\_t \_size\_, typename... Elements\_T&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**JacobianBaseImpl&lt; Derived\_T, ElementMatrix&lt; \_size\_, \_size\_, Elements\_T... &gt; &gt;**](structastrea_1_1astro_1_1JacobianBaseImpl_3_01Derived__T_00_01ElementMatrix_3_01__size___00_01__7102800b785b6121974294023b502ee5.md)






















## Public Types

| Type | Name |
| ---: | :--- |
| typedef [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md)&lt; \_size\_, \_size\_, Elements\_T... &gt; | [**MatrixType**](#typedef-matrixtype)  <br>_The underlying array type representing the JACOBIAN._  |






## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  std::size\_t | [**size**](#variable-size)   = `\_size\_`<br>_The width of the matrix._  |














## Public Functions

| Type | Name |
| ---: | :--- |
|  constexpr | [**JacobianBaseImpl**](#function-jacobianbaseimpl-13) () = default<br>_Default constructor for_ [_**JacobianBaseImpl**_](structastrea_1_1astro_1_1JacobianBaseImpl.md) _._ |
|  constexpr | [**JacobianBaseImpl**](#function-jacobianbaseimpl-23) (const Elements\_T &... elements) <br>_Constructor for_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _with specified elements._ |
|  constexpr | [**JacobianBaseImpl**](#function-jacobianbaseimpl-33) (const [**MatrixType**](structastrea_1_1astro_1_1JacobianBaseImpl_3_01Derived__T_00_01ElementMatrix_3_01__size___00_01__7102800b785b6121974294023b502ee5.md#typedef-matrixtype) & elements) <br>_Constructor for_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _with an_[_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |
|  auto | [**force\_to\_double\_vector**](#function-force_to_double_vector) () const<br>_Flatten the Derived\_T to a 1D vector of doubles._  |
|  auto | [**force\_to\_element\_matrix**](#function-force_to_element_matrix) () const<br>_Convert the Derived\_T to a raw_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |
|  auto | [**force\_to\_tuple**](#function-force_to_tuple) () const<br>_Convert the Derived\_T to a raw tuple._  |
|  auto & | [**get**](#function-get-14) () <br>_Access an element of the array by its flat index._  |
|  const auto & | [**get**](#function-get-24) () const<br>_Access an element of the array by its flat index (const version)._  |
|  auto & | [**get**](#function-get-34) () <br>_Access an element of the Derived\_T by its row and column indices._  |
|  const auto & | [**get**](#function-get-44) () const<br> |
|  auto | [**get\_col**](#function-get_col) () const<br>_Access a column of the Derived\_T by its index._  |
|  auto | [**get\_row**](#function-get_row) () const<br>_Access a row of the Derived\_T by its index._  |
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
| virtual constexpr | [**~JacobianBaseImpl**](#function-jacobianbaseimpl) () = default<br>_Virtual destructor for_ [_**JacobianBaseImpl**_](structastrea_1_1astro_1_1JacobianBaseImpl.md) _._ |








## Protected Attributes

| Type | Name |
| ---: | :--- |
|  [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md)&lt; \_size\_, \_size\_, Elements\_T... &gt; | [**\_elements**](#variable-_elements)  <br>_The underlying Derived\_T representing the jacobian._  |




















## Public Types Documentation




### typedef MatrixType 

_The underlying array type representing the JACOBIAN._ 
```C++
using astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::MatrixType =  ElementMatrix<_size_, _size_, Elements_T...>;
```




<hr>
## Public Static Attributes Documentation




### variable size 

_The width of the matrix._ 
```C++
std::size_t astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::size;
```




<hr>
## Public Functions Documentation




### function JacobianBaseImpl [1/3]

_Default constructor for_ [_**JacobianBaseImpl**_](structastrea_1_1astro_1_1JacobianBaseImpl.md) _._
```C++
inline constexpr astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::JacobianBaseImpl () = default
```




<hr>



### function JacobianBaseImpl [2/3]

_Constructor for_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _with specified elements._
```C++
inline constexpr astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::JacobianBaseImpl (
    const Elements_T &... elements
) 
```





**Parameters:**


* `elements` The elements to initialize the [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) with. 




        

<hr>



### function JacobianBaseImpl [3/3]

_Constructor for_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _with an_[_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._
```C++
inline constexpr astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::JacobianBaseImpl (
    const MatrixType & elements
) 
```





**Parameters:**


* `elements` The [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) to initialize the [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) with. 




        

<hr>



### function force\_to\_double\_vector 

_Flatten the Derived\_T to a 1D vector of doubles._ 
```C++
inline auto astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::force_to_double_vector () const
```





**Returns:**

A std::vector&lt;double&gt; representing the flattened version of the original matrix. 





        

<hr>



### function force\_to\_element\_matrix 

_Convert the Derived\_T to a raw_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._
```C++
inline auto astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::force_to_element_matrix () const
```





**Returns:**

An [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) containing the elements of the matrix. 





        

<hr>



### function force\_to\_tuple 

_Convert the Derived\_T to a raw tuple._ 
```C++
inline auto astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::force_to_tuple () const
```





**Returns:**

A tuple containing the elements of the matrix. 





        

<hr>



### function get [1/4]

_Access an element of the array by its flat index._ 
```C++
template<std::size_t idx>
inline auto & astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::get () 
```





**Template parameters:**


* `idx` The flat index of the element to access. 



**Returns:**

The element at the specified index. 





        

<hr>



### function get [2/4]

_Access an element of the array by its flat index (const version)._ 
```C++
template<std::size_t idx>
inline const auto & astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::get () const
```





**Template parameters:**


* `idx` The flat index of the element to access. 



**Returns:**

The element at the specified index. 





        

<hr>



### function get [3/4]

_Access an element of the Derived\_T by its row and column indices._ 
```C++
template<std::size_t row, std::size_t col>
inline auto & astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::get () 
```





**Template parameters:**


* `row` The row index of the element. 
* `col` The column index of the element. 



**Returns:**

A reference to the element at the specified row and column. 





        

<hr>



### function get [4/4]

```C++
template<std::size_t row, std::size_t col>
inline const auto & astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::get () const
```




<hr>



### function get\_col 

_Access a column of the Derived\_T by its index._ 
```C++
template<std::size_t col>
inline auto astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::get_col () const
```





**Template parameters:**


* `col` The index of the column to access. 



**Returns:**

A new [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) representing the specified column. 





        

<hr>



### function get\_row 

_Access a row of the Derived\_T by its index._ 
```C++
template<std::size_t row>
inline auto astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::get_row () const
```





**Template parameters:**


* `row` The index of the row to access. 



**Returns:**

A new [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) representing the specified row. 





        

<hr>



### function operator\* 

_Inequality comparison between equivalent Derived\_Ts._ 
```C++
template<typename T>
inline Derived_T astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator* (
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
inline auto astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator* (
    const T & scalar
) const
```




<hr>



### function operator\*= 

_Multiplication assignment by a scalar._ 
```C++
template<typename T>
inline Derived_T & astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator*= (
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
inline Derived_T astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator+ (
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
inline Derived_T & astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator+= (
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
inline Derived_T astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator- () const
```





**Returns:**

A new Derived\_T with all elements negated. 





        

<hr>



### function operator- 

_Subtraction between equivalent Derived\_Ts._ 
```C++
template<typename Derived_U>
inline Derived_T astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator- (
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
inline Derived_T & astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator-= (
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
inline Derived_T astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator/ (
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
inline auto astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator/ (
    const T & scalar
) const
```




<hr>



### function operator/= 

_Division assignment by a scalar._ 
```C++
template<typename T>
inline Derived_T & astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator/= (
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
inline Derived_T & astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator= (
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
inline Derived_T & astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator= (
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
inline Derived_T & astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator= (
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
inline Derived_T & astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator= (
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
inline auto astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::transpose () const
```





**Returns:**

A new Derived\_T representing the transpose of the original array. 





        

<hr>



### function ~JacobianBaseImpl 

_Virtual destructor for_ [_**JacobianBaseImpl**_](structastrea_1_1astro_1_1JacobianBaseImpl.md) _._
```C++
inline virtual constexpr astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::~JacobianBaseImpl () = default
```




<hr>
## Protected Attributes Documentation




### variable \_elements 

_The underlying Derived\_T representing the jacobian._ 
```C++
ElementMatrix<_size_, _size_, Elements_T...> astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::_elements;
```




<hr>## Friends Documentation





### friend operator== 

_Equality comparison between equal Derived\_Ts._ 
```C++
inline bool astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator== (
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
inline bool astrea::astro::JacobianBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator== (
    const Derived_T & lhs,
    const Derived_U & rhs
) 
```



Use a hidden-friend non-member to keep direct comparability without member-operator rewrite ambiguity. 


        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/framework/JacobianBase.hpp`

