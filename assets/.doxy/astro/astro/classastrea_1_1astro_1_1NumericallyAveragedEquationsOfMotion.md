

# Class astrea::astro::NumericallyAveragedEquationsOfMotion



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**NumericallyAveragedEquationsOfMotion**](classastrea_1_1astro_1_1NumericallyAveragedEquationsOfMotion.md)



_Averages the Gauss variational equations of any force model (and the vehicle's thrust) over one orbit._ [More...](#detailed-description)

* `#include <NumericallyAveragedEquationsOfMotion.hpp>`



Inherits the following classes: [astrea::astro::AveragedEquationsOfMotion](classastrea_1_1astro_1_1AveragedEquationsOfMotion.md)






















































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**NumericallyAveragedEquationsOfMotion**](#function-numericallyaveragedequationsofmotion) (const [**ForceModel**](classastrea_1_1astro_1_1ForceModel.md) & forces={}, std::size\_t quadraturePoints=64, const GravParam & mu=[**get\_mu**](namespaceastrea_1_1astro.md#function-get_mu)&lt; frames::primary.origin &gt;()) <br>_Construct a new_ [_**NumericallyAveragedEquationsOfMotion**_](classastrea_1_1astro_1_1NumericallyAveragedEquationsOfMotion.md) _._ |
| virtual std::unique\_ptr&lt; [**AveragedEquationsOfMotion**](classastrea_1_1astro_1_1AveragedEquationsOfMotion.md) &gt; | [**clone**](#function-clone) () override const<br>_Create a deep copy._  |
| virtual [**MeanElementSetPartial**](classastrea_1_1astro_1_1MeanElementSetPartial.md) | [**compute\_rates**](#function-compute_rates) (const [**MeanElementSet**](classastrea_1_1astro_1_1MeanElementSet.md) & set, const [**Vehicle**](classastrea_1_1astro_1_1Vehicle.md) & vehicle) override const<br>_Compute the averaged rates of a mean element set._  |


## Public Functions inherited from astrea::astro::AveragedEquationsOfMotion

See [astrea::astro::AveragedEquationsOfMotion](classastrea_1_1astro_1_1AveragedEquationsOfMotion.md)

| Type | Name |
| ---: | :--- |
| virtual std::unique\_ptr&lt; [**AveragedEquationsOfMotion**](classastrea_1_1astro_1_1AveragedEquationsOfMotion.md) &gt; | [**clone**](classastrea_1_1astro_1_1AveragedEquationsOfMotion.md#function-clone) () const = 0<br>_Create a deep copy._  |
| virtual [**MeanElementSetPartial**](classastrea_1_1astro_1_1MeanElementSetPartial.md) | [**compute\_rates**](classastrea_1_1astro_1_1AveragedEquationsOfMotion.md#function-compute_rates) (const [**MeanElementSet**](classastrea_1_1astro_1_1MeanElementSet.md) & set, const [**Vehicle**](classastrea_1_1astro_1_1Vehicle.md) & vehicle) const = 0<br>_Compute the averaged rates of a mean element set._  |
| virtual  | [**~AveragedEquationsOfMotion**](classastrea_1_1astro_1_1AveragedEquationsOfMotion.md#function-averagedequationsofmotion) () = default<br>_Destroy the_ [_**AveragedEquationsOfMotion**_](classastrea_1_1astro_1_1AveragedEquationsOfMotion.md) _._ |






















































## Detailed Description


The approach of the Draper Semianalytical Satellite Theory, to first order: the mean elements are treated as osculating, the orbit is sampled at equally spaced mean longitudes (equal time steps), and at each sample the perturbing acceleration (force model plus the vehicle's control authority) moves the elements by the Gauss variational equations. Their average is the secular and long-period rate; the two-body mean motion is added to the mean longitude rate. Every sample is taken at the set's epoch, so time-dependent forces (third bodies, atmosphere) are frozen over the orbit being averaged.


The Gauss variations are evaluated as a central difference of the nonsingular DSST coordinate conversion along the velocity change the acceleration produces, which is exact for the linear velocity dependence of the variations.


Smooth forces are averaged with equally spaced samples, which converges spectrally. The vehicle's thrust may switch on and off around the orbit ([**ArcThrustVehicle**](classastrea_1_1astro_1_1ArcThrustVehicle.md)), so it is sampled in the local RIC frame on a grid four times finer, each switch is located by bisection, and each piece between switches is integrated with 8-point Gauss-Legendre over spans of at most 45 deg; thrust without switches is averaged like the smooth forces. Thrust arcs narrower than the search grid's spacing (360 deg / (4 x quadraturePoints)) may be missed. 


    
## Public Functions Documentation




### function NumericallyAveragedEquationsOfMotion 

_Construct a new_ [_**NumericallyAveragedEquationsOfMotion**_](classastrea_1_1astro_1_1NumericallyAveragedEquationsOfMotion.md) _._
```C++
explicit astrea::astro::NumericallyAveragedEquationsOfMotion::NumericallyAveragedEquationsOfMotion (
    const ForceModel & forces={},
    std::size_t quadraturePoints=64,
    const GravParam & mu=get_mu < frames::primary.origin >()
) 
```





**Parameters:**


* `forces` The perturbing forces to average (empty for two-body motion plus the vehicle's thrust) 
* `quadraturePoints` The number of equally spaced mean-longitude samples per orbit 
* `mu` The gravitational parameter of the central body 



**Exception:**


* `std::invalid_argument` If fewer than four quadrature points are requested 




        

<hr>



### function clone 

_Create a deep copy._ 
```C++
inline virtual std::unique_ptr< AveragedEquationsOfMotion > astrea::astro::NumericallyAveragedEquationsOfMotion::clone () override const
```





**Returns:**

std::unique\_ptr&lt;AveragedEquationsOfMotion&gt; The copy 





        
Implements [*astrea::astro::AveragedEquationsOfMotion::clone*](classastrea_1_1astro_1_1AveragedEquationsOfMotion.md#function-clone)


<hr>



### function compute\_rates 

_Compute the averaged rates of a mean element set._ 
```C++
virtual MeanElementSetPartial astrea::astro::NumericallyAveragedEquationsOfMotion::compute_rates (
    const MeanElementSet & set,
    const Vehicle & vehicle
) override const
```





**Parameters:**


* `set` The mean elements and their epoch 
* `vehicle` The vehicle (its mass, drag and radiation properties, and any thrust it commands) 



**Returns:**

[**MeanElementSetPartial**](classastrea_1_1astro_1_1MeanElementSetPartial.md) The averaged rates 





        
Implements [*astrea::astro::AveragedEquationsOfMotion::compute\_rates*](classastrea_1_1astro_1_1AveragedEquationsOfMotion.md#function-compute_rates)


<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/propagation/equations_of_motion/NumericallyAveragedEquationsOfMotion.hpp`

