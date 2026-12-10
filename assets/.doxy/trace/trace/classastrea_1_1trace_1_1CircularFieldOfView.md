

# Class astrea::trace::CircularFieldOfView



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**trace**](namespaceastrea_1_1trace.md) **>** [**CircularFieldOfView**](classastrea_1_1trace_1_1CircularFieldOfView.md)



_Circular field of view implementation._ [More...](#detailed-description)

* `#include <CircularFieldOfView.hpp>`



Inherits the following classes: [astrea::trace::FieldOfView](classastrea_1_1trace_1_1FieldOfView.md)






















































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**CircularFieldOfView**](#function-circularfieldofview) (const Angle & halfConeAngle=std::numbers::pi/4.0 \*mp\_units::si::unit\_symbols::rad) <br>_Constructor for_ [_**CircularFieldOfView**_](classastrea_1_1trace_1_1CircularFieldOfView.md) _._ |
| virtual Angle | [**max\_half\_angle**](#function-max_half_angle) () override const<br>_Returns the maximum off-boresight half-angle for this field of view._  |
|   | [**~CircularFieldOfView**](#function-circularfieldofview) () = default<br>_Default destructor for_ [_**CircularFieldOfView**_](classastrea_1_1trace_1_1CircularFieldOfView.md) _._ |


## Public Functions inherited from astrea::trace::FieldOfView

See [astrea::trace::FieldOfView](classastrea_1_1trace_1_1FieldOfView.md)

| Type | Name |
| ---: | :--- |
|   | [**FieldOfView**](classastrea_1_1trace_1_1FieldOfView.md#function-fieldofview) () = default<br>_Default constructor for_ [_**FieldOfView**_](classastrea_1_1trace_1_1FieldOfView.md) _._ |
|  bool | [**contains**](classastrea_1_1trace_1_1FieldOfView.md#function-contains-12) (const astro::CartesianVector&lt; Distance, frame &gt; & boresight, const astro::CartesianVector&lt; Distance, frame &gt; & target, const astro::CartesianVector&lt; Distance, frame &gt; & alongTrack) const<br>_Checks if a target is within the field of view, given the sensor's orientation about its boresight._  |
|  bool | [**contains**](classastrea_1_1trace_1_1FieldOfView.md#function-contains-22) (const astro::CartesianVector&lt; Distance, frame &gt; & boresight, const astro::CartesianVector&lt; Distance, frame &gt; & target) const<br>_Checks if a target is within the field of view, for shapes that do not need the sensor's orientation._  |
|  Angle | [**margin**](classastrea_1_1trace_1_1FieldOfView.md#function-margin-12) (const astro::CartesianVector&lt; Distance, frame &gt; & boresight, const astro::CartesianVector&lt; Distance, frame &gt; & target, const astro::CartesianVector&lt; Distance, frame &gt; & alongTrack) const<br>_Signed angular margin of a target inside the field of view, given the sensor's orientation about its boresight._  |
|  Angle | [**margin**](classastrea_1_1trace_1_1FieldOfView.md#function-margin-22) (const astro::CartesianVector&lt; Distance, frame &gt; & boresight, const astro::CartesianVector&lt; Distance, frame &gt; & target) const<br>_Signed angular margin of a target inside the field of view, for shapes that do not need the sensor's orientation about its boresight._  |
| virtual Angle | [**max\_half\_angle**](classastrea_1_1trace_1_1FieldOfView.md#function-max_half_angle) () const<br>_Returns the maximum off-boresight half-angle for this field of view._  |
| virtual  | [**~FieldOfView**](classastrea_1_1trace_1_1FieldOfView.md#function-fieldofview) () = default<br>_Virtual destructor for_ [_**FieldOfView**_](classastrea_1_1trace_1_1FieldOfView.md) _._ |














































## Protected Functions

| Type | Name |
| ---: | :--- |
| virtual Angle | [**sensor\_frame\_margin**](#function-sensor_frame_margin) (const [**SensorFrameDirection**](structastrea_1_1trace_1_1SensorFrameDirection.md) & direction, const bool isOriented) override const<br>_Half-cone angle minus the target's off-boresight angle._  |


## Protected Functions inherited from astrea::trace::FieldOfView

See [astrea::trace::FieldOfView](classastrea_1_1trace_1_1FieldOfView.md)

| Type | Name |
| ---: | :--- |
| virtual Angle | [**sensor\_frame\_margin**](classastrea_1_1trace_1_1FieldOfView.md#function-sensor_frame_margin) (const [**SensorFrameDirection**](structastrea_1_1trace_1_1SensorFrameDirection.md) & direction, const bool isOriented) const = 0<br>_Signed angular margin of a target direction given in the sensor's own axes._  |






## Detailed Description


This class represents a circular field of view defined by a half-cone angle. 


    
## Public Functions Documentation




### function CircularFieldOfView 

_Constructor for_ [_**CircularFieldOfView**_](classastrea_1_1trace_1_1CircularFieldOfView.md) _._
```C++
astrea::trace::CircularFieldOfView::CircularFieldOfView (
    const Angle & halfConeAngle=std::numbers::pi/4.0 *mp_units::si::unit_symbols::rad
) 
```





**Parameters:**


* `halfConeAngle` The half-cone angle defining the field of view. 




        

<hr>



### function max\_half\_angle 

_Returns the maximum off-boresight half-angle for this field of view._ 
```C++
inline virtual Angle astrea::trace::CircularFieldOfView::max_half_angle () override const
```



Used for spatial index culling to determine the maximum sensor footprint radius. The default returns π/2 rad, a conservative bound covering the full hemisphere.




**Returns:**

Angle Maximum off-boresight half-angle. 





        
Implements [*astrea::trace::FieldOfView::max\_half\_angle*](classastrea_1_1trace_1_1FieldOfView.md#function-max_half_angle)


<hr>



### function ~CircularFieldOfView 

_Default destructor for_ [_**CircularFieldOfView**_](classastrea_1_1trace_1_1CircularFieldOfView.md) _._
```C++
astrea::trace::CircularFieldOfView::~CircularFieldOfView () = default
```




<hr>
## Protected Functions Documentation




### function sensor\_frame\_margin 

_Half-cone angle minus the target's off-boresight angle._ 
```C++
virtual Angle astrea::trace::CircularFieldOfView::sensor_frame_margin (
    const SensorFrameDirection & direction,
    const bool isOriented
) override const
```



Implements [*astrea::trace::FieldOfView::sensor\_frame\_margin*](classastrea_1_1trace_1_1FieldOfView.md#function-sensor_frame_margin)


<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/trace/trace/platforms/sensors/fov/CircularFieldOfView.hpp`

