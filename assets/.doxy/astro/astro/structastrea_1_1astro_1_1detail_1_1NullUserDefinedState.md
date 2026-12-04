

# Struct astrea::astro::detail::NullUserDefinedState



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**detail**](namespaceastrea_1_1astro_1_1detail.md) **>** [**NullUserDefinedState**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedState.md)



_A null implementation of a user-defined state, used as a default._ 

* `#include <UserDefinedState.hpp>`





































## Public Functions

| Type | Name |
| ---: | :--- |
|  std::vector&lt; double &gt; | [**force\_to\_double\_vector**](#function-force_to_double_vector) () const<br> |
|  void | [**from\_double\_vector**](#function-from_double_vector) (const std::vector&lt; double &gt; &) <br> |
|  std::string | [**get\_name**](#function-get_name) () const<br> |
|  [**NullUserDefinedState**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedState.md) | [**operator\***](#function-operator) (const Unitless &) const<br> |
|  [**NullUserDefinedState**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedState.md) & | [**operator\*=**](#function-operator_1) (const Unitless &) <br> |
|  [**NullUserDefinedState**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedState.md) | [**operator+**](#function-operator_2) (const [**NullUserDefinedState**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedState.md) &) const<br> |
|  [**NullUserDefinedState**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedState.md) & | [**operator+=**](#function-operator_3) (const [**NullUserDefinedState**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedState.md) &) <br> |
|  [**NullUserDefinedState**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedState.md) | [**operator-**](#function-operator-) (const [**NullUserDefinedState**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedState.md) &) const<br> |
|  [**NullUserDefinedState**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedState.md) & | [**operator-=**](#function-operator-_1) (const [**NullUserDefinedState**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedState.md) &) <br> |
|  [**NullUserDefinedState**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedState.md) | [**operator/**](#function-operator_4) (const Unitless &) const<br> |
|  [**NullUserDefinedState**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedState.md) & | [**operator/=**](#function-operator_5) (const Unitless &) <br> |
|  bool | [**operator==**](#function-operator_6) (const [**NullUserDefinedState**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedState.md) &) const<br> |




























## Public Functions Documentation




### function force\_to\_double\_vector 

```C++
inline std::vector< double > astrea::astro::detail::NullUserDefinedState::force_to_double_vector () const
```




<hr>



### function from\_double\_vector 

```C++
inline void astrea::astro::detail::NullUserDefinedState::from_double_vector (
    const std::vector< double > &
) 
```




<hr>



### function get\_name 

```C++
inline std::string astrea::astro::detail::NullUserDefinedState::get_name () const
```




<hr>



### function operator\* 

```C++
inline NullUserDefinedState astrea::astro::detail::NullUserDefinedState::operator* (
    const Unitless &
) const
```




<hr>



### function operator\*= 

```C++
inline NullUserDefinedState & astrea::astro::detail::NullUserDefinedState::operator*= (
    const Unitless &
) 
```




<hr>



### function operator+ 

```C++
inline NullUserDefinedState astrea::astro::detail::NullUserDefinedState::operator+ (
    const NullUserDefinedState &
) const
```




<hr>



### function operator+= 

```C++
inline NullUserDefinedState & astrea::astro::detail::NullUserDefinedState::operator+= (
    const NullUserDefinedState &
) 
```




<hr>



### function operator- 

```C++
inline NullUserDefinedState astrea::astro::detail::NullUserDefinedState::operator- (
    const NullUserDefinedState &
) const
```




<hr>



### function operator-= 

```C++
inline NullUserDefinedState & astrea::astro::detail::NullUserDefinedState::operator-= (
    const NullUserDefinedState &
) 
```




<hr>



### function operator/ 

```C++
inline NullUserDefinedState astrea::astro::detail::NullUserDefinedState::operator/ (
    const Unitless &
) const
```




<hr>



### function operator/= 

```C++
inline NullUserDefinedState & astrea::astro::detail::NullUserDefinedState::operator/= (
    const Unitless &
) 
```




<hr>



### function operator== 

```C++
inline bool astrea::astro::detail::NullUserDefinedState::operator== (
    const NullUserDefinedState &
) const
```




<hr>## Friends Documentation





### friend operator&lt;&lt; 

```C++
inline std::ostream & astrea::astro::detail::NullUserDefinedState::operator<< (
    std::ostream & os,
    const NullUserDefinedState &
) 
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/UserDefinedState.hpp`

