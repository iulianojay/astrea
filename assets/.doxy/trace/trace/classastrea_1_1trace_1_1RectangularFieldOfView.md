

# Class astrea::trace::RectangularFieldOfView



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**trace**](namespaceastrea_1_1trace.md) **>** [**RectangularFieldOfView**](classastrea_1_1trace_1_1RectangularFieldOfView.md)



_Rectangular field of view defined by half-angles about the boresight._ [More...](#detailed-description)

* `#include <RectangularFieldOfView.hpp>`



Inherits the following classes: [astrea::trace::FieldOfView](classastrea_1_1trace_1_1FieldOfView.md)






















































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**RectangularFieldOfView**](#function-rectangularfieldofview) (const Angle & halfCrossTrack, const Angle & halfAlongTrack) <br>_Constructor for_ [_**RectangularFieldOfView**_](classastrea_1_1trace_1_1RectangularFieldOfView.md) _._ |
| virtual bool | [**contains**](#function-contains-12) (const astro::CartesianVector&lt; Distance, astro::frames::earth::icrf &gt; & boresight, const astro::CartesianVector&lt; Distance, astro::frames::earth::icrf &gt; & target) override const<br>_Not supported: a rectangular field of view needs the sensor orientation about the boresight._  |
| virtual bool | [**contains**](#function-contains-22) (const astro::CartesianVector&lt; Distance, astro::frames::earth::icrf &gt; & boresight, const astro::CartesianVector&lt; Distance, astro::frames::earth::icrf &gt; & target, const astro::CartesianVector&lt; Distance, astro::frames::earth::icrf &gt; & alongTrack) override const<br>_Checks if a target is within the rectangular field of view._  |
| virtual Angle | [**max\_half\_angle**](#function-max_half_angle) () override const<br>_Largest off-boresight angle in the field of view, which is the angle to the corners._  |
|   | [**~RectangularFieldOfView**](#function-rectangularfieldofview) () = default<br> |


## Public Functions inherited from astrea::trace::FieldOfView

See [astrea::trace::FieldOfView](classastrea_1_1trace_1_1FieldOfView.md)

| Type | Name |
| ---: | :--- |
|   | [**FieldOfView**](classastrea_1_1trace_1_1FieldOfView.md#function-fieldofview) () = default<br>_Default constructor for_ [_**FieldOfView**_](classastrea_1_1trace_1_1FieldOfView.md) _._ |
| virtual bool | [**contains**](classastrea_1_1trace_1_1FieldOfView.md#function-contains-12) (const astro::CartesianVector&lt; Distance, astro::frames::earth::icrf &gt; & boresight, const astro::CartesianVector&lt; Distance, astro::frames::earth::icrf &gt; & target) const = 0<br>_Checks if a target is within the field of view._  |
| virtual bool | [**contains**](classastrea_1_1trace_1_1FieldOfView.md#function-contains-22) (const astro::CartesianVector&lt; Distance, astro::frames::earth::icrf &gt; & boresight, const astro::CartesianVector&lt; Distance, astro::frames::earth::icrf &gt; & target, const astro::CartesianVector&lt; Distance, astro::frames::earth::icrf &gt; & alongTrack) const<br>_Checks if a target is within the field of view, given the orientation of the sensor about its boresight._  |
| virtual Angle | [**max\_half\_angle**](classastrea_1_1trace_1_1FieldOfView.md#function-max_half_angle) () const<br>_Returns the maximum off-boresight half-angle for this field of view._  |
| virtual  | [**~FieldOfView**](classastrea_1_1trace_1_1FieldOfView.md#function-fieldofview) () = default<br>_Virtual destructor for_ [_**FieldOfView**_](classastrea_1_1trace_1_1FieldOfView.md) _._ |






















































## Detailed Description


The rectangle is aligned to an along-track axis (supplied at query time), so a target is inside the field of view when the angle between its projection onto the along-track/boresight plane and the boresight is within the along-track half-angle, and likewise for the cross-track direction. 


    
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



### function contains [1/2]

_Not supported: a rectangular field of view needs the sensor orientation about the boresight._ 
```C++
virtual bool astrea::trace::RectangularFieldOfView::contains (
    const astro::CartesianVector< Distance, astro::frames::earth::icrf > & boresight,
    const astro::CartesianVector< Distance, astro::frames::earth::icrf > & target
) override const
```





**Exception:**


* `std::logic_error` Always. 




        
Implements [*astrea::trace::FieldOfView::contains*](classastrea_1_1trace_1_1FieldOfView.md#function-contains-12)


<hr>



### function contains [2/2]

_Checks if a target is within the rectangular field of view._ 
```C++
virtual bool astrea::trace::RectangularFieldOfView::contains (
    const astro::CartesianVector< Distance, astro::frames::earth::icrf > & boresight,
    const astro::CartesianVector< Distance, astro::frames::earth::icrf > & target,
    const astro::CartesianVector< Distance, astro::frames::earth::icrf > & alongTrack
) override const
```





**Parameters:**


* `boresight` The boresight vector of the sensor. 
* `target` The target vector to check. 
* `alongTrack` Vector defining the along-track axis. Its component along the boresight is ignored. 



**Returns:**

true If the target is within the field of view. 




**Returns:**

false If the target is outside the field of view. 





        
Implements [*astrea::trace::FieldOfView::contains*](classastrea_1_1trace_1_1FieldOfView.md#function-contains-22)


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

------------------------------
The documentation for this class was generated from the following file `astrea/trace/trace/platforms/sensors/fov/RectangularFieldOfView.hpp`

