

# Struct astrea::astro::ElementMatrix

**template &lt;std::size\_t \_n\_row\_, std::size\_t \_n\_col\_, typename... Elements\_T&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md)



_Forward declaration of the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _class template._[More...](#detailed-description)

* `#include <ElementMatrix.hpp>`

















## Public Types

| Type | Name |
| ---: | :--- |
| typedef [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17)&lt; \_n\_row\_, \_n\_col\_, Elements\_T... &gt; | [**Self**](#typedef-self)  <br>_The base type of the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _for introspection._ |
| typedef std::tuple&lt; Elements\_T... &gt; | [**TupleType**](#typedef-tupletype)  <br>_The underlying tuple type of the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |
| typedef [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17)&lt; \_n\_row\_, \_n\_col\_, decltype(Elements\_T{}/Partial\_T{})... &gt; | [**partial\_in**](#typedef-partial_in)  <br>_Type representing partial of array w.r.t input quantity._  |
| typedef std::tuple&lt; decltype(Elements\_T{}/Partial\_T{})... &gt; | [**partial\_in\_tuple**](#typedef-partial_in_tuple)  <br>_Tuple type representing partial of array w.r.t input quantity._  |




## Public Attributes

| Type | Name |
| ---: | :--- |
|  std::tuple&lt; Elements\_T... &gt; | [**elements**](#variable-elements)  <br>_The underlying tuple of elements in the array._  |


## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  bool | [**\_is\_quantity\_array**](#variable-_is_quantity_array)   = `mp\_units::Quantity&lt;std::tuple\_element\_t&lt;0, std::tuple&lt;Elements\_T...&gt;&gt;&gt;`<br>_Whether the array is a quantity array (all elements are quantities)._  |
|  std::size\_t | [**n\_col**](#variable-n_col)   = `\_n\_col\_`<br>_The number of columns in the array._  |
|  std::size\_t | [**n\_row**](#variable-n_row)   = `\_n\_row\_`<br>_The number of rows in the array._  |
|  std::pair&lt; std::size\_t, std::size\_t &gt; | [**shape**](#variable-shape)   = `{ [**n\_row**](structastrea_1_1astro_1_1ElementMatrix.md#variable-n_row), [**n\_col**](structastrea_1_1astro_1_1ElementMatrix.md#variable-n_col) }`<br>_The shape of the array as a pair of (n\_row, n\_col)._  |
|  std::size\_t | [**size**](#variable-size)   = `sizeof...(Elements\_T)`<br>_The total number of elements in the array._  |














## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ElementMatrix**](#function-elementmatrix-17) () = default<br>_Default constructor for the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |
|   | [**ElementMatrix**](#function-elementmatrix-27) (const Elements\_T &... elements) <br>_Constructor for the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _that takes individual elements as arguments._ |
|   | [**ElementMatrix**](#function-elementmatrix-37) (Elements\_U &&... elements) <br>_Constructor for the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _that takes individual elements as rvalue references._ |
|   | [**ElementMatrix**](#function-elementmatrix-47) (const ElementMatrix & other) = default<br>_Copy constructor for the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |
|   | [**ElementMatrix**](#function-elementmatrix-57) (ElementMatrix && other) noexcept<br>_Move constructor for the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |
|   | [**ElementMatrix**](#function-elementmatrix-67) (const ElementMatrix&lt; \_n\_row\_, \_n\_col\_, elements\_u... &gt; & other) <br>_Copy constructor for compatible ElementMatrixs._  |
|   | [**ElementMatrix**](#function-elementmatrix-77) (ElementMatrix&lt; \_n\_row\_, \_n\_col\_, elements\_u... &gt; && other) noexcept<br>_Move constructor for compatible ElementMatrixs._  |
|  auto | [**combine\_columns**](#function-combine_columns) (const [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17)&lt; \_n\_row\_u\_, \_n\_col\_u\_, Elements\_T\_U... &gt; & other) const<br>_Combine two_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _objects with the same number of rows into a new_[_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _with the columns of both arrays._ |
|  auto | [**combine\_rows**](#function-combine_rows) (const [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17)&lt; \_n\_row\_u\_, \_n\_col\_u\_, Elements\_T\_U... &gt; & other) const<br>_Combine two_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _objects with the same number of columns into a new_[_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _with the rows of both arrays._ |
|  auto | [**determinant**](#function-determinant) () const<br>_Determinant of the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |
|  auto | [**dot**](#function-dot) (const [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17)&lt; n\_row\_u, n\_col\_u, elements\_u... &gt; & other) const<br>_Dot product between compatible ElementMatrixs._  |
|  auto | [**flatten**](#function-flatten) () const<br>_Flatten the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _to a 1D array._ |
|  auto | [**force\_to\_double\_vector**](#function-force_to_double_vector) () const<br>_Flatten the Derived\_T to a 1D vector of doubles._  |
|  auto & | [**get**](#function-get-14) () <br>_Access an element of the array by its flat index._  |
|  auto & | [**get**](#function-get-24) () const<br>_Access an element of the array by its flat index (const version)._  |
|  auto & | [**get**](#function-get-34) () <br>_Access an element of the array by its row and column indices._  |
|  auto & | [**get**](#function-get-44) () const<br>_Access an element of the array by its row and column indices (const version)._  |
|  auto | [**get\_col**](#function-get_col) () const<br>_Get a specific column of the array as a new_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |
|  auto | [**get\_row**](#function-get_row) () const<br>_Get a specific row of the array as a new_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |
|  auto | [**get\_submatrix**](#function-get_submatrix) () const<br>_Get a submatrix of the array as a new_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |
|  auto | [**norm**](#function-norm-12) () const<br>_Norm of the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _(Euclidean norm)._ |
|  auto | [**norm**](#function-norm-22) () const<br>_Norm of the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _raised to a power p._ |
|  auto | [**operator\***](#function-operator) (const T & scalar) const<br>_Inequality comparison between equivalent ElementMatrixs._  |
|  auto | [**operator\***](#function-operator_1) (const [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17)&lt; n\_row\_u, n\_col\_u, elements\_u... &gt; & other) const<br>_Matrix multiplication between compatible ElementMatrixs._  |
|  [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17) & | [**operator\*=**](#function-operator_2) (const T & scalar) <br>_Multiplication assignment by a scalar._  |
|  [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17) | [**operator+**](#function-operator_3) (const [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17)&lt; \_n\_row\_, \_n\_col\_, elements\_u... &gt; & other) const<br>_Addition between equivalent ElementMatrixs._  |
|  [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17) & | [**operator+=**](#function-operator_4) (const [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17)&lt; \_n\_row\_, \_n\_col\_, elements\_u... &gt; & other) <br>_Addition assignment between equivalent ElementMatrixs._  |
|  [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17) | [**operator-**](#function-operator-) () const<br>_Unary negation of the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |
|  [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17) | [**operator-**](#function-operator-_1) (const [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17)&lt; \_n\_row\_, \_n\_col\_, elements\_u... &gt; & other) const<br>_Subtraction between equivalent ElementMatrixs._  |
|  [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17) & | [**operator-=**](#function-operator-_2) (const [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17)&lt; \_n\_row\_, \_n\_col\_, elements\_u... &gt; & other) <br>_Subtraction assignment between equivalent ElementMatrixs._  |
|  auto | [**operator/**](#function-operator_5) (const T & scalar) const<br>_Division by a scalar._  |
|  [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17) & | [**operator/=**](#function-operator_6) (const T & scalar) <br>_Division assignment by a scalar._  |
|  [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17) & | [**operator=**](#function-operator_7) (const [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17) & other) = default<br>_Copy assignment operator for the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |
|  [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17) & | [**operator=**](#function-operator_8) ([**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17) && other) noexcept<br>_Move assignment operator for the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |
|  [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17) & | [**operator=**](#function-operator_9) (const [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17)&lt; \_n\_row\_, \_n\_col\_, elements\_u... &gt; & other) <br>_Copy assignment operator for compatible ElementMatrixs._  |
|  [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17) & | [**operator=**](#function-operator_10) ([**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17)&lt; \_n\_row\_, \_n\_col\_, elements\_u... &gt; && other) noexcept<br>_Move assignment operator for compatible ElementMatrixs._  |
|  bool | [**operator==**](#function-operator_11) (const [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md#function-elementmatrix-17)&lt; \_n\_row\_, \_n\_col\_, elements\_u... &gt; & other) const<br>_Equality comparison between equivalent ElementMatrixs._  |
|  [**TupleType**](structastrea_1_1astro_1_1ElementMatrix.md#typedef-tupletype) | [**to\_tuple**](#function-to_tuple) () const<br>_Convert the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _to a tuple._ |
|  auto | [**trace**](#function-trace) () const<br>_Trace of the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |
|  auto | [**transpose**](#function-transpose) () const<br>_Transpose of the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |
|   | [**~ElementMatrix**](#function-elementmatrix) () = default<br>_Virtual destructor for the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |


## Public Static Functions

| Type | Name |
| ---: | :--- |
|  auto | [**identity**](#function-identity) () <br>_Create an identity matrix of the same size as the current_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |


























## Detailed Description


A class representing a heterogeneous array of elements, which can be used to represent various state vectors in astrodynamics.




**Template parameters:**


* `_n_row_` The number of rows in the array. 
* `_n_col_` The number of columns in the array. 
* `Elements_T` The types of the elements in the array.



**Note:**

This is frame unaware and meant to be used as a base class for frame aware state vectors. 





    
## Public Types Documentation




### typedef Self 

_The base type of the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _for introspection._
```C++
using astrea::astro::ElementMatrix< _n_row_, _n_col_, Elements_T >::Self =  ElementMatrix<_n_row_, _n_col_, Elements_T...>;
```




<hr>



### typedef TupleType 

_The underlying tuple type of the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._
```C++
using astrea::astro::ElementMatrix< _n_row_, _n_col_, Elements_T >::TupleType =  std::tuple<Elements_T...>;
```




<hr>



### typedef partial\_in 

_Type representing partial of array w.r.t input quantity._ 
```C++
using astrea::astro::ElementMatrix< _n_row_, _n_col_, Elements_T >::partial_in = 
        ElementMatrix<_n_row_, _n_col_, decltype(Elements_T{} / Partial_T{})...>;
```




<hr>



### typedef partial\_in\_tuple 

_Tuple type representing partial of array w.r.t input quantity._ 
```C++
using astrea::astro::ElementMatrix< _n_row_, _n_col_, Elements_T >::partial_in_tuple = 
        std::tuple<decltype(Elements_T{} / Partial_T{})...>;
```




<hr>
## Public Attributes Documentation




### variable elements 

_The underlying tuple of elements in the array._ 
```C++
std::tuple<Elements_T...> astrea::astro::ElementMatrix< _n_row_, _n_col_, Elements_T >::elements;
```




<hr>
## Public Static Attributes Documentation




### variable \_is\_quantity\_array 

_Whether the array is a quantity array (all elements are quantities)._ 
```C++
bool astrea::astro::ElementMatrix< _n_row_, _n_col_, Elements_T >::_is_quantity_array;
```




<hr>



### variable n\_col 

_The number of columns in the array._ 
```C++
std::size_t astrea::astro::ElementMatrix< _n_row_, _n_col_, Elements_T >::n_col;
```




<hr>



### variable n\_row 

_The number of rows in the array._ 
```C++
std::size_t astrea::astro::ElementMatrix< _n_row_, _n_col_, Elements_T >::n_row;
```




<hr>



### variable shape 

_The shape of the array as a pair of (n\_row, n\_col)._ 
```C++
std::pair<std::size_t, std::size_t> astrea::astro::ElementMatrix< _n_row_, _n_col_, Elements_T >::shape;
```




<hr>



### variable size 

_The total number of elements in the array._ 
```C++
std::size_t astrea::astro::ElementMatrix< _n_row_, _n_col_, Elements_T >::size;
```




<hr>
## Public Functions Documentation




### function ElementMatrix [1/7]

_Default constructor for the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._
```C++
astrea::astro::ElementMatrix::ElementMatrix () = default
```




<hr>



### function ElementMatrix [2/7]

_Constructor for the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _that takes individual elements as arguments._
```C++
inline astrea::astro::ElementMatrix::ElementMatrix (
    const Elements_T &... elements
) 
```





**Parameters:**


* `elements` The individual elements to initialize the array with. 




        

<hr>



### function ElementMatrix [3/7]

_Constructor for the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _that takes individual elements as rvalue references._
```C++
template<typename... Elements_U>
inline explicit astrea::astro::ElementMatrix::ElementMatrix (
    Elements_U &&... elements
) 
```





**Parameters:**


* `elements` The individual elements to initialize the array with. 




        

<hr>



### function ElementMatrix [4/7]

_Copy constructor for the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._
```C++
astrea::astro::ElementMatrix::ElementMatrix (
    const ElementMatrix & other
) = default
```





**Parameters:**


* `other` The [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) to copy from. 




        

<hr>



### function ElementMatrix [5/7]

_Move constructor for the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._
```C++
astrea::astro::ElementMatrix::ElementMatrix (
    ElementMatrix && other
) noexcept
```





**Parameters:**


* `other` The [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) to move from. 




        

<hr>



### function ElementMatrix [6/7]

_Copy constructor for compatible ElementMatrixs._ 
```C++
template<typename... elements_u>
inline astrea::astro::ElementMatrix::ElementMatrix (
    const ElementMatrix< _n_row_, _n_col_, elements_u... > & other
) 
```





**Template parameters:**


* `elements_u` The types of the elements in the other [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md). 



**Parameters:**


* `other` The [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) to copy from. 




        

<hr>



### function ElementMatrix [7/7]

_Move constructor for compatible ElementMatrixs._ 
```C++
template<typename... elements_u>
inline astrea::astro::ElementMatrix::ElementMatrix (
    ElementMatrix< _n_row_, _n_col_, elements_u... > && other
) noexcept
```





**Template parameters:**


* `elements_u` The types of the elements in the other [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md). 



**Parameters:**


* `other` The [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) to move from. 




        

<hr>



### function combine\_columns 

_Combine two_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _objects with the same number of rows into a new_[_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _with the columns of both arrays._
```C++
template<std::size_t _n_row_u_, std::size_t _n_col_u_, typename... Elements_T_U>
inline auto astrea::astro::ElementMatrix::combine_columns (
    const ElementMatrix < _n_row_u_, _n_col_u_, Elements_T_U... > & other
) const
```





**Template parameters:**


* `_n_row_u_` The number of rows in the other array. 
* `_n_col_u_` The number of columns in the other array. 
* `Elements_T_U` The types of the elements in the other array. 



**Parameters:**


* `other` The other [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) to combine with. 



**Returns:**

A new [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) representing the combined arrays. 





        

<hr>



### function combine\_rows 

_Combine two_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _objects with the same number of columns into a new_[_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _with the rows of both arrays._
```C++
template<std::size_t _n_row_u_, std::size_t _n_col_u_, typename... Elements_T_U>
inline auto astrea::astro::ElementMatrix::combine_rows (
    const ElementMatrix < _n_row_u_, _n_col_u_, Elements_T_U... > & other
) const
```





**Template parameters:**


* `_n_row_u_` The number of rows in the other array. 
* `_n_col_u_` The number of columns in the other array. 
* `Elements_T_U` The types of the elements in the other array. 



**Parameters:**


* `other` The other [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) to combine with. 



**Returns:**

A new [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) representing the combined arrays. 





        

<hr>



### function determinant 

_Determinant of the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._
```C++
inline auto astrea::astro::ElementMatrix::determinant () const
```





**Returns:**

The determinant of the array.




**Note:**

This function is only defined for square matrices (n\_row == n\_col). 





        

<hr>



### function dot 

_Dot product between compatible ElementMatrixs._ 
```C++
template<std::size_t n_row_u, std::size_t n_col_u, typename... elements_u>
inline auto astrea::astro::ElementMatrix::dot (
    const ElementMatrix < n_row_u, n_col_u, elements_u... > & other
) const
```





**Template parameters:**


* `n_row_u` The number of rows in the other array. 
* `n_col_u` The number of columns in the other array. 
* `elements_u` The types of the elements in the other array. 



**Parameters:**


* `other` The other [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) to compute the dot product with. 



**Returns:**

The result of the dot product. 





        

<hr>



### function flatten 

_Flatten the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _to a 1D array._
```C++
inline auto astrea::astro::ElementMatrix::flatten () const
```





**Returns:**

A new [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) representing the flattened version of the original array. 





        

<hr>



### function force\_to\_double\_vector 

_Flatten the Derived\_T to a 1D vector of doubles._ 
```C++
inline auto astrea::astro::ElementMatrix::force_to_double_vector () const
```





**Returns:**

A std::vector&lt;double&gt; representing the flattened version of the original array. 





        

<hr>



### function get [1/4]

_Access an element of the array by its flat index._ 
```C++
template<std::size_t idx>
inline auto & astrea::astro::ElementMatrix::get () 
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
inline auto & astrea::astro::ElementMatrix::get () const
```





**Template parameters:**


* `idx` The flat index of the element to access. 



**Returns:**

The element at the specified index. 





        

<hr>



### function get [3/4]

_Access an element of the array by its row and column indices._ 
```C++
template<std::size_t row, std::size_t col>
inline auto & astrea::astro::ElementMatrix::get () 
```





**Template parameters:**


* `row` The row index of the element to access. 
* `col` The column index of the element to access. 



**Returns:**

The element at the specified row and column. 





        

<hr>



### function get [4/4]

_Access an element of the array by its row and column indices (const version)._ 
```C++
template<std::size_t row, std::size_t col>
inline auto & astrea::astro::ElementMatrix::get () const
```





**Template parameters:**


* `row` The row index of the element to access. 
* `col` The column index of the element to access. 



**Returns:**

The element at the specified row and column. 





        

<hr>



### function get\_col 

_Get a specific column of the array as a new_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._
```C++
template<std::size_t col>
inline auto astrea::astro::ElementMatrix::get_col () const
```





**Template parameters:**


* `col` The index of the column to retrieve. 



**Returns:**

An [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) representing the specified column.




**Note:**

This returned value is NOT a reference to the original array, but a new [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) containing the elements of the specified column. 





        

<hr>



### function get\_row 

_Get a specific row of the array as a new_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._
```C++
template<std::size_t row>
inline auto astrea::astro::ElementMatrix::get_row () const
```





**Template parameters:**


* `row` The index of the row to retrieve. 



**Returns:**

An [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) representing the specified row.




**Note:**

This returned value is NOT a reference to the original array, but a new [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) containing the elements of the specified row. 





        

<hr>



### function get\_submatrix 

_Get a submatrix of the array as a new_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._
```C++
template<std::size_t row0, std::size_t rowf, std::size_t col0, std::size_t colf>
inline auto astrea::astro::ElementMatrix::get_submatrix () const
```





**Template parameters:**


* `row0` The starting row index (inclusive) of the submatrix. 
* `rowf` The ending row index (exclusive) of the submatrix. 
* `col0` The starting column index (inclusive) of the submatrix. 
* `colf` The ending column index (exclusive) of the submatrix. 



**Returns:**

An [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) representing the specified submatrix.




**Note:**

This returned value is NOT a reference to the original array, but a new [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) containing the elements of the specified submatrix. 





        

<hr>



### function norm [1/2]

_Norm of the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _(Euclidean norm)._
```C++
inline auto astrea::astro::ElementMatrix::norm () const
```





**Returns:**

The Euclidean norm of the array.




**Note:**

This function is only defined for uniform element arrays. 





        

<hr>



### function norm [2/2]

_Norm of the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _raised to a power p._
```C++
template<unsigned p>
inline auto astrea::astro::ElementMatrix::norm () const
```





**Template parameters:**


* `p` The power to which the norm is raised. 



**Returns:**

The norm of the array raised to the power p.




**Note:**

This function is only defined for uniform element arrays. 





        

<hr>



### function operator\* 

_Inequality comparison between equivalent ElementMatrixs._ 
```C++
template<typename T>
inline auto astrea::astro::ElementMatrix::operator* (
    const T & scalar
) const
```





**Template parameters:**


* `elements_u` The types of the elements in the other array. 



**Parameters:**


* `other` The other [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) to compare. 



**Returns:**

True if any corresponding elements are not equal, false otherwise. 





        

<hr>



### function operator\* 

_Matrix multiplication between compatible ElementMatrixs._ 
```C++
template<std::size_t n_row_u, std::size_t n_col_u, typename... elements_u>
inline auto astrea::astro::ElementMatrix::operator* (
    const ElementMatrix < n_row_u, n_col_u, elements_u... > & other
) const
```





**Template parameters:**


* `n_row_u` The number of rows in the other array. 
* `n_col_u` The number of columns in the other array. 
* `elements_u` The types of the elements in the other array. 



**Parameters:**


* `other` The other [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) to multiply with. 



**Returns:**

A new [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) representing the result of the matrix multiplication. 





        

<hr>



### function operator\*= 

_Multiplication assignment by a scalar._ 
```C++
template<typename T>
inline ElementMatrix & astrea::astro::ElementMatrix::operator*= (
    const T & scalar
) 
```





**Template parameters:**


* `T` The type of the scalar. 



**Parameters:**


* `scalar` The scalar to multiply by. 



**Returns:**

A reference to the modified [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) after multiplication. 





        

<hr>



### function operator+ 

_Addition between equivalent ElementMatrixs._ 
```C++
template<typename... elements_u>
inline ElementMatrix astrea::astro::ElementMatrix::operator+ (
    const ElementMatrix < _n_row_, _n_col_, elements_u... > & other
) const
```





**Template parameters:**


* `elements_u` The types of the elements in the other array. 



**Parameters:**


* `other` The other [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) to add. 



**Returns:**

A new [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) representing the sum of the two arrays. 





        

<hr>



### function operator+= 

_Addition assignment between equivalent ElementMatrixs._ 
```C++
template<typename... elements_u>
inline ElementMatrix & astrea::astro::ElementMatrix::operator+= (
    const ElementMatrix < _n_row_, _n_col_, elements_u... > & other
) 
```





**Template parameters:**


* `elements_u` The types of the elements in the other array. 



**Parameters:**


* `other` The other [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) to add. 



**Returns:**

A reference to the modified [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) after addition. 





        

<hr>



### function operator- 

_Unary negation of the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._
```C++
inline ElementMatrix astrea::astro::ElementMatrix::operator- () const
```





**Returns:**

A new [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) with all elements negated. 





        

<hr>



### function operator- 

_Subtraction between equivalent ElementMatrixs._ 
```C++
template<typename... elements_u>
inline ElementMatrix astrea::astro::ElementMatrix::operator- (
    const ElementMatrix < _n_row_, _n_col_, elements_u... > & other
) const
```





**Template parameters:**


* `elements_u` The types of the elements in the other array. 



**Parameters:**


* `other` The other [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) to subtract. 



**Returns:**

A new [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) representing the difference of the two arrays. 





        

<hr>



### function operator-= 

_Subtraction assignment between equivalent ElementMatrixs._ 
```C++
template<typename... elements_u>
inline ElementMatrix & astrea::astro::ElementMatrix::operator-= (
    const ElementMatrix < _n_row_, _n_col_, elements_u... > & other
) 
```





**Template parameters:**


* `elements_u` The types of the elements in the other array. 



**Parameters:**


* `other` The other [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) to subtract. 



**Returns:**

A reference to the modified [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) after subtraction. 





        

<hr>



### function operator/ 

_Division by a scalar._ 
```C++
template<typename T>
inline auto astrea::astro::ElementMatrix::operator/ (
    const T & scalar
) const
```





**Template parameters:**


* `T` The type of the scalar. 



**Parameters:**


* `scalar` The scalar to divide by. 



**Returns:**

A new [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) representing the result of the division. 





        

<hr>



### function operator/= 

_Division assignment by a scalar._ 
```C++
template<typename T>
inline ElementMatrix & astrea::astro::ElementMatrix::operator/= (
    const T & scalar
) 
```





**Template parameters:**


* `T` The type of the scalar. 



**Parameters:**


* `scalar` The scalar to divide by. 



**Returns:**

A reference to the modified [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) after division. 





        

<hr>



### function operator= 

_Copy assignment operator for the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._
```C++
ElementMatrix & astrea::astro::ElementMatrix::operator= (
    const ElementMatrix & other
) = default
```





**Parameters:**


* `other` The [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) to copy from. 



**Returns:**

A reference to the assigned [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md). 





        

<hr>



### function operator= 

_Move assignment operator for the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._
```C++
ElementMatrix & astrea::astro::ElementMatrix::operator= (
    ElementMatrix && other
) noexcept
```





**Parameters:**


* `other` The [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) to move from. 



**Returns:**

A reference to the assigned [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md). 





        

<hr>



### function operator= 

_Copy assignment operator for compatible ElementMatrixs._ 
```C++
template<typename... elements_u>
inline ElementMatrix & astrea::astro::ElementMatrix::operator= (
    const ElementMatrix < _n_row_, _n_col_, elements_u... > & other
) 
```





**Template parameters:**


* `elements_u` The types of the elements in the other [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md). 



**Parameters:**


* `other` The [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) to copy from. 



**Returns:**

A reference to the assigned [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md). 





        

<hr>



### function operator= 

_Move assignment operator for compatible ElementMatrixs._ 
```C++
template<typename... elements_u>
inline ElementMatrix & astrea::astro::ElementMatrix::operator= (
    ElementMatrix < _n_row_, _n_col_, elements_u... > && other
) noexcept
```





**Template parameters:**


* `elements_u` The types of the elements in the other [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md). 



**Parameters:**


* `other` The [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) to move from. 



**Returns:**

A reference to the assigned [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md). 





        

<hr>



### function operator== 

_Equality comparison between equivalent ElementMatrixs._ 
```C++
template<typename... elements_u>
inline bool astrea::astro::ElementMatrix::operator== (
    const ElementMatrix < _n_row_, _n_col_, elements_u... > & other
) const
```





**Template parameters:**


* `elements_u` The types of the elements in the other array. 



**Parameters:**


* `other` The other [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) to compare. 



**Returns:**

True if all corresponding elements are equal, false otherwise. 





        

<hr>



### function to\_tuple 

_Convert the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _to a tuple._
```C++
inline TupleType astrea::astro::ElementMatrix::to_tuple () const
```





**Returns:**

A tuple containing the elements of the array. 





        

<hr>



### function trace 

_Trace of the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._
```C++
inline auto astrea::astro::ElementMatrix::trace () const
```





**Returns:**

The trace of the array (sum of diagonal elements).




**Note:**

This function is only defined for square matrices (n\_row == n\_col). 





        

<hr>



### function transpose 

_Transpose of the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._
```C++
inline auto astrea::astro::ElementMatrix::transpose () const
```





**Returns:**

A new [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) representing the transpose of the original array. 





        

<hr>



### function ~ElementMatrix 

_Virtual destructor for the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._
```C++
astrea::astro::ElementMatrix::~ElementMatrix () = default
```




<hr>
## Public Static Functions Documentation




### function identity 

_Create an identity matrix of the same size as the current_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._
```C++
static inline auto astrea::astro::ElementMatrix::identity () 
```





**Returns:**

A new [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) representing the identity matrix.




**Note:**

This function is only defined for square matrices (n\_row == n\_col). 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/framework/ElementMatrix.hpp`

