

# Namespace astrea::astro::eop



[**Namespace List**](namespaces.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**eop**](namespaceastrea_1_1astro_1_1eop.md)




















## Classes

| Type | Name |
| ---: | :--- |
| struct | [**EopInterpolant**](structastrea_1_1astro_1_1eop_1_1EopInterpolant.md) <br>_Pair of bracketing Earth Orientation Parameters rows and the linear interpolation fraction between them._  |






















## Public Functions

| Type | Name |
| ---: | :--- |
|  [**EopInterpolant**](structastrea_1_1astro_1_1eop_1_1EopInterpolant.md) | [**get\_eop\_interpolant**](#function-get_eop_interpolant) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) noexcept<br>_Find the Earth Orientation Parameters rows bracketing a given date._  |




























## Public Functions Documentation




### function get\_eop\_interpolant 

_Find the Earth Orientation Parameters rows bracketing a given date._ 
```C++
inline EopInterpolant astrea::astro::eop::get_eop_interpolant (
    const Date & date
) noexcept
```



Dates outside the tabulated range are clamped to the first or last row.




**Parameters:**


* `date` The date (UTC) for which to find the bracketing rows. 



**Returns:**

[**EopInterpolant**](structastrea_1_1astro_1_1eop_1_1EopInterpolant.md) The bracketing rows and interpolation fraction. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/systems/eop_interpolation.hpp`

