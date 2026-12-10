

# Class astrea::trace::RectangularFieldOfView



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**trace**](namespaceastrea_1_1trace.md) **>** [**RectangularFieldOfView**](classastrea_1_1trace_1_1RectangularFieldOfView.md)



_Rectangular field of view defined by half-angles about the boresight._ [More...](#detailed-description)

* `#include <RectangularFieldOfView.hpp>`



Inherits the following classes: [astrea::trace::FieldOfView](classastrea_1_1trace_1_1FieldOfView.md)






















































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**RectangularFieldOfView**](#function-rectangularfieldofview) (const Angle & halfCrossTrack, const Angle & halfAlongTrack) <br>_Constructor for_ [_**RectangularFieldOfView**_](classastrea_1_1trace_1_1RectangularFieldOfView.md) _._ |
| virtual Angle | [**max\_half\_angle**](#function-max_half_angle) () override const<br>_Largest off-boresight angle in the field of view, which is the angle to the corners._  |
|   | [**~RectangularFieldOfView**](#function-rectangularfieldofview) () = default<br> |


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
| virtual Angle | [**sensor\_frame\_margin**](#function-sensor_frame_margin) (const [**SensorFrameDirection**](structastrea_1_1trace_1_1SensorFrameDirection.md) & direction, const bool isOriented) override const<br>_Angle by which the target is inside the rectangle._  |


## Protected Functions inherited from astrea::trace::FieldOfView

See [astrea::trace::FieldOfView](classastrea_1_1trace_1_1FieldOfView.md)

| Type | Name |
| ---: | :--- |
| virtual Angle | [**sensor\_frame\_margin**](classastrea_1_1trace_1_1FieldOfView.md#function-sensor_frame_margin) (const [**SensorFrameDirection**](structastrea_1_1trace_1_1SensorFrameDirection.md) & direction, const bool isOriented) const = 0<br>_Signed angular margin of a target direction given in the sensor's own axes._  |






## Detailed Description


The rectangle is aligned to an along-track axis (supplied at query time), so a target is inside the field of view when the angle between its projection onto the along-track/boresight plane and the boresight is within the along-track half-angle, and likewise for the cross-track direction. Queries must supply the along-track axis. 


    
## Public Functions Documentation




### function RectangularFieldOfView 

_Constructor for_ [_**RectangularFieldOfView**_](classastrea_1_1trace_1_1RectangularFieldOfView.md) _._
```C++
astrea::trace::RectangularFieldOfView::RectangularFieldOfView (
    const Angle & halfCrossTrack,
    const Angle & halfAlongTrack
) 
```





**Parameters:**


* `halfCrossTrack` Half-angle of the field of view in the direction perpendicular to the along-track axis. 
* `halfAlongTrack` Half-angle of the field of view in the direction of the along-track axis. 




        

<hr>



### function max\_half\_angle 

_Largest off-boresight angle in the field of view, which is the angle to the corners._ 
```C++
inline virtual Angle astrea::trace::RectangularFieldOfView::max_half_angle () override const
```



Implements [*astrea::trace::FieldOfView::max\_half\_angle*](classastrea_1_1trace_1_1FieldOfView.md#function-max_half_angle)


<hr>



### function ~RectangularFieldOfView 

```C++
astrea::trace::RectangularFieldOfView::~RectangularFieldOfView () = default
```




<hr>
## Protected Functions Documentation




### function sensor\_frame\_margin 

_Angle by which the target is inside the rectangle._ 
```C++
virtual Angle astrea::trace::RectangularFieldOfView::sensor_frame_margin (
    const SensorFrameDirection & direction,
    const bool isOriented
) override const
```



The target's along-track and cross-track angles are measured from the boresight in the planes spanned by the boresight and each axis. The margin is the smaller of the two half-angles' clearances.




**Exception:**


* `std::logic_error` If the sensor's orientation is not known, including when the along-track axis is parallel to the boresight. 




        
Implements [*astrea::trace::FieldOfView::sensor\_frame\_margin*](classastrea_1_1trace_1_1FieldOfView.md#function-sensor_frame_margin)


<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/trace/trace/platforms/sensors/fov/RectangularFieldOfView.hpp`

