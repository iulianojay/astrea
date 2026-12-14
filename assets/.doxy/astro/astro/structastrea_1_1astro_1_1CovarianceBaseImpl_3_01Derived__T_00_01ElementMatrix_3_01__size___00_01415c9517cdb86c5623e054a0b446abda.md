

# Struct astrea::astro::CovarianceBaseImpl&lt; Derived\_T, ElementMatrix&lt; \_size\_, \_size\_, Elements\_T... &gt; &gt;

**template &lt;typename Derived\_T, std::size\_t \_size\_, typename... Elements\_T&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**CovarianceBaseImpl&lt; Derived\_T, ElementMatrix&lt; \_size\_, \_size\_, Elements\_T... &gt; &gt;**](structastrea_1_1astro_1_1CovarianceBaseImpl_3_01Derived__T_00_01ElementMatrix_3_01__size___00_01415c9517cdb86c5623e054a0b446abda.md)






















## Public Types

| Type | Name |
| ---: | :--- |
| typedef [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md)&lt; \_size\_, \_size\_, Elements\_T... &gt; | [**MatrixType**](#typedef-matrixtype)  <br> |






## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  std::size\_t | [**size**](#variable-size)   = `\_size\_`<br> |














## Public Functions

| Type | Name |
| ---: | :--- |
|  constexpr | [**CovarianceBaseImpl**](#function-covariancebaseimpl-13) () = default<br> |
|  constexpr | [**CovarianceBaseImpl**](#function-covariancebaseimpl-23) (const Elements\_T &... elements) <br> |
|  constexpr | [**CovarianceBaseImpl**](#function-covariancebaseimpl-33) (const MatrixType & elements) <br> |
|  auto | [**force\_to\_double\_vector**](#function-force_to_double_vector) () const<br> |
|  auto | [**force\_to\_element\_matrix**](#function-force_to_element_matrix) () const<br> |
|  auto | [**force\_to\_tuple**](#function-force_to_tuple) () const<br> |
|  auto & | [**get**](#function-get-14) () <br> |
|  const auto & | [**get**](#function-get-24) () const<br> |
|  auto & | [**get**](#function-get-34) () <br> |
|  const auto & | [**get**](#function-get-44) () const<br> |
|  auto | [**get\_col**](#function-get_col) () const<br> |
|  auto | [**get\_row**](#function-get_row) () const<br> |
|  bool | [**operator!=**](#function-operator) (const Derived\_U & other) const<br> |
|  Derived\_T | [**operator\***](#function-operator_1) (const T & scalar) const<br> |
|  auto | [**operator\***](#function-operator_2) (const T & scalar) const<br> |
|  auto | [**operator\***](#function-operator_3) (const OtherMatrix & other) const<br> |
|  Derived\_T & | [**operator\*=**](#function-operator_4) (const T & scalar) <br> |
|  Derived\_T | [**operator+**](#function-operator_5) (const Derived\_U & other) const<br> |
|  Derived\_T & | [**operator+=**](#function-operator_6) (const Derived\_U & other) <br> |
|  Derived\_T | [**operator-**](#function-operator-) (const Derived\_U & other) const<br> |
|  Derived\_T | [**operator-**](#function-operator-_1) () const<br> |
|  Derived\_T & | [**operator-=**](#function-operator-_2) (const Derived\_U & other) <br> |
|  Derived\_T | [**operator/**](#function-operator_7) (const T & scalar) const<br> |
|  auto | [**operator/**](#function-operator_8) (const T & scalar) const<br> |
|  Derived\_T & | [**operator/=**](#function-operator_9) (const T & scalar) <br> |
|  Derived\_T & | [**operator=**](#function-operator_10) (const Derived\_T & other) <br> |
|  Derived\_T & | [**operator=**](#function-operator_11) (Derived\_T && other) noexcept<br> |
|  Derived\_T & | [**operator=**](#function-operator_12) (const Derived\_U & other) <br> |
|  Derived\_T & | [**operator=**](#function-operator_13) (Derived\_U && other) noexcept<br> |
|  bool | [**operator==**](#function-operator_14) (const Derived\_U & other) const<br> |
|  auto | [**transpose**](#function-transpose) () const<br> |
| virtual constexpr | [**~CovarianceBaseImpl**](#function-covariancebaseimpl) () = default<br> |








## Protected Attributes

| Type | Name |
| ---: | :--- |
|  [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md)&lt; \_size\_, \_size\_, Elements\_T... &gt; | [**\_elements**](#variable-_elements)  <br> |




















## Public Types Documentation




### typedef MatrixType 

```C++
using astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::MatrixType =  ElementMatrix<_size_, _size_, Elements_T...>;
```




<hr>
## Public Static Attributes Documentation




### variable size 

```C++
std::size_t astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::size;
```




<hr>
## Public Functions Documentation




### function CovarianceBaseImpl [1/3]

```C++
inline constexpr astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::CovarianceBaseImpl () = default
```




<hr>



### function CovarianceBaseImpl [2/3]

```C++
inline constexpr astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::CovarianceBaseImpl (
    const Elements_T &... elements
) 
```




<hr>



### function CovarianceBaseImpl [3/3]

```C++
inline constexpr astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::CovarianceBaseImpl (
    const MatrixType & elements
) 
```




<hr>



### function force\_to\_double\_vector 

```C++
inline auto astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::force_to_double_vector () const
```




<hr>



### function force\_to\_element\_matrix 

```C++
inline auto astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::force_to_element_matrix () const
```




<hr>



### function force\_to\_tuple 

```C++
inline auto astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::force_to_tuple () const
```




<hr>



### function get [1/4]

```C++
template<std::size_t idx>
inline auto & astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::get () 
```




<hr>



### function get [2/4]

```C++
template<std::size_t idx>
inline const auto & astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::get () const
```




<hr>



### function get [3/4]

```C++
template<std::size_t row, std::size_t col>
inline auto & astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::get () 
```




<hr>



### function get [4/4]

```C++
template<std::size_t row, std::size_t col>
inline const auto & astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::get () const
```




<hr>



### function get\_col 

```C++
template<std::size_t col>
inline auto astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::get_col () const
```




<hr>



### function get\_row 

```C++
template<std::size_t row>
inline auto astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::get_row () const
```




<hr>



### function operator!= 

```C++
template<typename Derived_U>
inline bool astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator!= (
    const Derived_U & other
) const
```




<hr>



### function operator\* 

```C++
template<typename T>
inline Derived_T astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator* (
    const T & scalar
) const
```




<hr>



### function operator\* 

```C++
template<typename T>
inline auto astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator* (
    const T & scalar
) const
```




<hr>



### function operator\* 

```C++
template<typename OtherMatrix>
inline auto astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator* (
    const OtherMatrix & other
) const
```




<hr>



### function operator\*= 

```C++
template<typename T>
inline Derived_T & astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator*= (
    const T & scalar
) 
```




<hr>



### function operator+ 

```C++
template<typename Derived_U>
inline Derived_T astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator+ (
    const Derived_U & other
) const
```




<hr>



### function operator+= 

```C++
template<typename Derived_U>
inline Derived_T & astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator+= (
    const Derived_U & other
) 
```




<hr>



### function operator- 

```C++
template<typename Derived_U>
inline Derived_T astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator- (
    const Derived_U & other
) const
```




<hr>



### function operator- 

```C++
inline Derived_T astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator- () const
```




<hr>



### function operator-= 

```C++
template<typename Derived_U>
inline Derived_T & astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator-= (
    const Derived_U & other
) 
```




<hr>



### function operator/ 

```C++
template<typename T>
inline Derived_T astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator/ (
    const T & scalar
) const
```




<hr>



### function operator/ 

```C++
template<typename T>
inline auto astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator/ (
    const T & scalar
) const
```




<hr>



### function operator/= 

```C++
template<typename T>
inline Derived_T & astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator/= (
    const T & scalar
) 
```




<hr>



### function operator= 

```C++
inline Derived_T & astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator= (
    const Derived_T & other
) 
```




<hr>



### function operator= 

```C++
inline Derived_T & astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator= (
    Derived_T && other
) noexcept
```




<hr>



### function operator= 

```C++
template<typename Derived_U>
inline Derived_T & astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator= (
    const Derived_U & other
) 
```




<hr>



### function operator= 

```C++
template<typename Derived_U>
inline Derived_T & astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator= (
    Derived_U && other
) noexcept
```




<hr>



### function operator== 

```C++
template<typename Derived_U>
inline bool astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::operator== (
    const Derived_U & other
) const
```




<hr>



### function transpose 

```C++
inline auto astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::transpose () const
```




<hr>



### function ~CovarianceBaseImpl 

```C++
inline virtual constexpr astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::~CovarianceBaseImpl () = default
```




<hr>
## Protected Attributes Documentation




### variable \_elements 

```C++
ElementMatrix<_size_, _size_, Elements_T...> astrea::astro::CovarianceBaseImpl< Derived_T, ElementMatrix< _size_, _size_, Elements_T... > >::_elements;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/framework/CovarianceBase.hpp`

