

# Struct astrea::astro::detail::NullUserDefinedStatePartial



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**detail**](namespaceastrea_1_1astro_1_1detail.md) **>** [**NullUserDefinedStatePartial**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedStatePartial.md)



_A null implementation of a user-defined state partial, used as a default._ 

* `#include <UserDefinedStatePartial.hpp>`





































## Public Functions

| Type | Name |
| ---: | :--- |
|  std::vector&lt; double &gt; | [**force\_to\_double\_vector**](#function-force_to_double_vector) () const<br> |
|  void | [**from\_double\_vector**](#function-from_double_vector) (const std::vector&lt; double &gt; &) <br> |
|  std::string | [**get\_name**](#function-get_name) () const<br> |
|  [**NullUserDefinedStatePartial**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedStatePartial.md) | [**operator\***](#function-operator) (const Unitless &) const<br> |
|  [**NullUserDefinedStatePartial**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedStatePartial.md) & | [**operator\*=**](#function-operator_1) (const Unitless &) <br> |
|  [**NullUserDefinedStatePartial**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedStatePartial.md) | [**operator+**](#function-operator_2) (const [**NullUserDefinedStatePartial**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedStatePartial.md) &) const<br> |
|  [**NullUserDefinedStatePartial**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedStatePartial.md) & | [**operator+=**](#function-operator_3) (const [**NullUserDefinedStatePartial**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedStatePartial.md) &) <br> |
|  [**NullUserDefinedStatePartial**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedStatePartial.md) | [**operator-**](#function-operator-) (const [**NullUserDefinedStatePartial**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedStatePartial.md) &) const<br> |
|  [**NullUserDefinedStatePartial**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedStatePartial.md) & | [**operator-=**](#function-operator-_1) (const [**NullUserDefinedStatePartial**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedStatePartial.md) &) <br> |
|  [**NullUserDefinedStatePartial**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedStatePartial.md) | [**operator/**](#function-operator_4) (const Unitless &) const<br> |
|  [**NullUserDefinedStatePartial**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedStatePartial.md) & | [**operator/=**](#function-operator_5) (const Unitless &) <br> |
|  bool | [**operator==**](#function-operator_6) (const [**NullUserDefinedStatePartial**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedStatePartial.md) &) const<br> |




























## Public Functions Documentation




### function force\_to\_double\_vector 

```C++
inline std::vector< double > astrea::astro::detail::NullUserDefinedStatePartial::force_to_double_vector () const
```




<hr>



### function from\_double\_vector 

```C++
inline void astrea::astro::detail::NullUserDefinedStatePartial::from_double_vector (
    const std::vector< double > &
) 
```




<hr>



### function get\_name 

```C++
inline std::string astrea::astro::detail::NullUserDefinedStatePartial::get_name () const
```




<hr>



### function operator\* 

```C++
inline NullUserDefinedStatePartial astrea::astro::detail::NullUserDefinedStatePartial::operator* (
    const Unitless &
) const
```




<hr>



### function operator\*= 

```C++
inline NullUserDefinedStatePartial & astrea::astro::detail::NullUserDefinedStatePartial::operator*= (
    const Unitless &
) 
```




<hr>



### function operator+ 

```C++
inline NullUserDefinedStatePartial astrea::astro::detail::NullUserDefinedStatePartial::operator+ (
    const NullUserDefinedStatePartial &
) const
```




<hr>



### function operator+= 

```C++
inline NullUserDefinedStatePartial & astrea::astro::detail::NullUserDefinedStatePartial::operator+= (
    const NullUserDefinedStatePartial &
) 
```




<hr>



### function operator- 

```C++
inline NullUserDefinedStatePartial astrea::astro::detail::NullUserDefinedStatePartial::operator- (
    const NullUserDefinedStatePartial &
) const
```




<hr>



### function operator-= 

```C++
inline NullUserDefinedStatePartial & astrea::astro::detail::NullUserDefinedStatePartial::operator-= (
    const NullUserDefinedStatePartial &
) 
```




<hr>



### function operator/ 

```C++
inline NullUserDefinedStatePartial astrea::astro::detail::NullUserDefinedStatePartial::operator/ (
    const Unitless &
) const
```




<hr>



### function operator/= 

```C++
inline NullUserDefinedStatePartial & astrea::astro::detail::NullUserDefinedStatePartial::operator/= (
    const Unitless &
) 
```




<hr>



### function operator== 

```C++
inline bool astrea::astro::detail::NullUserDefinedStatePartial::operator== (
    const NullUserDefinedStatePartial &
) const
```




<hr>## Friends Documentation





### friend operator&lt;&lt; 

```C++
inline std::ostream & astrea::astro::detail::NullUserDefinedStatePartial::operator<< (
    std::ostream & os,
    const NullUserDefinedStatePartial &
) 
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/UserDefinedStatePartial.hpp`

