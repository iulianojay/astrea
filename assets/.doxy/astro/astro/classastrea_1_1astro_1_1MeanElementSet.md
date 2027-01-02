

# Class astrea::astro::MeanElementSet



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**MeanElementSet**](classastrea_1_1astro_1_1MeanElementSet.md)



_Mean (orbit-averaged) elements at an epoch._ [More...](#detailed-description)

* `#include <MeanElementSet.hpp>`





































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**MeanElementSet**](#function-meanelementset-12) () = default<br>_Default constructor._  |
|   | [**MeanElementSet**](#function-meanelementset-22) (const [**AveragedElements**](namespaceastrea_1_1astro.md#typedef-averagedelements) & elements, const [**Date**](classastrea_1_1astro_1_1Date.md) & epoch) <br>_Construct a mean element set._  |
|  const [**AveragedElements**](namespaceastrea_1_1astro.md#typedef-averagedelements) & | [**get\_elements**](#function-get_elements) () const<br>_Get the mean elements._  |
|  const [**Date**](classastrea_1_1astro_1_1Date.md) & | [**get\_epoch**](#function-get_epoch) () const<br>_Get the epoch._  |
|  void | [**set\_epoch**](#function-set_epoch) (const [**Date**](classastrea_1_1astro_1_1Date.md) & epoch) <br>_Set the epoch._  |




























## Detailed Description


Unlike a [**State**](classastrea_1_1astro_1_1State.md), a mean element set is not a position and velocity: it is the outcome of averaging the motion over an orbit, and only maps to an osculating state through a short-periodic model. It carries its epoch so it can be integrated in time by [**MeanElementIntegrator**](classastrea_1_1astro_1_1MeanElementIntegrator.md), which (like [**Integrator**](classastrea_1_1astro_1_1Integrator.md) for [**State**](classastrea_1_1astro_1_1State.md)) is the only user of its arithmetic. 


    
## Public Functions Documentation




### function MeanElementSet [1/2]

_Default constructor._ 
```C++
astrea::astro::MeanElementSet::MeanElementSet () = default
```




<hr>



### function MeanElementSet [2/2]

_Construct a mean element set._ 
```C++
astrea::astro::MeanElementSet::MeanElementSet (
    const AveragedElements & elements,
    const Date & epoch
) 
```





**Parameters:**


* `elements` The mean elements 
* `epoch` The epoch the elements describe 




        

<hr>



### function get\_elements 

_Get the mean elements._ 
```C++
inline const AveragedElements & astrea::astro::MeanElementSet::get_elements () const
```





**Returns:**

const [**AveragedElements**](namespaceastrea_1_1astro.md#typedef-averagedelements)& The mean elements 





        

<hr>



### function get\_epoch 

_Get the epoch._ 
```C++
inline const Date & astrea::astro::MeanElementSet::get_epoch () const
```





**Returns:**

const [**Date**](classastrea_1_1astro_1_1Date.md)& The epoch the elements describe 





        

<hr>



### function set\_epoch 

_Set the epoch._ 
```C++
inline void astrea::astro::MeanElementSet::set_epoch (
    const Date & epoch
) 
```





**Parameters:**


* `epoch` The epoch the elements describe 




        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/MeanElementSet.hpp`

