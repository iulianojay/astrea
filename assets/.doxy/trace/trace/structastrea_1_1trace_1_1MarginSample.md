

# Struct astrea::trace::MarginSample

**template &lt;typename Margin&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**trace**](namespaceastrea_1_1trace.md) **>** [**MarginSample**](structastrea_1_1trace_1_1MarginSample.md)



_A visibility margin sampled at a time._ [More...](#detailed-description)

* `#include <margin_rise_sets.hpp>`





















## Public Attributes

| Type | Name |
| ---: | :--- |
|  Margin | [**margin**](#variable-margin)  <br>_Visibility margin at the sample time._  |
|  Time | [**time**](#variable-time)  <br>_Sample time._  |












































## Detailed Description


The margin is any signed quantity that is non-negative when the target is visible and negative when it is not, e.g. the angle by which a target is inside a field of view.




**Template parameters:**


* `Margin` Quantity type of the margin. 




    
## Public Attributes Documentation




### variable margin 

_Visibility margin at the sample time._ 
```C++
Margin astrea::trace::MarginSample< Margin >::margin;
```




<hr>



### variable time 

_Sample time._ 
```C++
Time astrea::trace::MarginSample< Margin >::time;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/trace/trace/risesets/margin_rise_sets.hpp`

