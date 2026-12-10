

# Class astrea::trace::FieldOfView



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**trace**](namespaceastrea_1_1trace.md) **>** [**FieldOfView**](classastrea_1_1trace_1_1FieldOfView.md)



_Base class for Field of View (FoV) representations._ [More...](#detailed-description)

* `#include <FieldOfView.hpp>`





Inherited by the following classes: [astrea::trace::CircularFieldOfView](classastrea_1_1trace_1_1CircularFieldOfView.md),  [astrea::trace::PolygonalFieldOfView](classastrea_1_1trace_1_1PolygonalFieldOfView.md),  [astrea::trace::RectangularFieldOfView](classastrea_1_1trace_1_1RectangularFieldOfView.md)
































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**FieldOfView**](#function-fieldofview) () = default<br>_Default constructor for_ [_**FieldOfView**_](classastrea_1_1trace_1_1FieldOfView.md) _._ |
|  bool | [**contains**](#function-contains-12) (const astro::CartesianVector&lt; Distance, frame &gt; & boresight, const astro::CartesianVector&lt; Distance, frame &gt; & target, const astro::CartesianVector&lt; Distance, frame &gt; & alongTrack) const<br>_Checks if a target is within the field of view, given the sensor's orientation about its boresight._  |
|  bool | [**contains**](#function-contains-22) (const astro::CartesianVector&lt; Distance, frame &gt; & boresight, const astro::CartesianVector&lt; Distance, frame &gt; & target) const<br>_Checks if a target is within the field of view, for shapes that do not need the sensor's orientation._  |
|  Angle | [**margin**](#function-margin-12) (const astro::CartesianVector&lt; Distance, frame &gt; & boresight, const astro::CartesianVector&lt; Distance, frame &gt; & target, const astro::CartesianVector&lt; Distance, frame &gt; & alongTrack) const<br>_Signed angular margin of a target inside the field of view, given the sensor's orientation about its boresight._  |
|  Angle | [**margin**](#function-margin-22) (const astro::CartesianVector&lt; Distance, frame &gt; & boresight, const astro::CartesianVector&lt; Distance, frame &gt; & target) const<br>_Signed angular margin of a target inside the field of view, for shapes that do not need the sensor's orientation about its boresight._  |
| virtual Angle | [**max\_half\_angle**](#function-max_half_angle) () const<br>_Returns the maximum off-boresight half-angle for this field of view._  |
| virtual  | [**~FieldOfView**](#function-fieldofview) () = default<br>_Virtual destructor for_ [_**FieldOfView**_](classastrea_1_1trace_1_1FieldOfView.md) _._ |
























## Protected Functions

| Type | Name |
| ---: | :--- |
| virtual Angle | [**sensor\_frame\_margin**](#function-sensor_frame_margin) (const [**SensorFrameDirection**](structastrea_1_1trace_1_1SensorFrameDirection.md) & direction, const bool isOriented) const = 0<br>_Signed angular margin of a target direction given in the sensor's own axes._  |




## Detailed Description


This class defines the interface for different types of fields of view. Each shape reports a signed angular margin to its boundary, which is non-negative inside the field of view. The margin is continuous in the target direction, so access analysis can locate exactly when a target crosses the boundary.


Queries accept vectors in any frame, as long as every vector in one query is in the same frame. 


    
## Public Functions Documentation




### function FieldOfView 

_Default constructor for_ [_**FieldOfView**_](classastrea_1_1trace_1_1FieldOfView.md) _._
```C++
astrea::trace::FieldOfView::FieldOfView () = default
```




<hr>



### function contains [1/2]

_Checks if a target is within the field of view, given the sensor's orientation about its boresight._ 
```C++
template<astro::IsFrame auto frame>
inline bool astrea::trace::FieldOfView::contains (
    const astro::CartesianVector< Distance, frame > & boresight,
    const astro::CartesianVector< Distance, frame > & target,
    const astro::CartesianVector< Distance, frame > & alongTrack
) const
```





**Parameters:**


* `boresight` The boresight vector of the sensor. 
* `target` The target vector to check. 
* `alongTrack` Vector defining the sensor's along-track axis. Its component along the boresight is ignored. 



**Returns:**

true If the target is within the field of view. 




**Returns:**

false If the target is outside the field of view. 





        

<hr>



### function contains [2/2]

_Checks if a target is within the field of view, for shapes that do not need the sensor's orientation._ 
```C++
template<astro::IsFrame auto frame>
inline bool astrea::trace::FieldOfView::contains (
    const astro::CartesianVector< Distance, frame > & boresight,
    const astro::CartesianVector< Distance, frame > & target
) const
```





**Parameters:**


* `boresight` The boresight vector of the sensor. 
* `target` The target vector to check. 



**Returns:**

true If the target is within the field of view. 




**Returns:**

false If the target is outside the field of view. 




**Exception:**


* `std::logic_error` If the shape needs the sensor's orientation. 




        

<hr>



### function margin [1/2]

_Signed angular margin of a target inside the field of view, given the sensor's orientation about its boresight._ 
```C++
template<astro::IsFrame auto frame>
inline Angle astrea::trace::FieldOfView::margin (
    const astro::CartesianVector< Distance, frame > & boresight,
    const astro::CartesianVector< Distance, frame > & target,
    const astro::CartesianVector< Distance, frame > & alongTrack
) const
```





**Parameters:**


* `boresight` The boresight vector of the sensor. 
* `target` The target vector to check. 
* `alongTrack` Vector defining the sensor's along-track axis. Its component along the boresight is ignored. An axis parallel to the boresight (e.g. a forward-looking sensor) defines no orientation, so it is treated as absent. 



**Returns:**

Angle Angle by which the target is inside the field of view; negative when it is outside. 




**Exception:**


* `std::logic_error` If the shape needs the sensor's orientation and the along-track axis is parallel to the boresight. 




        

<hr>



### function margin [2/2]

_Signed angular margin of a target inside the field of view, for shapes that do not need the sensor's orientation about its boresight._ 
```C++
template<astro::IsFrame auto frame>
inline Angle astrea::trace::FieldOfView::margin (
    const astro::CartesianVector< Distance, frame > & boresight,
    const astro::CartesianVector< Distance, frame > & target
) const
```





**Parameters:**


* `boresight` The boresight vector of the sensor. 
* `target` The target vector to check. 



**Returns:**

Angle Angle by which the target is inside the field of view; negative when it is outside. 




**Exception:**


* `std::logic_error` If the shape needs the sensor's orientation. 




        

<hr>



### function max\_half\_angle 

_Returns the maximum off-boresight half-angle for this field of view._ 
```C++
inline virtual Angle astrea::trace::FieldOfView::max_half_angle () const
```



Used for spatial index culling to determine the maximum sensor footprint radius. The default returns π/2 rad, a conservative bound covering the full hemisphere.




**Returns:**

Angle Maximum off-boresight half-angle. 





        

<hr>



### function ~FieldOfView 

_Virtual destructor for_ [_**FieldOfView**_](classastrea_1_1trace_1_1FieldOfView.md) _._
```C++
virtual astrea::trace::FieldOfView::~FieldOfView () = default
```



Ensures proper cleanup of derived classes. 


        

<hr>
## Protected Functions Documentation




### function sensor\_frame\_margin 

_Signed angular margin of a target direction given in the sensor's own axes._ 
```C++
virtual Angle astrea::trace::FieldOfView::sensor_frame_margin (
    const SensorFrameDirection & direction,
    const bool isOriented
) const = 0
```





**Parameters:**


* `direction` Target direction in the sensor's axes. 
* `isOriented` False when the caller gave no along-track axis, in which case the along-track and cross-track axes are an arbitrary perpendicular pair and only rotationally symmetric quantities are meaningful. 



**Returns:**

Angle Angle by which the target is inside the field of view; negative when it is outside. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/trace/trace/platforms/sensors/fov/FieldOfView.hpp`

