

# Struct astrea::astro::eop::EopInterpolant



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**eop**](namespaceastrea_1_1astro_1_1eop.md) **>** [**EopInterpolant**](structastrea_1_1astro_1_1eop_1_1EopInterpolant.md)



_Pair of bracketing Earth Orientation Parameters rows and the linear interpolation fraction between them._ 

* `#include <eop_interpolation.hpp>`





















## Public Attributes

| Type | Name |
| ---: | :--- |
|  Unitless | [**fraction**](#variable-fraction)  <br>_Interpolation fraction from lower to upper._  |
|  const EarthOrientationParameters::EopRow & | [**lower**](#variable-lower)  <br>_Row at or before the requested date._  |
|  const EarthOrientationParameters::EopRow & | [**upper**](#variable-upper)  <br>_Row at or after the requested date._  |
















## Public Functions

| Type | Name |
| ---: | :--- |
|  Value\_T | [**interpolate**](#function-interpolate) (Value\_T EarthOrientationParameters::EopRow::\* field) noexcept const<br>_Linearly interpolate an EOP field at the requested date._  |




























## Public Attributes Documentation




### variable fraction 

_Interpolation fraction from lower to upper._ 
```C++
Unitless astrea::astro::eop::EopInterpolant::fraction;
```




<hr>



### variable lower 

_Row at or before the requested date._ 
```C++
const EarthOrientationParameters::EopRow& astrea::astro::eop::EopInterpolant::lower;
```




<hr>



### variable upper 

_Row at or after the requested date._ 
```C++
const EarthOrientationParameters::EopRow& astrea::astro::eop::EopInterpolant::upper;
```




<hr>
## Public Functions Documentation




### function interpolate 

_Linearly interpolate an EOP field at the requested date._ 
```C++
template<typename Value_T>
inline Value_T astrea::astro::eop::EopInterpolant::interpolate (
    Value_T EarthOrientationParameters::EopRow::* field
) noexcept const
```





**Parameters:**


* `field` Pointer to the EOP row member to interpolate. 



**Returns:**

The interpolated value of the field. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/systems/eop_interpolation.hpp`

