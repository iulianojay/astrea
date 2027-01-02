

# Class astrea::astro::ProfiledThrustVehicle



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**ProfiledThrustVehicle**](classastrea_1_1astro_1_1ProfiledThrustVehicle.md)



_A spacecraft that also flies a piecewise-constant thrust profile._ [More...](#detailed-description)

* `#include <ProfiledThrustVehicle.hpp>`



Inherits the following classes: [astrea::astro::Spacecraft](classastrea_1_1astro_1_1Spacecraft.md)


































## Public Static Attributes inherited from astrea::astro::Spacecraft

See [astrea::astro::Spacecraft](classastrea_1_1astro_1_1Spacecraft.md)

| Type | Name |
| ---: | :--- |
|  Unitless | [**DEFAULT\_COEFFICIENT\_OF\_DRAG**](classastrea_1_1astro_1_1Spacecraft.md#variable-default_coefficient_of_drag)   = `2.2 \* mp\_units::one`<br> |
|  Unitless | [**DEFAULT\_COEFFICIENT\_OF\_LIFT**](classastrea_1_1astro_1_1Spacecraft.md#variable-default_coefficient_of_lift)   = `0.9 \* mp\_units::one`<br> |
|  Unitless | [**DEFAULT\_COEFFICIENT\_OF\_REFLECTIVITY**](classastrea_1_1astro_1_1Spacecraft.md#variable-default_coefficient_of_reflectivity)   = `1.1 \* mp\_units::one`<br> |
|  [**InertiaTensor**](classastrea_1_1astro_1_1InertiaTensor.md)&lt; [**frames::dynamic::body**](structastrea_1_1astro_1_1frames_1_1dynamic_1_1body.md) &gt; | [**DEFAULT\_INERTIA\_TENSOR**](classastrea_1_1astro_1_1Spacecraft.md#variable-default_inertia_tensor)   = `/* multi line expression */`<br> |
|  SurfaceArea | [**DEFAULT\_LIFT\_AREA**](classastrea_1_1astro_1_1Spacecraft.md#variable-default_lift_area)   = `1.0 \* mp\_units::si::unit\_symbols::m \* mp\_units::si::unit\_symbols::m`<br> |
|  Mass | [**DEFAULT\_MASS**](classastrea_1_1astro_1_1Spacecraft.md#variable-default_mass)   = `1000.0 \* mp\_units::si::unit\_symbols::kg`<br> |
|  SurfaceArea | [**DEFAULT\_RAM\_AREA**](classastrea_1_1astro_1_1Spacecraft.md#variable-default_ram_area)   = `1.0 \* mp\_units::si::unit\_symbols::m \* mp\_units::si::unit\_symbols::m`<br> |
|  SurfaceArea | [**DEFAULT\_SOLAR\_AREA**](classastrea_1_1astro_1_1Spacecraft.md#variable-default_solar_area)   = `1.0 \* mp\_units::si::unit\_symbols::m \* mp\_units::si::unit\_symbols::m`<br> |








































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ProfiledThrustVehicle**](#function-profiledthrustvehicle-12) () = default<br>_Construct a default spacecraft with an empty (never thrusting) profile._  |
|   | [**ProfiledThrustVehicle**](#function-profiledthrustvehicle-22) (const [**Spacecraft**](classastrea_1_1astro_1_1Spacecraft.md#function-spacecraft-12) & spacecraft, const [**ThrustProfile**](classastrea_1_1astro_1_1ThrustProfile.md) & thrustProfile) <br>_Construct a new_ [_**ProfiledThrustVehicle**_](classastrea_1_1astro_1_1ProfiledThrustVehicle.md) _._ |
|  [**Perturbation**](structastrea_1_1astro_1_1Perturbation.md) | [**get\_control\_authority**](#function-get_control_authority) (const [**State**](classastrea_1_1astro_1_1State.md) & state) const<br>_Get the spacecraft's control authority plus the profile's thrust at the state's epoch._  |
|  const [**ThrustProfile**](classastrea_1_1astro_1_1ThrustProfile.md) & | [**get\_thrust\_profile**](#function-get_thrust_profile) () const<br>_Get the thrust profile this vehicle flies._  |


## Public Functions inherited from astrea::astro::Spacecraft

See [astrea::astro::Spacecraft](classastrea_1_1astro_1_1Spacecraft.md)

| Type | Name |
| ---: | :--- |
|   | [**Spacecraft**](classastrea_1_1astro_1_1Spacecraft.md#function-spacecraft-12) () <br>_Default constructor for_ [_**Spacecraft**_](classastrea_1_1astro_1_1Spacecraft.md) _._ |
|   | [**Spacecraft**](classastrea_1_1astro_1_1Spacecraft.md#function-spacecraft-22) (const [**GeneralPerturbations**](structastrea_1_1astro_1_1GeneralPerturbations.md) & gp) <br>_Constructs a_ [_**Spacecraft**_](classastrea_1_1astro_1_1Spacecraft.md) _with a_[_**GeneralPerturbations**_](structastrea_1_1astro_1_1GeneralPerturbations.md) _object._ |
|  Unitless | [**get\_coefficient\_of\_drag**](classastrea_1_1astro_1_1Spacecraft.md#function-get_coefficient_of_drag) (const [**State**](classastrea_1_1astro_1_1State.md) & state) const<br>_Gets the coefficients of drag, lift, and reflectivity._  |
|  Unitless | [**get\_coefficient\_of\_lift**](classastrea_1_1astro_1_1Spacecraft.md#function-get_coefficient_of_lift) (const [**State**](classastrea_1_1astro_1_1State.md) & state) const<br>_Gets the coefficient of lift._  |
|  Unitless | [**get\_coefficient\_of\_reflectivity**](classastrea_1_1astro_1_1Spacecraft.md#function-get_coefficient_of_reflectivity) (const [**State**](classastrea_1_1astro_1_1State.md) & state) const<br>_Gets the coefficient of reflectivity._  |
|  [**Perturbation**](structastrea_1_1astro_1_1Perturbation.md) | [**get\_control\_authority**](classastrea_1_1astro_1_1Spacecraft.md#function-get_control_authority) (const [**State**](classastrea_1_1astro_1_1State.md) & state) const<br>_Gets the thrust of the spacecraft._  |
| virtual std::size\_t | [**get\_id**](classastrea_1_1astro_1_1Spacecraft.md#function-get_id) () override const<br>_Gets the unique identifier of the spacecraft._  |
|  [**InertiaTensor**](classastrea_1_1astro_1_1InertiaTensor.md)&lt; [**frames::dynamic::body**](structastrea_1_1astro_1_1frames_1_1dynamic_1_1body.md) &gt; | [**get\_inertia\_tensor**](classastrea_1_1astro_1_1Spacecraft.md#function-get_inertia_tensor) (const [**State**](classastrea_1_1astro_1_1State.md) & state) const<br>_Gets the inertia tensor of the spacecraft._  |
|  [**State**](classastrea_1_1astro_1_1State.md) & | [**get\_initial\_state**](classastrea_1_1astro_1_1Spacecraft.md#function-get_initial_state-12) () <br>_Gets the initial state of the spacecraft._  |
|  const [**State**](classastrea_1_1astro_1_1State.md) & | [**get\_initial\_state**](classastrea_1_1astro_1_1Spacecraft.md#function-get_initial_state-22) () const<br>_Gets the initial state of the spacecraft._  |
|  SurfaceArea | [**get\_lift\_area**](classastrea_1_1astro_1_1Spacecraft.md#function-get_lift_area) (const [**State**](classastrea_1_1astro_1_1State.md) & state) const<br>_Gets the lift area of the spacecraft._  |
| virtual Mass | [**get\_mass**](classastrea_1_1astro_1_1Spacecraft.md#function-get_mass) (const [**State**](classastrea_1_1astro_1_1State.md) & state) const<br>_Gets the mass of the spacecraft._  |
|  std::string | [**get\_name**](classastrea_1_1astro_1_1Spacecraft.md#function-get_name) () const<br>_Gets the name of the spacecraft._  |
| virtual [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; frames::primary &gt; | [**get\_position**](classastrea_1_1astro_1_1Spacecraft.md#function-get_position) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) override const<br>_Gets the inertial position of the spacecraft at a specific date._  |
|  SurfaceArea | [**get\_ram\_area**](classastrea_1_1astro_1_1Spacecraft.md#function-get_ram_area) (const [**State**](classastrea_1_1astro_1_1State.md) & state) const<br>_Gets the surface areas for ram, solar, and lift._  |
|  SurfaceArea | [**get\_solar\_area**](classastrea_1_1astro_1_1Spacecraft.md#function-get_solar_area) (const [**State**](classastrea_1_1astro_1_1State.md) & state) const<br>_Gets the solar area of the spacecraft._  |
|  [**StateHistory**](classastrea_1_1astro_1_1StateHistory.md) & | [**get\_state\_history**](classastrea_1_1astro_1_1Spacecraft.md#function-get_state_history-12) () <br>_Gets the state history of the spacecraft._  |
|  const [**StateHistory**](classastrea_1_1astro_1_1StateHistory.md) & | [**get\_state\_history**](classastrea_1_1astro_1_1Spacecraft.md#function-get_state_history-22) () const<br>_Gets the state history of the spacecraft._  |
| virtual [**VelocityVector**](namespaceastrea_1_1astro.md#typedef-velocityvector)&lt; frames::primary &gt; | [**get\_velocity**](classastrea_1_1astro_1_1Spacecraft.md#function-get_velocity) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) override const<br>_Gets the inertial velocity of the spacecraft at a specific date._  |
|  bool | [**operator==**](classastrea_1_1astro_1_1Spacecraft.md#function-operator) (const [**Spacecraft**](classastrea_1_1astro_1_1Spacecraft.md#function-spacecraft-12) & other) const<br>_Equality operator to compare two_ [_**Spacecraft**_](classastrea_1_1astro_1_1Spacecraft.md) _objects._ |
|  void | [**set\_coefficient\_of\_drag**](classastrea_1_1astro_1_1Spacecraft.md#function-set_coefficient_of_drag) (const Unitless & cd) <br>_Sets the coefficients of drag._  |
|  void | [**set\_coefficient\_of\_lift**](classastrea_1_1astro_1_1Spacecraft.md#function-set_coefficient_of_lift) (const Unitless & cl) <br>_Sets the coefficient of lift._  |
|  void | [**set\_coefficient\_of\_reflectivity**](classastrea_1_1astro_1_1Spacecraft.md#function-set_coefficient_of_reflectivity) (const Unitless & cr) <br>_Sets the coefficient of reflectivity._  |
|  void | [**set\_inertia\_tensor**](classastrea_1_1astro_1_1Spacecraft.md#function-set_inertia_tensor) (const [**InertiaTensor**](classastrea_1_1astro_1_1InertiaTensor.md)&lt; [**frames::dynamic::body**](structastrea_1_1astro_1_1frames_1_1dynamic_1_1body.md) &gt; & inertiaTensor) <br>_Sets the inertia tensor of the spacecraft._  |
|  void | [**set\_lift\_area**](classastrea_1_1astro_1_1Spacecraft.md#function-set_lift_area) (const SurfaceArea & liftArea) <br>_Sets the lift area of the spacecraft._  |
|  void | [**set\_mass**](classastrea_1_1astro_1_1Spacecraft.md#function-set_mass) (const Mass & mass) <br>_Sets the mass of the spacecraft._  |
|  void | [**set\_name**](classastrea_1_1astro_1_1Spacecraft.md#function-set_name) (const std::string & name) <br>_Sets the name of the spacecraft._  |
|  void | [**set\_ram\_area**](classastrea_1_1astro_1_1Spacecraft.md#function-set_ram_area) (const SurfaceArea & ramArea) <br>_Sets the surface area for ram._  |
|  void | [**set\_solar\_area**](classastrea_1_1astro_1_1Spacecraft.md#function-set_solar_area) (const SurfaceArea & solarArea) <br>_Sets the solar area of the spacecraft._  |
|  void | [**set\_state\_history**](classastrea_1_1astro_1_1Spacecraft.md#function-set_state_history) (const [**StateHistory**](classastrea_1_1astro_1_1StateHistory.md) & history) <br>_Stores the state history of the spacecraft._  |
|  void | [**store\_state**](classastrea_1_1astro_1_1Spacecraft.md#function-store_state) (const [**State**](classastrea_1_1astro_1_1State.md) & state) <br>_Stores a single state in the spacecraft's state history._  |
| virtual  | [**~Spacecraft**](classastrea_1_1astro_1_1Spacecraft.md#function-spacecraft) () = default<br>_Virtual destructor for_ [_**Spacecraft**_](classastrea_1_1astro_1_1Spacecraft.md) _._ |


## Public Functions inherited from astrea::astro::PayloadPlatform

See [astrea::astro::PayloadPlatform](classastrea_1_1astro_1_1PayloadPlatform.md)

| Type | Name |
| ---: | :--- |
|  void | [**attach\_payload**](classastrea_1_1astro_1_1PayloadPlatform.md#function-attach_payload) (const PayloadParameters\_T & parameters) <br>_Attaches a single payload to the platform._  |
|  void | [**attach\_payloads**](classastrea_1_1astro_1_1PayloadPlatform.md#function-attach_payloads) (const std::vector&lt; PayloadParameters\_T &gt; & parameterPack) <br>_Attaches multiple payloads to the platform._  |
| virtual std::size\_t | [**get\_id**](classastrea_1_1astro_1_1PayloadPlatform.md#function-get_id) () const = 0<br>_Get the ID of the payload._  |
| virtual Mass | [**get\_mass**](classastrea_1_1astro_1_1PayloadPlatform.md#function-get_mass) (const [**State**](classastrea_1_1astro_1_1State.md) & state) const<br>_Get the mass of the platform._  |
|  std::vector&lt; Payload\_T &gt; & | [**get\_payloads**](classastrea_1_1astro_1_1PayloadPlatform.md#function-get_payloads-12) () <br>_Retrieves the list of payloads attached to the platform._  |
|  const std::vector&lt; Payload\_T &gt; & | [**get\_payloads**](classastrea_1_1astro_1_1PayloadPlatform.md#function-get_payloads-22) () const<br>_Retrieves the list of payloads attached to the platform (const version)._  |
| virtual [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; frames::primary &gt; | [**get\_position**](classastrea_1_1astro_1_1PayloadPlatform.md#function-get_position) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) const = 0<br>_Get the position of the platform._  |
| virtual [**VelocityVector**](namespaceastrea_1_1astro.md#typedef-velocityvector)&lt; frames::primary &gt; | [**get\_velocity**](classastrea_1_1astro_1_1PayloadPlatform.md#function-get_velocity) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) const = 0<br>_Get the velocity of the platform._  |






















## Protected Attributes inherited from astrea::astro::Spacecraft

See [astrea::astro::Spacecraft](classastrea_1_1astro_1_1Spacecraft.md)

| Type | Name |
| ---: | :--- |
|  Unitless | [**\_coefficientOfDrag**](classastrea_1_1astro_1_1Spacecraft.md#variable-_coefficientofdrag)   = `DEFAULT\_COEFFICIENT\_OF\_DRAG`<br>_Coefficient of drag._  |
|  Unitless | [**\_coefficientOfLift**](classastrea_1_1astro_1_1Spacecraft.md#variable-_coefficientoflift)   = `DEFAULT\_COEFFICIENT\_OF\_LIFT`<br>_Coefficient of lift._  |
|  Unitless | [**\_coefficientOfReflectivity**](classastrea_1_1astro_1_1Spacecraft.md#variable-_coefficientofreflectivity)   = `DEFAULT\_COEFFICIENT\_OF\_REFLECTIVITY`<br>_Coefficient of reflectivity._  |
|  std::size\_t | [**\_id**](classastrea_1_1astro_1_1Spacecraft.md#variable-_id)  <br> |
|  [**InertiaTensor**](classastrea_1_1astro_1_1InertiaTensor.md)&lt; [**frames::dynamic::body**](structastrea_1_1astro_1_1frames_1_1dynamic_1_1body.md) &gt; | [**\_inertiaTensor**](classastrea_1_1astro_1_1Spacecraft.md#variable-_inertiatensor)   = `DEFAULT\_INERTIA\_TENSOR`<br>_Inertia tensor of the spacecraft._  |
|  SurfaceArea | [**\_liftArea**](classastrea_1_1astro_1_1Spacecraft.md#variable-_liftarea)   = `DEFAULT\_LIFT\_AREA`<br>_Lift area of the spacecraft._  |
|  Mass | [**\_mass**](classastrea_1_1astro_1_1Spacecraft.md#variable-_mass)   = `DEFAULT\_MASS`<br>_Mass of the spacecraft._  |
|  std::string | [**\_name**](classastrea_1_1astro_1_1Spacecraft.md#variable-_name)  <br> |
|  SurfaceArea | [**\_ramArea**](classastrea_1_1astro_1_1Spacecraft.md#variable-_ramarea)   = `DEFAULT\_RAM\_AREA`<br>_Ram area of the spacecraft._  |
|  [**StateHistory**](classastrea_1_1astro_1_1StateHistory.md) | [**\_stateHistory**](classastrea_1_1astro_1_1Spacecraft.md#variable-_statehistory)  <br> |
|  SurfaceArea | [**\_sunArea**](classastrea_1_1astro_1_1Spacecraft.md#variable-_sunarea)   = `DEFAULT\_SOLAR\_AREA`<br>_Solar area of the spacecraft._  |


## Protected Attributes inherited from astrea::astro::PayloadPlatform

See [astrea::astro::PayloadPlatform](classastrea_1_1astro_1_1PayloadPlatform.md)

| Type | Name |
| ---: | :--- |
|  std::vector&lt; Payload\_T &gt; | [**\_payloads**](classastrea_1_1astro_1_1PayloadPlatform.md#variable-_payloads)  <br> |
















































## Protected Functions inherited from astrea::astro::PayloadPlatform

See [astrea::astro::PayloadPlatform](classastrea_1_1astro_1_1PayloadPlatform.md)

| Type | Name |
| ---: | :--- |
|   | [**PayloadPlatform**](classastrea_1_1astro_1_1PayloadPlatform.md#function-payloadplatform-13) () = default<br>_Default constructor for_ [_**PayloadPlatform**_](classastrea_1_1astro_1_1PayloadPlatform.md) _._ |
|   | [**PayloadPlatform**](classastrea_1_1astro_1_1PayloadPlatform.md#function-payloadplatform-23) (const PayloadPlatform & other) <br>_Copy constructor for_ [_**PayloadPlatform**_](classastrea_1_1astro_1_1PayloadPlatform.md) _._ |
|   | [**PayloadPlatform**](classastrea_1_1astro_1_1PayloadPlatform.md#function-payloadplatform-33) (PayloadPlatform && other) noexcept<br>_Move constructor for_ [_**PayloadPlatform**_](classastrea_1_1astro_1_1PayloadPlatform.md) _._ |
|  [**PayloadPlatform**](classastrea_1_1astro_1_1PayloadPlatform.md#function-payloadplatform-13) & | [**operator=**](classastrea_1_1astro_1_1PayloadPlatform.md#function-operator) (const [**PayloadPlatform**](classastrea_1_1astro_1_1PayloadPlatform.md#function-payloadplatform-13) & other) <br>_Copy assignment operator for_ [_**PayloadPlatform**_](classastrea_1_1astro_1_1PayloadPlatform.md) _._ |
|  [**PayloadPlatform**](classastrea_1_1astro_1_1PayloadPlatform.md#function-payloadplatform-13) & | [**operator=**](classastrea_1_1astro_1_1PayloadPlatform.md#function-operator_1) ([**PayloadPlatform**](classastrea_1_1astro_1_1PayloadPlatform.md#function-payloadplatform-13) && other) noexcept<br>_Move assignment operator for_ [_**PayloadPlatform**_](classastrea_1_1astro_1_1PayloadPlatform.md) _._ |
|  void | [**reset\_payload\_parentage**](classastrea_1_1astro_1_1PayloadPlatform.md#function-reset_payload_parentage) () <br>_Resets the parentage of all payloads attached to the platform to this._  |
| virtual  | [**~PayloadPlatform**](classastrea_1_1astro_1_1PayloadPlatform.md#function-payloadplatform) () = default<br>_Default destructor for_ [_**PayloadPlatform**_](classastrea_1_1astro_1_1PayloadPlatform.md) _._ |








## Detailed Description


Every physical property comes from the spacecraft. The profile's thrust acceleration is converted to a force with the spacecraft's mass, rotated from the local RIC frame of the current state into the primary frame, and added to the spacecraft's own control authority. Mass is not depleted. 


    
## Public Functions Documentation




### function ProfiledThrustVehicle [1/2]

_Construct a default spacecraft with an empty (never thrusting) profile._ 
```C++
astrea::astro::ProfiledThrustVehicle::ProfiledThrustVehicle () = default
```




<hr>



### function ProfiledThrustVehicle [2/2]

_Construct a new_ [_**ProfiledThrustVehicle**_](classastrea_1_1astro_1_1ProfiledThrustVehicle.md) _._
```C++
astrea::astro::ProfiledThrustVehicle::ProfiledThrustVehicle (
    const Spacecraft & spacecraft,
    const ThrustProfile & thrustProfile
) 
```





**Parameters:**


* `spacecraft` The spacecraft providing every physical property (copied) 
* `thrustProfile` The thrust profile to fly (copied) 




        

<hr>



### function get\_control\_authority 

_Get the spacecraft's control authority plus the profile's thrust at the state's epoch._ 
```C++
Perturbation astrea::astro::ProfiledThrustVehicle::get_control_authority (
    const State & state
) const
```



The profile's RIC thrust acceleration is scaled by the spacecraft mass and rotated into the primary frame using the RIC frame built from the state's position and velocity.




**Parameters:**


* `state` The current state of the vehicle; its epoch selects the active thrust interval 



**Returns:**

[**Perturbation**](structastrea_1_1astro_1_1Perturbation.md) The spacecraft's own control authority with the profile thrust force (primary frame) added 





        

<hr>



### function get\_thrust\_profile 

_Get the thrust profile this vehicle flies._ 
```C++
inline const ThrustProfile & astrea::astro::ProfiledThrustVehicle::get_thrust_profile () const
```





**Returns:**

const [**ThrustProfile**](classastrea_1_1astro_1_1ThrustProfile.md)& The thrust profile 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/platforms/vehicles/ProfiledThrustVehicle.hpp`

