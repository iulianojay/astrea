

# Class astrea::astro::EquinoctialVop



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**EquinoctialVop**](classastrea_1_1astro_1_1EquinoctialVop.md)



_Class implementing the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _VOP equations of motion._

* `#include <EquinoctialVop.hpp>`



Inherits the following classes: [astrea::astro::EquationsOfMotion](classastrea_1_1astro_1_1EquationsOfMotion.md)






















































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**EquinoctialVop**](#function-equinoctialvop-12) () = default<br>_Default constructor for the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _VOP class._ |
|   | [**EquinoctialVop**](#function-equinoctialvop-22) (const [**ForceModel**](classastrea_1_1astro_1_1ForceModel.md) & forces) <br>_Constructor for the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _VOP class._ |
| virtual std::unique\_ptr&lt; [**EquationsOfMotion**](classastrea_1_1astro_1_1EquationsOfMotion.md#function-equationsofmotion-12) &gt; | [**clone**](#function-clone) () override const<br>_Creates a deep copy of this_ [_**EquinoctialVop**_](classastrea_1_1astro_1_1EquinoctialVop.md) _object._ |
| virtual [**OrbitalElementPartials**](classastrea_1_1astro_1_1OrbitalElementPartials.md) | [**compute\_dynamics**](#function-compute_dynamics) (const [**State**](classastrea_1_1astro_1_1State.md) & state, const [**Vehicle**](classastrea_1_1astro_1_1Vehicle.md) & vehicle, const [**ForceVector**](namespaceastrea_1_1astro.md#typedef-forcevector)&lt; frames::primary &gt; & perts, const [**ForceVector**](namespaceastrea_1_1astro.md#typedef-forcevector)&lt; frames::primary &gt; & control) override const<br>_Computes the partial derivatives of the orbital elements using the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _VOP method._ |
| virtual std::size\_t | [**get\_expected\_set\_id**](#function-get_expected_set_id) () override const<br>_Returns the expected set of orbital elements for this equations of motion class._  |
|   | [**~EquinoctialVop**](#function-equinoctialvop) () = default<br>_Destructor for the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _VOP class._ |


## Public Functions inherited from astrea::astro::EquationsOfMotion

See [astrea::astro::EquationsOfMotion](classastrea_1_1astro_1_1EquationsOfMotion.md)

| Type | Name |
| ---: | :--- |
|   | [**EquationsOfMotion**](classastrea_1_1astro_1_1EquationsOfMotion.md#function-equationsofmotion-12) () = default<br>_Default constructor for the Equations of Motion class._  |
|   | [**EquationsOfMotion**](classastrea_1_1astro_1_1EquationsOfMotion.md#function-equationsofmotion-22) (const [**ForceModel**](classastrea_1_1astro_1_1ForceModel.md) & forces) <br>_Constructor for the Equations of Motion class that takes a_ [_**ForceModel**_](classastrea_1_1astro_1_1ForceModel.md) _._ |
| virtual std::unique\_ptr&lt; [**EquationsOfMotion**](classastrea_1_1astro_1_1EquationsOfMotion.md#function-equationsofmotion-12) &gt; | [**clone**](classastrea_1_1astro_1_1EquationsOfMotion.md#function-clone) () const = 0<br>_Creates a deep copy of this_ [_**EquationsOfMotion**_](classastrea_1_1astro_1_1EquationsOfMotion.md) _object._ |
|  [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md) | [**compute\_covariance\_rate**](classastrea_1_1astro_1_1EquationsOfMotion.md#function-compute_covariance_rate) (const [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) & jacobian, const [**Covariance**](classastrea_1_1astro_1_1Covariance.md) & covariance) const<br>_Computes the covariance rate given a_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _and a covariance matrix._ |
| virtual [**OrbitalElementPartials**](classastrea_1_1astro_1_1OrbitalElementPartials.md) | [**compute\_dynamics**](classastrea_1_1astro_1_1EquationsOfMotion.md#function-compute_dynamics) (const [**State**](classastrea_1_1astro_1_1State.md) & state, const [**Vehicle**](classastrea_1_1astro_1_1Vehicle.md) & vehicle, const [**ForceVector**](namespaceastrea_1_1astro.md#typedef-forcevector)&lt; frames::primary &gt; & perts, const [**ForceVector**](namespaceastrea_1_1astro.md#typedef-forcevector)&lt; frames::primary &gt; & control) const = 0<br>_Computes the partial derivatives of the orbital elements._  |
| virtual [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) | [**compute\_jacobian**](classastrea_1_1astro_1_1EquationsOfMotion.md#function-compute_jacobian) (const [**State**](classastrea_1_1astro_1_1State.md) & state, const [**Vehicle**](classastrea_1_1astro_1_1Vehicle.md) & vehicle) const<br>_Computes the continuous-time_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _of the state dynamics._ |
| virtual [**AttitudePartials**](classastrea_1_1astro_1_1AttitudePartials.md) | [**compute\_kinematics**](classastrea_1_1astro_1_1EquationsOfMotion.md#function-compute_kinematics) (const [**State**](classastrea_1_1astro_1_1State.md) & state, const [**Vehicle**](classastrea_1_1astro_1_1Vehicle.md) & vehicle, const [**TorqueVector**](namespaceastrea_1_1astro.md#typedef-torquevector)&lt; frames::primary &gt; & perts, const [**TorqueVector**](namespaceastrea_1_1astro.md#typedef-torquevector)&lt; frames::primary &gt; & control) const<br>_Computes the kinematic partial derivatives of the attitude._  |
| virtual [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md) | [**compute\_process\_noise**](classastrea_1_1astro_1_1EquationsOfMotion.md#function-compute_process_noise) (const [**State**](classastrea_1_1astro_1_1State.md) & state, const [**Vehicle**](classastrea_1_1astro_1_1Vehicle.md) & vehicle) const<br>_Computes the process noise matrix for the state dynamics._  |
| virtual [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) | [**compute\_user\_defined\_state\_partials**](classastrea_1_1astro_1_1EquationsOfMotion.md#function-compute_user_defined_state_partials) (const [**State**](classastrea_1_1astro_1_1State.md) & state, const [**Vehicle**](classastrea_1_1astro_1_1Vehicle.md) & vehicle, const [**Perturbation**](structastrea_1_1astro_1_1Perturbation.md) & perts, const [**Perturbation**](structastrea_1_1astro_1_1Perturbation.md) & control) const<br>_Computes the user-defined state partials._  |
| virtual std::size\_t | [**get\_expected\_set\_id**](classastrea_1_1astro_1_1EquationsOfMotion.md#function-get_expected_set_id) () const = 0<br>_Returns the expected set of orbital elements for this method._  |
|  [**StatePartial**](classastrea_1_1astro_1_1StatePartial.md) | [**operator()**](classastrea_1_1astro_1_1EquationsOfMotion.md#function-operator) (const [**State**](classastrea_1_1astro_1_1State.md) & state, const [**Vehicle**](classastrea_1_1astro_1_1Vehicle.md) & vehicle) const<br>_Computes the partial derivatives of the state._  |
|  void | [**set\_user\_defined\_state\_partial\_function**](classastrea_1_1astro_1_1EquationsOfMotion.md#function-set_user_defined_state_partial_function) (const UdsPartialFunc & func) <br>_Sets the function to compute user-defined state partials._  |
| virtual  | [**~EquationsOfMotion**](classastrea_1_1astro_1_1EquationsOfMotion.md#function-equationsofmotion) () = default<br>_Destructor for the Equations of Motion class._  |
















## Protected Attributes inherited from astrea::astro::EquationsOfMotion

See [astrea::astro::EquationsOfMotion](classastrea_1_1astro_1_1EquationsOfMotion.md)

| Type | Name |
| ---: | :--- |
|  [**ForceModel**](classastrea_1_1astro_1_1ForceModel.md) | [**forces**](classastrea_1_1astro_1_1EquationsOfMotion.md#variable-forces)  <br>_The force model used in the equations of motion._  |
|  UdsPartialFunc | [**udsPartialFunc**](classastrea_1_1astro_1_1EquationsOfMotion.md#variable-udspartialfunc)  <br>_Function to compute user-defined state partials._  |






































## Public Functions Documentation




### function EquinoctialVop [1/2]

_Default constructor for the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _VOP class._
```C++
astrea::astro::EquinoctialVop::EquinoctialVop () = default
```




<hr>



### function EquinoctialVop [2/2]

_Constructor for the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _VOP class._
```C++
astrea::astro::EquinoctialVop::EquinoctialVop (
    const ForceModel & forces
) 
```





**Parameters:**


* `forces` The force model to be used in the equations of motion. 




        

<hr>



### function clone 

_Creates a deep copy of this_ [_**EquinoctialVop**_](classastrea_1_1astro_1_1EquinoctialVop.md) _object._
```C++
inline virtual std::unique_ptr< EquationsOfMotion > astrea::astro::EquinoctialVop::clone () override const
```





**Returns:**

std::unique\_ptr&lt;EquationsOfMotion&gt; A unique pointer to the cloned [**EquinoctialVop**](classastrea_1_1astro_1_1EquinoctialVop.md) object. 





        
Implements [*astrea::astro::EquationsOfMotion::clone*](classastrea_1_1astro_1_1EquationsOfMotion.md#function-clone)


<hr>



### function compute\_dynamics 

_Computes the partial derivatives of the orbital elements using the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _VOP method._
```C++
virtual OrbitalElementPartials astrea::astro::EquinoctialVop::compute_dynamics (
    const State & state,
    const Vehicle & vehicle,
    const ForceVector < frames::primary > & perts,
    const ForceVector < frames::primary > & control
) override const
```





**Parameters:**


* `state` The current state of the vehicle. 
* `vehicle` The vehicle for which the equations of motion are being computed. 
* `perts` The perturbations acting on the vehicle. 
* `control` The control forces and torques produced by the vehicle. 



**Returns:**

[**OrbitalElementPartials**](classastrea_1_1astro_1_1OrbitalElementPartials.md) The computed partial derivatives of the orbital elements.


[https://spsweb.fltops.jpl.nasa.gov/portaldataops/mpg/MPG\_Docs/Source](https://spsweb.fltops.jpl.nasa.gov/portaldataops/mpg/MPG_Docs/Source)%20Docs/EquinoctalElements-modified.pdf 


        
Implements [*astrea::astro::EquationsOfMotion::compute\_dynamics*](classastrea_1_1astro_1_1EquationsOfMotion.md#function-compute_dynamics)


<hr>



### function get\_expected\_set\_id 

_Returns the expected set of orbital elements for this equations of motion class._ 
```C++
inline virtual std::size_t astrea::astro::EquinoctialVop::get_expected_set_id () override const
```





**Returns:**

std::size\_t The expected set id of orbital elements. 





        
Implements [*astrea::astro::EquationsOfMotion::get\_expected\_set\_id*](classastrea_1_1astro_1_1EquationsOfMotion.md#function-get_expected_set_id)


<hr>



### function ~EquinoctialVop 

_Destructor for the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _VOP class._
```C++
astrea::astro::EquinoctialVop::~EquinoctialVop () = default
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/propagation/equations_of_motion/EquinoctialVop.hpp`

