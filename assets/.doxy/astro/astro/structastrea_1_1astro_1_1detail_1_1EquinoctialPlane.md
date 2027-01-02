

# Struct astrea::astro::detail::EquinoctialPlane

**template &lt;IsFrame auto frame&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**detail**](namespaceastrea_1_1astro_1_1detail.md) **>** [**EquinoctialPlane**](structastrea_1_1astro_1_1detail_1_1EquinoctialPlane.md)



_The unit vectors f and g of the direct equinoctial frame, spanning the orbit plane._ [More...](#detailed-description)






















## Public Attributes

| Type | Name |
| ---: | :--- |
|  [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt; Unitless, frame &gt; | [**f**](#variable-f)  <br>_The in-plane reference direction._  |
|  [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt; Unitless, frame &gt; | [**g**](#variable-g)  <br>_In the orbit plane, 90 degrees ahead of f._  |












































## Detailed Description




**Template parameters:**


* `frame` The reference frame 




    
## Public Attributes Documentation




### variable f 

_The in-plane reference direction._ 
```C++
CartesianVector<Unitless, frame> astrea::astro::detail::EquinoctialPlane< frame >::f;
```




<hr>



### variable g 

_In the orbit plane, 90 degrees ahead of f._ 
```C++
CartesianVector<Unitless, frame> astrea::astro::detail::EquinoctialPlane< frame >::g;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/orbital_elements/OsculatingDsstCoordinates.ipp`

