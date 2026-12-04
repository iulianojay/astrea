

# Struct astrea::astro::StateSpec

**template &lt;typename OrbitalElements\_T, typename Attitude\_T, typename UserDefinedElements\_T&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**StateSpec**](structastrea_1_1astro_1_1StateSpec.md)






















## Public Types

| Type | Name |
| ---: | :--- |
| typedef Attitude\_T | [**Attitude**](#typedef-attitude)  <br> |
| typedef OrbitalElements\_T | [**OrbitalElements**](#typedef-orbitalelements)  <br> |
| typedef UserDefinedElements\_T | [**UserDefinedElements**](#typedef-userdefinedelements)  <br> |






## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  auto | [**frame**](#variable-frame)   = `OrbitalElements::frame`<br> |
|  unsigned | [**id**](#variable-id)   = `assign\_id()`<br> |














## Public Functions

| Type | Name |
| ---: | :--- |
|  std::size\_t | [**attitude\_size**](#function-attitude_size) () const<br> |
|  bool | [**has\_attitude**](#function-has_attitude) () const<br> |
|  bool | [**has\_user\_defined\_elements**](#function-has_user_defined_elements) () const<br> |
|  std::size\_t | [**orbital\_elements\_size**](#function-orbital_elements_size) () const<br> |
|  std::size\_t | [**size**](#function-size) () const<br> |
|  std::size\_t | [**user\_defined\_elements\_size**](#function-user_defined_elements_size) () const<br> |




























## Public Types Documentation




### typedef Attitude 

```C++
using astrea::astro::StateSpec< OrbitalElements_T, Attitude_T, UserDefinedElements_T >::Attitude =  Attitude_T;
```




<hr>



### typedef OrbitalElements 

```C++
using astrea::astro::StateSpec< OrbitalElements_T, Attitude_T, UserDefinedElements_T >::OrbitalElements =  OrbitalElements_T;
```




<hr>



### typedef UserDefinedElements 

```C++
using astrea::astro::StateSpec< OrbitalElements_T, Attitude_T, UserDefinedElements_T >::UserDefinedElements =  UserDefinedElements_T;
```




<hr>
## Public Static Attributes Documentation




### variable frame 

```C++
auto astrea::astro::StateSpec< OrbitalElements_T, Attitude_T, UserDefinedElements_T >::frame;
```




<hr>



### variable id 

```C++
unsigned astrea::astro::StateSpec< OrbitalElements_T, Attitude_T, UserDefinedElements_T >::id;
```




<hr>
## Public Functions Documentation




### function attitude\_size 

```C++
inline std::size_t astrea::astro::StateSpec::attitude_size () const
```




<hr>



### function has\_attitude 

```C++
inline bool astrea::astro::StateSpec::has_attitude () const
```




<hr>



### function has\_user\_defined\_elements 

```C++
inline bool astrea::astro::StateSpec::has_user_defined_elements () const
```




<hr>



### function orbital\_elements\_size 

```C++
inline std::size_t astrea::astro::StateSpec::orbital_elements_size () const
```




<hr>



### function size 

```C++
inline std::size_t astrea::astro::StateSpec::size () const
```




<hr>



### function user\_defined\_elements\_size 

```C++
inline std::size_t astrea::astro::StateSpec::user_defined_elements_size () const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/framework/StateSpec.hpp`

