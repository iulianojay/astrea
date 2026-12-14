

# Class astrea::astro::State



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**State**](classastrea_1_1astro_1_1State.md)



_Class representing the state of an astronomical object. This class encapsulates the orbital elements, epoch, and the astrodynamics system that the state belongs to. It also optionally includes the attitude of the object as a quaternion._ 

* `#include <State.hpp>`





































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**State**](#function-state-14) () = default<br>_Default constructor for_ [_**State**_](classastrea_1_1astro_1_1State.md) _._ |
|   | [**State**](#function-state-24) (const [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) & elements, const [**Date**](classastrea_1_1astro_1_1Date.md) & epoch, const std::optional&lt; [**Attitude**](classastrea_1_1astro_1_1Attitude.md) &gt; & attitude=std::nullopt, const std::optional&lt; [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) &gt; & userDefinedState=std::nullopt, const std::optional&lt; [**Covariance**](classastrea_1_1astro_1_1Covariance.md) &gt; & covariance=std::nullopt) <br>_Constructs a_ [_**State**_](classastrea_1_1astro_1_1State.md) _with given orbital elements, epoch, and astrodynamics system._ |
|   | [**State**](#function-state-34) (const T & elements, const [**Date**](classastrea_1_1astro_1_1Date.md) & epoch, const std::optional&lt; [**Attitude**](classastrea_1_1astro_1_1Attitude.md) &gt; & attitude=std::nullopt, const std::optional&lt; [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) &gt; & userDefinedState=std::nullopt, const std::optional&lt; [**Covariance**](classastrea_1_1astro_1_1Covariance.md) &gt; & covariance=std::nullopt) <br>_Constructs a_ [_**State**_](classastrea_1_1astro_1_1State.md) _from a_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _in any frame, converting it to the primary frame._ |
|   | [**State**](#function-state-44) (const [**StateHistory**](classastrea_1_1astro_1_1StateHistory.md) & history) <br>_Constructs a_ [_**State**_](classastrea_1_1astro_1_1State.md) _from a_[_**StateHistory**_](classastrea_1_1astro_1_1StateHistory.md) _object._ |
|  void | [**convert\_to\_set**](#function-convert_to_set-14) () <br>_Converts the orbital elements to a different type._  |
|  [**State**](classastrea_1_1astro_1_1State.md#function-state-14) & | [**convert\_to\_set**](#function-convert_to_set-24) (const std::size\_t idx) <br>_Converts the orbital elements to a different type based on index._  |
|  [**State**](classastrea_1_1astro_1_1State.md#function-state-14) | [**convert\_to\_set**](#function-convert_to_set-34) (const std::size\_t idx) const<br>_Converts the state to a different type of orbital elements based on index._  |
|  [**State**](classastrea_1_1astro_1_1State.md#function-state-14) | [**convert\_to\_set**](#function-convert_to_set-44) () const<br>_Converts the state to a different type of orbital elements._  |
|  const std::optional&lt; [**Attitude**](classastrea_1_1astro_1_1Attitude.md) &gt; & | [**get\_attitude**](#function-get_attitude) () const<br>_Get the attitude of the state._  |
|  const std::optional&lt; [**Covariance**](classastrea_1_1astro_1_1Covariance.md) &gt; & | [**get\_covariance**](#function-get_covariance) () const<br>_Gets the optional covariance matrix of the state._  |
|  const [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) & | [**get\_elements**](#function-get_elements) () const<br>_Gets the orbital elements of the state._  |
|  const [**Date**](classastrea_1_1astro_1_1Date.md) & | [**get\_epoch**](#function-get_epoch) () const<br>_Gets the epoch of the state._  |
|  GravParam | [**get\_mu**](#function-get_mu) () const<br>_Gets the gravitational parameter (mu) derived from the origin of the current elements' frame._  |
|  [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; frames::primary &gt; | [**get\_position**](#function-get_position) () const<br>_Gets the position vector from the state._  |
|  [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; \_frame\_ &gt; | [**get\_position\_in\_frame**](#function-get_position_in_frame) () const<br>_Gets the position vector in a specified frame from the state._  |
|  const std::optional&lt; StateTransitionMatrix &gt; & | [**get\_stm**](#function-get_stm) () const<br>_Gets the optional state transition matrix (STM) of the state._  |
|  const std::optional&lt; [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) &gt; & | [**get\_user\_defined\_state**](#function-get_user_defined_state) () const<br>_Gets the optional user-defined state payload._  |
|  [**VelocityVector**](namespaceastrea_1_1astro.md#typedef-velocityvector)&lt; frames::primary &gt; | [**get\_velocity**](#function-get_velocity) () const<br>_Gets the velocity vector from the state._  |
|  [**VelocityVector**](namespaceastrea_1_1astro.md#typedef-velocityvector)&lt; \_frame\_ &gt; | [**get\_velocity\_in\_frame**](#function-get_velocity_in_frame) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) const<br>_Gets the velocity vector in a specified frame from the state._  |
|  bool | [**has\_attitude**](#function-has_attitude) () const<br>_Checks if the state has an attitude._  |
|  bool | [**has\_covariance**](#function-has_covariance) () const<br>_Checks if the state has a covariance matrix._  |
|  bool | [**has\_stm**](#function-has_stm) () const<br>_Checks if the state has a state transition matrix (STM)._  |
|  bool | [**has\_user\_defined\_state**](#function-has_user_defined_state) () const<br>_Checks if the state has a user-defined state._  |
|  T | [**in\_element\_set**](#function-in_element_set) () const<br>_Converts the current orbital elements to a specified orbital elements type._  |
|  void | [**initialize\_stm**](#function-initialize_stm) () <br>_Initializes the state transition matrix (STM) to the identity matrix._  |
|  [**State**](classastrea_1_1astro_1_1State.md#function-state-14) | [**interpolate**](#function-interpolate) (const Time & thisTime, const Time & otherTime, const [**State**](classastrea_1_1astro_1_1State.md#function-state-14) & other, const Time & targetTime) const<br>_Interpolates the state to a target time using linear interpolation._  |
|  bool | [**operator==**](#function-operator) (const [**State**](classastrea_1_1astro_1_1State.md#function-state-14) & other) const<br>_Checks if two_ [_**State**_](classastrea_1_1astro_1_1State.md) _objects are equal._ |
|  void | [**set\_attitude**](#function-set_attitude) (const [**Attitude**](classastrea_1_1astro_1_1Attitude.md) & attitude) <br>_Sets the attitude of the state._  |
|  void | [**set\_covariance**](#function-set_covariance) (const [**Covariance**](classastrea_1_1astro_1_1Covariance.md) & covariance) <br>_Sets the covariance matrix of the state._  |
|  void | [**set\_elements**](#function-set_elements) (const T & elements, const bool convertToOriginal=false) <br>_Sets the orbital elements of the state._  |
|  void | [**set\_epoch**](#function-set_epoch) (const [**Date**](classastrea_1_1astro_1_1Date.md) & epoch) <br>_Sets the epoch of the state._  |
|  void | [**set\_stm**](#function-set_stm) (const StateTransitionMatrix & stm) <br>_Sets the state transition matrix (STM) of the state._  |
|  void | [**set\_user\_defined\_state**](#function-set_user_defined_state) (const [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) & userDefinedState) <br>_Sets the user-defined state payload._  |




























## Public Functions Documentation




### function State [1/4]

_Default constructor for_ [_**State**_](classastrea_1_1astro_1_1State.md) _._
```C++
astrea::astro::State::State () = default
```




<hr>



### function State [2/4]

_Constructs a_ [_**State**_](classastrea_1_1astro_1_1State.md) _with given orbital elements, epoch, and astrodynamics system._
```C++
inline astrea::astro::State::State (
    const OrbitalElements & elements,
    const Date & epoch,
    const std::optional< Attitude > & attitude=std::nullopt,
    const std::optional< UserDefinedState > & userDefinedState=std::nullopt,
    const std::optional< Covariance > & covariance=std::nullopt
) 
```





**Parameters:**


* `elements` The orbital elements of the state. 
* `epoch` The epoch of the state. 
* `attitude` The attitude of the state, represented as a quaternion. 




        

<hr>



### function State [3/4]

_Constructs a_ [_**State**_](classastrea_1_1astro_1_1State.md) _from a_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _in any frame, converting it to the primary frame._
```C++
template<IsOrbitalElements T>
inline astrea::astro::State::State (
    const T & elements,
    const Date & epoch,
    const std::optional< Attitude > & attitude=std::nullopt,
    const std::optional< UserDefinedState > & userDefinedState=std::nullopt,
    const std::optional< Covariance > & covariance=std::nullopt
) 
```





**Template parameters:**


* `T` The type of the element set. 



**Parameters:**


* `elements` [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) elements in an arbitrary inertial frame. 
* `epoch` The epoch of the state. 
* `attitude` The attitude of the state. 




        

<hr>



### function State [4/4]

_Constructs a_ [_**State**_](classastrea_1_1astro_1_1State.md) _from a_[_**StateHistory**_](classastrea_1_1astro_1_1StateHistory.md) _object._
```C++
astrea::astro::State::State (
    const StateHistory & history
) 
```





**Parameters:**


* `history` The [**StateHistory**](classastrea_1_1astro_1_1StateHistory.md) object to construct the [**State**](classastrea_1_1astro_1_1State.md) from.



**Note:**

This only works if the [**StateHistory**](classastrea_1_1astro_1_1StateHistory.md) contains exactly one state. 





        

<hr>



### function convert\_to\_set [1/4]

_Converts the orbital elements to a different type._ 
```C++
template<IsOrbitalElements T>
inline void astrea::astro::State::convert_to_set () 
```





**Template parameters:**


* `T` The type to convert the orbital elements to. 




        

<hr>



### function convert\_to\_set [2/4]

_Converts the orbital elements to a different type based on index._ 
```C++
inline State & astrea::astro::State::convert_to_set (
    const std::size_t idx
) 
```





**Parameters:**


* `idx` The index of the orbital element type to convert to. 




        

<hr>



### function convert\_to\_set [3/4]

_Converts the state to a different type of orbital elements based on index._ 
```C++
inline State astrea::astro::State::convert_to_set (
    const std::size_t idx
) const
```





**Parameters:**


* `idx` The index of the orbital element type to convert to. 



**Returns:**

[**State**](classastrea_1_1astro_1_1State.md) A new [**State**](classastrea_1_1astro_1_1State.md) object with the converted orbital elements. 





        

<hr>



### function convert\_to\_set [4/4]

_Converts the state to a different type of orbital elements._ 
```C++
template<IsOrbitalElements T>
inline State astrea::astro::State::convert_to_set () const
```





**Template parameters:**


* `T` The type to convert the state to. 



**Returns:**

[**State**](classastrea_1_1astro_1_1State.md) A new [**State**](classastrea_1_1astro_1_1State.md) object with the converted orbital elements. 





        

<hr>



### function get\_attitude 

_Get the attitude of the state._ 
```C++
inline const std::optional< Attitude > & astrea::astro::State::get_attitude () const
```





**Returns:**

std::optional&lt;Attitude&gt; The attitude of the state. 





        

<hr>



### function get\_covariance 

_Gets the optional covariance matrix of the state._ 
```C++
inline const std::optional< Covariance > & astrea::astro::State::get_covariance () const
```





**Returns:**

const std::optional&lt;Covariance&gt;& The optional covariance matrix. 





        

<hr>



### function get\_elements 

_Gets the orbital elements of the state._ 
```C++
inline const OrbitalElements & astrea::astro::State::get_elements () const
```





**Returns:**

const [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md)& Reference to the orbital elements of the state. 





        

<hr>



### function get\_epoch 

_Gets the epoch of the state._ 
```C++
inline const Date & astrea::astro::State::get_epoch () const
```





**Returns:**

const [**Date**](classastrea_1_1astro_1_1Date.md)& Reference to the epoch of the state. 





        

<hr>



### function get\_mu 

_Gets the gravitational parameter (mu) derived from the origin of the current elements' frame._ 
```C++
inline GravParam astrea::astro::State::get_mu () const
```





**Returns:**

GravParam The gravitational parameter of the central body. 





        

<hr>



### function get\_position 

_Gets the position vector from the state._ 
```C++
inline RadiusVector < frames::primary > astrea::astro::State::get_position () const
```





**Returns:**

[**RadiusVector&lt;frames::primary&gt;**](namespaceastrea_1_1astro.md#typedef-radiusvector) The position vector of the state. 





        

<hr>



### function get\_position\_in\_frame 

_Gets the position vector in a specified frame from the state._ 
```C++
template<IsFrame auto _frame_>
inline RadiusVector < _frame_ > astrea::astro::State::get_position_in_frame () const
```





**Template parameters:**


* `_frame_` The frame to get the position vector in. 



**Returns:**

[**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt;_frame_&gt; The position vector of the state in the specified frame. 





        

<hr>



### function get\_stm 

_Gets the optional state transition matrix (STM) of the state._ 
```C++
inline const std::optional< StateTransitionMatrix > & astrea::astro::State::get_stm () const
```





**Returns:**

const std::optional&lt;StateTransitionMatrix&gt;& The optional STM. 





        

<hr>



### function get\_user\_defined\_state 

_Gets the optional user-defined state payload._ 
```C++
inline const std::optional< UserDefinedState > & astrea::astro::State::get_user_defined_state () const
```





**Returns:**

const std::optional&lt;UserDefinedState&gt;& The optional user-defined payload. 





        

<hr>



### function get\_velocity 

_Gets the velocity vector from the state._ 
```C++
inline VelocityVector < frames::primary > astrea::astro::State::get_velocity () const
```





**Returns:**

[**VelocityVector&lt;frames::primary&gt;**](namespaceastrea_1_1astro.md#typedef-velocityvector) The velocity vector of the state. 





        

<hr>



### function get\_velocity\_in\_frame 

_Gets the velocity vector in a specified frame from the state._ 
```C++
template<IsFrame auto _frame_>
inline VelocityVector < _frame_ > astrea::astro::State::get_velocity_in_frame (
    const Date & date
) const
```





**Template parameters:**


* `_frame_` The frame to get the velocity vector in. 



**Returns:**

[**VelocityVector**](namespaceastrea_1_1astro.md#typedef-velocityvector)&lt;_frame_&gt; The velocity vector of the state in the specified frame. 





        

<hr>



### function has\_attitude 

_Checks if the state has an attitude._ 
```C++
inline bool astrea::astro::State::has_attitude () const
```





**Returns:**

true if the state has an attitude, false otherwise. 





        

<hr>



### function has\_covariance 

_Checks if the state has a covariance matrix._ 
```C++
inline bool astrea::astro::State::has_covariance () const
```





**Returns:**

true if the state has a covariance matrix, false otherwise. 





        

<hr>



### function has\_stm 

_Checks if the state has a state transition matrix (STM)._ 
```C++
inline bool astrea::astro::State::has_stm () const
```





**Returns:**

true if the state has an STM, false otherwise. 





        

<hr>



### function has\_user\_defined\_state 

_Checks if the state has a user-defined state._ 
```C++
inline bool astrea::astro::State::has_user_defined_state () const
```





**Returns:**

true if the state has a user-defined state, false otherwise. 





        

<hr>



### function in\_element\_set 

_Converts the current orbital elements to a specified orbital elements type._ 
```C++
template<IsOrbitalElements T>
inline T astrea::astro::State::in_element_set () const
```



The state is stored in the primary frame. When T is in another frame, the elements are converted through [**Cartesian&lt;primary&gt;**](classastrea_1_1astro_1_1Cartesian.md) -&gt; [**Cartesian&lt;T::frame&gt;**](classastrea_1_1astro_1_1Cartesian.md) -&gt; T, so the result is always in exactly T::frame. ([**OrbitalElements::in\_element\_set**](classastrea_1_1astro_1_1OrbitalElements.md#function-in_element_set) deliberately does not change frames.)




**Template parameters:**


* `T` The orbital elements type, in any frame, to convert to. 



**Returns:**

The converted orbital elements. 





        

<hr>



### function initialize\_stm 

_Initializes the state transition matrix (STM) to the identity matrix._ 
```C++
inline void astrea::astro::State::initialize_stm () 
```




<hr>



### function interpolate 

_Interpolates the state to a target time using linear interpolation._ 
```C++
State astrea::astro::State::interpolate (
    const Time & thisTime,
    const Time & otherTime,
    const State & other,
    const Time & targetTime
) const
```





**Parameters:**


* `thisTime` The current time of the state. 
* `otherTime` The time of the other state to interpolate with. 
* `other` The other state to interpolate with. 
* `targetTime` The target time to interpolate to. 



**Returns:**

[**State**](classastrea_1_1astro_1_1State.md) The interpolated state at the target time. 





        

<hr>



### function operator== 

_Checks if two_ [_**State**_](classastrea_1_1astro_1_1State.md) _objects are equal._
```C++
bool astrea::astro::State::operator== (
    const State & other
) const
```





**Parameters:**


* `other` The other [**State**](classastrea_1_1astro_1_1State.md) object to compare with. 



**Returns:**

true if the two states are equal (same elements and epoch), 




**Returns:**

false otherwise. 





        

<hr>



### function set\_attitude 

_Sets the attitude of the state._ 
```C++
inline void astrea::astro::State::set_attitude (
    const Attitude & attitude
) 
```





**Parameters:**


* `attitude` The new attitude to set. 




        

<hr>



### function set\_covariance 

_Sets the covariance matrix of the state._ 
```C++
inline void astrea::astro::State::set_covariance (
    const Covariance & covariance
) 
```





**Parameters:**


* `covariance` The covariance matrix to set. 




        

<hr>



### function set\_elements 

_Sets the orbital elements of the state._ 
```C++
template<IsOrbitalElements T>
inline void astrea::astro::State::set_elements (
    const T & elements,
    const bool convertToOriginal=false
) 
```





**Parameters:**


* `elements` The new orbital elements to set. 




        

<hr>



### function set\_epoch 

_Sets the epoch of the state._ 
```C++
inline void astrea::astro::State::set_epoch (
    const Date & epoch
) 
```





**Parameters:**


* `epoch` The new epoch to set. 




        

<hr>



### function set\_stm 

_Sets the state transition matrix (STM) of the state._ 
```C++
inline void astrea::astro::State::set_stm (
    const StateTransitionMatrix & stm
) 
```





**Parameters:**


* `stm` The state transition matrix to set. 




        

<hr>



### function set\_user\_defined\_state 

_Sets the user-defined state payload._ 
```C++
inline void astrea::astro::State::set_user_defined_state (
    const UserDefinedState & userDefinedState
) 
```





**Parameters:**


* `userDefinedState` The user-defined payload to set. 




        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/State.hpp`

