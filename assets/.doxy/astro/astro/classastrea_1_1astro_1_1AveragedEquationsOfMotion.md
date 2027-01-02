

# Class astrea::astro::AveragedEquationsOfMotion



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**AveragedEquationsOfMotion**](classastrea_1_1astro_1_1AveragedEquationsOfMotion.md)



_The rates of a mean element set: the motion averaged over one orbit._ [More...](#detailed-description)

* `#include <AveragedEquationsOfMotion.hpp>`





Inherited by the following classes: [astrea::astro::NumericallyAveragedEquationsOfMotion](classastrea_1_1astro_1_1NumericallyAveragedEquationsOfMotion.md)
































## Public Functions

| Type | Name |
| ---: | :--- |
| virtual std::unique\_ptr&lt; [**AveragedEquationsOfMotion**](classastrea_1_1astro_1_1AveragedEquationsOfMotion.md) &gt; | [**clone**](#function-clone) () const = 0<br>_Create a deep copy._  |
| virtual [**MeanElementSetPartial**](classastrea_1_1astro_1_1MeanElementSetPartial.md) | [**compute\_rates**](#function-compute_rates) (const [**MeanElementSet**](classastrea_1_1astro_1_1MeanElementSet.md) & set, const [**Vehicle**](classastrea_1_1astro_1_1Vehicle.md) & vehicle) const = 0<br>_Compute the averaged rates of a mean element set._  |
| virtual  | [**~AveragedEquationsOfMotion**](#function-averagedequationsofmotion) () = default<br>_Destroy the_ [_**AveragedEquationsOfMotion**_](classastrea_1_1astro_1_1AveragedEquationsOfMotion.md) _._ |




























## Detailed Description


Short-periodic motion within an orbit is averaged out, so the rates vary slowly and the elements can be integrated with steps of hours to days ([**MeanElementIntegrator**](classastrea_1_1astro_1_1MeanElementIntegrator.md)). 


    
## Public Functions Documentation




### function clone 

_Create a deep copy._ 
```C++
virtual std::unique_ptr< AveragedEquationsOfMotion > astrea::astro::AveragedEquationsOfMotion::clone () const = 0
```





**Returns:**

std::unique\_ptr&lt;AveragedEquationsOfMotion&gt; The copy 





        

<hr>



### function compute\_rates 

_Compute the averaged rates of a mean element set._ 
```C++
virtual MeanElementSetPartial astrea::astro::AveragedEquationsOfMotion::compute_rates (
    const MeanElementSet & set,
    const Vehicle & vehicle
) const = 0
```





**Parameters:**


* `set` The mean elements and their epoch 
* `vehicle` The vehicle (its mass, drag and radiation properties, and any thrust it commands) 



**Returns:**

[**MeanElementSetPartial**](classastrea_1_1astro_1_1MeanElementSetPartial.md) The averaged rates 





        

<hr>



### function ~AveragedEquationsOfMotion 

_Destroy the_ [_**AveragedEquationsOfMotion**_](classastrea_1_1astro_1_1AveragedEquationsOfMotion.md) _._
```C++
virtual astrea::astro::AveragedEquationsOfMotion::~AveragedEquationsOfMotion () = default
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/propagation/equations_of_motion/AveragedEquationsOfMotion.hpp`

