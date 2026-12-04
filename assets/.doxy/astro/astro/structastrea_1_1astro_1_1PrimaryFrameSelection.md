

# Struct astrea::astro::PrimaryFrameSelection

**template &lt;typename&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**PrimaryFrameSelection**](structastrea_1_1astro_1_1PrimaryFrameSelection.md)



_Compile-time selection of astrea's primary inertial frame._ [More...](#detailed-description)

* `#include <frame_registry.fwd.hpp>`























## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  auto | [**axis**](#variable-axis)   = `[**axes::icrf**](structastrea_1_1astro_1_1axes_1_1icrf.md)`<br> |
|  auto | [**body**](#variable-body)   = `[**planets::Earth**](structastrea_1_1astro_1_1planets_1_1Earth.md)`<br> |










































## Detailed Description


Users may specialize this trait before including headers that depend on frames::primary (for example [**frame\_registry.hpp**](frame__registry_8hpp.md) / [**astro.hpp**](astro_8hpp.md)).


Example: 
```C++
#include <astro/frames/definitions/frame_registry.fwd.hpp>

namespace astrea::astro {
  template <>
  struct PrimaryFrameSelection<> {
      static constexpr auto body = planets::Mars;
      static constexpr auto axis = axes::j2000;
  };
}
```
 


    
## Public Static Attributes Documentation




### variable axis 

```C++
auto astrea::astro::PrimaryFrameSelection< typename >::axis;
```




<hr>



### variable body 

```C++
auto astrea::astro::PrimaryFrameSelection< typename >::body;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/frames/definitions/frame_registry.fwd.hpp`

