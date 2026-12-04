

# Class astrea::astro::MeanElementsInterface

**template &lt;typename Derived\_T, IsFrame auto \_frame\_, [**MeanElementTheory**](namespaceastrea_1_1astro.md#enum-meanelementtheory) \_theory\_, typename... Elements\_T&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**MeanElementsInterface**](classastrea_1_1astro_1_1MeanElementsInterface.md)



_Base class for mean orbital element sets._ [More...](#detailed-description)

* `#include <MeanElementsInterface.hpp>`

















## Public Types

| Type | Name |
| ---: | :--- |
| typedef [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md)&lt; sizeof...(Elements\_T), 1, Elements\_T... &gt; | [**ArrayType**](#typedef-arraytype)  <br>_The underlying array type representing the elements._  |
| typedef void | [**MeanElementsTag**](#typedef-meanelementstag)  <br>_Tag type used to detect mean element sets._  |






## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  auto | [**frame**](#variable-frame)   = `\_frame\_`<br>_The reference frame of the mean elements._  |
|  [**MeanElementTheory**](namespaceastrea_1_1astro.md#enum-meanelementtheory) | [**theory**](#variable-theory)   = `\_theory\_`<br>_The mean element theory the elements were created with._  |














## Public Functions

| Type | Name |
| ---: | :--- |
|  constexpr | [**MeanElementsInterface**](#function-meanelementsinterface-14) () = default<br>_Default constructor for MeanElements._  |
|  constexpr | [**MeanElementsInterface**](#function-meanelementsinterface-24) (const Elements\_T &... elements) <br>_Constructor for MeanElements with specified elements._  |
|  constexpr | [**MeanElementsInterface**](#function-meanelementsinterface-34) (const [**ArrayType**](classastrea_1_1astro_1_1MeanElementsInterface.md#typedef-arraytype) & elements) <br>_Constructor for MeanElements with an existing array of elements._  |
|  constexpr | [**MeanElementsInterface**](#function-meanelementsinterface-44) ([**ArrayType**](classastrea_1_1astro_1_1MeanElementsInterface.md#typedef-arraytype) && elements) <br>_Constructor for MeanElements by moving an existing array of elements._  |
|  auto | [**force\_to\_double\_vector**](#function-force_to_double_vector) () const<br>_Flatten to a 1D vector of doubles._  |
|  auto | [**force\_to\_element\_array**](#function-force_to_element_array) () const<br>_Convert to a raw_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |
|  [**ArrayType::TupleType**](structastrea_1_1astro_1_1ElementMatrix.md#typedef-tupletype) | [**force\_to\_tuple**](#function-force_to_tuple) () const<br>_Convert to a raw tuple._  |
|  auto & | [**get**](#function-get-12) () <br>_Access an element of the array by its flat index._  |
|  const auto & | [**get**](#function-get-22) () const<br>_Access an element of the array by its flat index (const version)._  |
|  Derived\_T | [**operator\***](#function-operator) (const T & scalar) const<br>_Multiplication by a scalar._  |
|  Derived\_T & | [**operator\*=**](#function-operator_1) (const T & scalar) <br>_Multiplication assignment by a scalar._  |
|  Derived\_T | [**operator+**](#function-operator_2) (const Derived\_T & other) const<br>_Element-wise addition._  |
|  Derived\_T & | [**operator+=**](#function-operator_3) (const Derived\_T & other) <br>_Element-wise addition assignment._  |
|  Derived\_T | [**operator-**](#function-operator-) () const<br>_Unary negation._  |
|  Derived\_T | [**operator-**](#function-operator-_1) (const Derived\_T & other) const<br>_Element-wise subtraction._  |
|  Derived\_T & | [**operator-=**](#function-operator-_2) (const Derived\_T & other) <br>_Element-wise subtraction assignment._  |
|  Derived\_T | [**operator/**](#function-operator_4) (const T & scalar) const<br>_Division by a scalar._  |
|  Derived\_T & | [**operator/=**](#function-operator_5) (const T & scalar) <br>_Division assignment by a scalar._  |


## Public Static Functions

| Type | Name |
| ---: | :--- |
|  Derived\_T | [**from\_double\_vector**](#function-from_double_vector) (const std::vector&lt; double &gt; & vec) <br>_Create mean elements from a std::vector of doubles._  |






## Protected Attributes

| Type | Name |
| ---: | :--- |
|  [**ArrayType**](classastrea_1_1astro_1_1MeanElementsInterface.md#typedef-arraytype) | [**\_elements**](#variable-_elements)  <br>_The underlying array of mean elements._  |




















## Detailed Description


Mean elements are only meaningful relative to the analytical theory that produced them, so unlike the osculating [**OrbitalElementsInterface**](classastrea_1_1astro_1_1OrbitalElementsInterface.md) this interface carries the [**MeanElementTheory**](namespaceastrea_1_1astro.md#enum-meanelementtheory) alongside the frame. Arithmetic is only defined between sets of the same type, i.e. the same element set, frame and theory, so mean elements can never be silently mixed with osculating elements or with mean elements from a different theory.




**Template parameters:**


* `Derived_T` The derived element set (CRTP). 
* `_frame_` The reference frame of the elements. 
* `_theory_` The mean element theory the elements were created with. 
* `Elements_T` The types of the elements, in order. 




    
## Public Types Documentation




### typedef ArrayType 

_The underlying array type representing the elements._ 
```C++
using astrea::astro::MeanElementsInterface< Derived_T, _frame_, _theory_, Elements_T >::ArrayType =  ElementMatrix<sizeof...(Elements_T), 1, Elements_T...>;
```




<hr>



### typedef MeanElementsTag 

_Tag type used to detect mean element sets._ 
```C++
using astrea::astro::MeanElementsInterface< Derived_T, _frame_, _theory_, Elements_T >::MeanElementsTag =  void;
```




<hr>
## Public Static Attributes Documentation




### variable frame 

_The reference frame of the mean elements._ 
```C++
auto astrea::astro::MeanElementsInterface< Derived_T, _frame_, _theory_, Elements_T >::frame;
```




<hr>



### variable theory 

_The mean element theory the elements were created with._ 
```C++
MeanElementTheory astrea::astro::MeanElementsInterface< Derived_T, _frame_, _theory_, Elements_T >::theory;
```




<hr>
## Public Functions Documentation




### function MeanElementsInterface [1/4]

_Default constructor for MeanElements._ 
```C++
inline constexpr astrea::astro::MeanElementsInterface::MeanElementsInterface () = default
```




<hr>



### function MeanElementsInterface [2/4]

_Constructor for MeanElements with specified elements._ 
```C++
inline constexpr astrea::astro::MeanElementsInterface::MeanElementsInterface (
    const Elements_T &... elements
) 
```





**Parameters:**


* `elements` The elements to initialize the MeanElements with. 




        

<hr>



### function MeanElementsInterface [3/4]

_Constructor for MeanElements with an existing array of elements._ 
```C++
inline constexpr astrea::astro::MeanElementsInterface::MeanElementsInterface (
    const ArrayType & elements
) 
```





**Parameters:**


* `elements` The array of elements to initialize the MeanElements with. 




        

<hr>



### function MeanElementsInterface [4/4]

_Constructor for MeanElements by moving an existing array of elements._ 
```C++
inline constexpr astrea::astro::MeanElementsInterface::MeanElementsInterface (
    ArrayType && elements
) 
```





**Parameters:**


* `elements` The array of elements to move into the MeanElements. 




        

<hr>



### function force\_to\_double\_vector 

_Flatten to a 1D vector of doubles._ 
```C++
inline auto astrea::astro::MeanElementsInterface::force_to_double_vector () const
```





**Returns:**

A std::vector&lt;double&gt; representing the flattened elements. 





        

<hr>



### function force\_to\_element\_array 

_Convert to a raw_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._
```C++
inline auto astrea::astro::MeanElementsInterface::force_to_element_array () const
```





**Returns:**

An [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) containing the elements. 





        

<hr>



### function force\_to\_tuple 

_Convert to a raw tuple._ 
```C++
inline ArrayType::TupleType astrea::astro::MeanElementsInterface::force_to_tuple () const
```





**Returns:**

A tuple containing the elements. 





        

<hr>



### function get [1/2]

_Access an element of the array by its flat index._ 
```C++
template<std::size_t idx>
inline auto & astrea::astro::MeanElementsInterface::get () 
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
inline const auto & astrea::astro::MeanElementsInterface::get () const
```





**Template parameters:**


* `idx` The flat index of the element to access. 



**Returns:**

The element at the specified index. 





        

<hr>



### function operator\* 

_Multiplication by a scalar._ 
```C++
template<typename T>
inline Derived_T astrea::astro::MeanElementsInterface::operator* (
    const T & scalar
) const
```





**Parameters:**


* `scalar` The scalar to multiply by. 



**Returns:**

The scaled elements. 





        

<hr>



### function operator\*= 

_Multiplication assignment by a scalar._ 
```C++
template<typename T>
inline Derived_T & astrea::astro::MeanElementsInterface::operator*= (
    const T & scalar
) 
```





**Parameters:**


* `scalar` The scalar to multiply by. 



**Returns:**

A reference to the modified elements. 





        

<hr>



### function operator+ 

_Element-wise addition._ 
```C++
inline Derived_T astrea::astro::MeanElementsInterface::operator+ (
    const Derived_T & other
) const
```





**Parameters:**


* `other` The mean elements to add. 



**Returns:**

The element-wise sum. 





        

<hr>



### function operator+= 

_Element-wise addition assignment._ 
```C++
inline Derived_T & astrea::astro::MeanElementsInterface::operator+= (
    const Derived_T & other
) 
```





**Parameters:**


* `other` The mean elements to add. 



**Returns:**

A reference to the modified elements. 





        

<hr>



### function operator- 

_Unary negation._ 
```C++
inline Derived_T astrea::astro::MeanElementsInterface::operator- () const
```





**Returns:**

The negated elements. 





        

<hr>



### function operator- 

_Element-wise subtraction._ 
```C++
inline Derived_T astrea::astro::MeanElementsInterface::operator- (
    const Derived_T & other
) const
```





**Parameters:**


* `other` The mean elements to subtract. 



**Returns:**

The element-wise difference. 





        

<hr>



### function operator-= 

_Element-wise subtraction assignment._ 
```C++
inline Derived_T & astrea::astro::MeanElementsInterface::operator-= (
    const Derived_T & other
) 
```





**Parameters:**


* `other` The mean elements to subtract. 



**Returns:**

A reference to the modified elements. 





        

<hr>



### function operator/ 

_Division by a scalar._ 
```C++
template<typename T>
inline Derived_T astrea::astro::MeanElementsInterface::operator/ (
    const T & scalar
) const
```





**Parameters:**


* `scalar` The scalar to divide by. 



**Returns:**

The scaled elements. 





        

<hr>



### function operator/= 

_Division assignment by a scalar._ 
```C++
template<typename T>
inline Derived_T & astrea::astro::MeanElementsInterface::operator/= (
    const T & scalar
) 
```





**Parameters:**


* `scalar` The scalar to divide by. 



**Returns:**

A reference to the modified elements. 





        

<hr>
## Public Static Functions Documentation




### function from\_double\_vector 

_Create mean elements from a std::vector of doubles._ 
```C++
static inline Derived_T astrea::astro::MeanElementsInterface::from_double_vector (
    const std::vector< double > & vec
) 
```





**Parameters:**


* `vec` The std::vector&lt;double&gt; to convert. 



**Returns:**

The mean elements represented by the vector. 





        

<hr>
## Protected Attributes Documentation




### variable \_elements 

_The underlying array of mean elements._ 
```C++
ArrayType astrea::astro::MeanElementsInterface< Derived_T, _frame_, _theory_, Elements_T >::_elements;
```




<hr>## Friends Documentation





### friend operator== 

_Equality comparison._ 
```C++
inline bool astrea::astro::MeanElementsInterface::operator== (
    const Derived_T & lhs,
    const Derived_T & rhs
) 
```



Use a hidden-friend non-member to avoid C++20 rewritten-member ambiguity warnings with `x == y`. 


        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/framework/MeanElementsInterface.hpp`

