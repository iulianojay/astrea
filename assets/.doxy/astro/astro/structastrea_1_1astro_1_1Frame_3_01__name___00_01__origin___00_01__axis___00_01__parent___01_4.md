

# Struct astrea::astro::Frame&lt; \_name\_, \_origin\_, \_axis\_, \_parent\_ &gt;

**template &lt;mp\_units::symbol\_text \_name\_, IsOrigin auto \_origin\_, IsAxis auto \_axis\_, IsFrame auto \_parent\_&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**Frame&lt; \_name\_, \_origin\_, \_axis\_, \_parent\_ &gt;**](structastrea_1_1astro_1_1Frame_3_01__name___00_01__origin___00_01__axis___00_01__parent___01_4.md)



[_**Frame**_](structastrea_1_1astro_1_1Frame.md) _with origin, axis, and parent (no name)._[More...](#detailed-description)

* `#include <Frame.hpp>`



Inherits the following classes: [astrea::astro::detail::FrameBase](structastrea_1_1astro_1_1detail_1_1FrameBase.md)


























## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  auto | [**axis**](#variable-axis)   = `\_axis\_`<br>_The axis type of the frame._  |
|  auto | [**name**](#variable-name)   = `\_name\_`<br>_The name of the frame._  |
|  auto | [**origin**](#variable-origin)   = `\_origin\_`<br>_The central body associated with the frame._  |
|  auto | [**parent**](#variable-parent)   = `\_parent\_`<br>_The parent frame of this frame._  |




















































































## Detailed Description


[**Frame**](structastrea_1_1astro_1_1Frame.md) with name, origin, axis, and parent. 


    
## Public Static Attributes Documentation




### variable axis 

_The axis type of the frame._ 
```C++
auto astrea::astro::Frame< _name_, _origin_, _axis_, _parent_ >::axis;
```




<hr>



### variable name 

_The name of the frame._ 
```C++
auto astrea::astro::Frame< _name_, _origin_, _axis_, _parent_ >::name;
```




<hr>



### variable origin 

_The central body associated with the frame._ 
```C++
auto astrea::astro::Frame< _name_, _origin_, _axis_, _parent_ >::origin;
```




<hr>



### variable parent 

_The parent frame of this frame._ 
```C++
auto astrea::astro::Frame< _name_, _origin_, _axis_, _parent_ >::parent;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/frames/framework/Frame.hpp`

