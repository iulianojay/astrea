

# Class astrea::astro::MeanElementHistory



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**MeanElementHistory**](classastrea_1_1astro_1_1MeanElementHistory.md)



_Mean element sets in increasing epoch order, from a_ [_**MeanElementIntegrator**_](classastrea_1_1astro_1_1MeanElementIntegrator.md) _._

* `#include <MeanElementHistory.hpp>`





































## Public Functions

| Type | Name |
| ---: | :--- |
|  void | [**append**](#function-append) (const [**MeanElementSet**](classastrea_1_1astro_1_1MeanElementSet.md) & set) <br>_Add a set after the last one._  |
|  const [**MeanElementSet**](classastrea_1_1astro_1_1MeanElementSet.md) & | [**get\_first**](#function-get_first) () const<br>_Get the first recorded set._  |
|  const [**MeanElementSet**](classastrea_1_1astro_1_1MeanElementSet.md) & | [**get\_last**](#function-get_last) () const<br>_Get the last recorded set._  |
|  [**MeanElementSet**](classastrea_1_1astro_1_1MeanElementSet.md) | [**get\_set\_at**](#function-get_set_at) (const [**Date**](classastrea_1_1astro_1_1Date.md) & epoch) const<br>_Interpolate the mean elements at an epoch (linearly between neighbouring sets)._  |
|  const std::vector&lt; [**MeanElementSet**](classastrea_1_1astro_1_1MeanElementSet.md) &gt; & | [**get\_sets**](#function-get_sets) () const<br>_Get every recorded set._  |
|  void | [**prepend**](#function-prepend) (const [**MeanElementSet**](classastrea_1_1astro_1_1MeanElementSet.md) & set) <br>_Add a set before the first one._  |




























## Public Functions Documentation




### function append 

_Add a set after the last one._ 
```C++
inline void astrea::astro::MeanElementHistory::append (
    const MeanElementSet & set
) 
```





**Parameters:**


* `set` The set 




        

<hr>



### function get\_first 

_Get the first recorded set._ 
```C++
const MeanElementSet & astrea::astro::MeanElementHistory::get_first () const
```





**Returns:**

const [**MeanElementSet**](classastrea_1_1astro_1_1MeanElementSet.md)& The earliest set 




**Exception:**


* `std::out_of_range` If the history is empty 




        

<hr>



### function get\_last 

_Get the last recorded set._ 
```C++
const MeanElementSet & astrea::astro::MeanElementHistory::get_last () const
```





**Returns:**

const [**MeanElementSet**](classastrea_1_1astro_1_1MeanElementSet.md)& The latest set 




**Exception:**


* `std::out_of_range` If the history is empty 




        

<hr>



### function get\_set\_at 

_Interpolate the mean elements at an epoch (linearly between neighbouring sets)._ 
```C++
MeanElementSet astrea::astro::MeanElementHistory::get_set_at (
    const Date & epoch
) const
```



The mean longitude is unwrapped by integration, so linear interpolation is continuous across orbits.




**Parameters:**


* `epoch` The epoch 



**Returns:**

[**MeanElementSet**](classastrea_1_1astro_1_1MeanElementSet.md) The interpolated set 




**Exception:**


* `std::out_of_range` If the epoch is outside the history 




        

<hr>



### function get\_sets 

_Get every recorded set._ 
```C++
inline const std::vector< MeanElementSet > & astrea::astro::MeanElementHistory::get_sets () const
```





**Returns:**

const std::vector&lt;MeanElementSet&gt;& The sets, in increasing epoch order 





        

<hr>



### function prepend 

_Add a set before the first one._ 
```C++
inline void astrea::astro::MeanElementHistory::prepend (
    const MeanElementSet & set
) 
```





**Parameters:**


* `set` The set 




        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/MeanElementHistory.hpp`

