

# Struct astrea::astro::uniform\_element\_array\_impl&lt; size, Element\_T, std::index\_sequence&lt; I... &gt; &gt;

**template &lt;std::size\_t size, typename Element\_T, std::size\_t... I&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**uniform\_element\_array\_impl&lt; size, Element\_T, std::index\_sequence&lt; I... &gt; &gt;**](structastrea_1_1astro_1_1uniform__element__array__impl_3_01size_00_01Element__T_00_01std_1_1inde505323003a2db73f98650448953019ea.md)






















## Public Types

| Type | Name |
| ---: | :--- |
| typedef [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md)&lt; size, 1, std::conditional\_t&lt; true, Element\_T, std::integral\_constant&lt; std::size\_t, I &gt; &gt;... &gt; | [**type**](#typedef-type)  <br> |
















































## Public Types Documentation




### typedef type 

```C++
using astrea::astro::uniform_element_array_impl< size, Element_T, std::index_sequence< I... > >::type =  ElementMatrix<size, 1, std::conditional_t<true, Element_T, std::integral_constant<std::size_t, I>>...>;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/framework/ElementMatrix.hpp`

