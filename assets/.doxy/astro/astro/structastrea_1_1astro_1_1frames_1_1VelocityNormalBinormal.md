

# Struct astrea::astro::frames::VelocityNormalBinormal

**template &lt;IsFrame auto \_parent\_&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**frames**](namespaceastrea_1_1astro_1_1frames.md) **>** [**VelocityNormalBinormal**](structastrea_1_1astro_1_1frames_1_1VelocityNormalBinormal.md)



_Class representing the Velocity, Normal, Binormal (VNB) frame._ 

* `#include <VelocityNormalBinormal.hpp>`



Inherits the following classes: [astrea::astro::DynamicFrame](structastrea_1_1astro_1_1DynamicFrame.md)














## Public Types

| Type | Name |
| ---: | :--- |
| typedef [**VnbTag**](structastrea_1_1astro_1_1frames_1_1VnbTag.md)&lt; \_parent\_ &gt; | [**tag\_type**](#typedef-tag_type)  <br>_Tag type for this frame._  |












## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  auto | [**parent**](#variable-parent)   = `\_parent\_`<br>_The reference frame of the VNB frame._  |
|  [**tag\_type**](structastrea_1_1astro_1_1frames_1_1VelocityNormalBinormal.md#typedef-tag_type) | [**tag**](#variable-tag)   = `{}`<br>_Empty frame tag satisfying_ IsFrame _._ |


## Public Static Attributes inherited from astrea::astro::DynamicFrame

See [astrea::astro::DynamicFrame](structastrea_1_1astro_1_1DynamicFrame.md)

| Type | Name |
| ---: | :--- |
|  auto | [**parent**](structastrea_1_1astro_1_1DynamicFrame.md#variable-parent)   = `\_parent\_`<br>_The reference frame of the dynamic frame._  |


























## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**VelocityNormalBinormal**](#function-velocitynormalbinormal-12) (const [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; [**parent**](structastrea_1_1astro_1_1frames_1_1VelocityNormalBinormal.md#variable-parent) &gt; & position, const [**VelocityVector**](namespaceastrea_1_1astro.md#typedef-velocityvector)&lt; [**parent**](structastrea_1_1astro_1_1frames_1_1VelocityNormalBinormal.md#variable-parent) &gt; & velocity) <br>_Constructor for instantaneous dynamic state/frames._  |
|   | [**VelocityNormalBinormal**](#function-velocitynormalbinormal-22) () = delete<br>_Default constructor is deleted to prevent instantiation without a parent frame._  |
|  [**DirectionCosineMatrix**](structastrea_1_1astro_1_1DirectionCosineMatrix.md)&lt; [**parent**](structastrea_1_1astro_1_1frames_1_1VelocityNormalBinormal.md#variable-parent), [**tag**](structastrea_1_1astro_1_1frames_1_1VelocityNormalBinormal.md#variable-tag) &gt; | [**get\_dcm**](#function-get_dcm) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) const<br>_Gets the_ [_**Direction**_](namespaceastrea_1_1astro.md#typedef-direction) _Cosine Matrix (_[_**DCM**_](namespaceastrea_1_1astro.md#typedef-dcm) _) for the VNB frame at a given date._ |


## Public Functions inherited from astrea::astro::DynamicFrame

See [astrea::astro::DynamicFrame](structastrea_1_1astro_1_1DynamicFrame.md)

| Type | Name |
| ---: | :--- |
|  [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt; Value\_T, \_self\_ &gt; | [**rotate\_into\_this\_frame**](structastrea_1_1astro_1_1DynamicFrame.md#function-rotate_into_this_frame) (const [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt; Value\_T, [**parent**](structastrea_1_1astro_1_1DynamicFrame.md#variable-parent) &gt; & vec, const [**Date**](classastrea_1_1astro_1_1Date.md) & date) const<br>_Rotates a_ [_**CartesianVector**_](structastrea_1_1astro_1_1CartesianVector.md) _from the parent frame to this frame's coordinates._ |
|  [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt; Value\_T, [**parent**](structastrea_1_1astro_1_1DynamicFrame.md#variable-parent) &gt; | [**rotate\_out\_of\_this\_frame**](structastrea_1_1astro_1_1DynamicFrame.md#function-rotate_out_of_this_frame) (const [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt; Value\_T, \_self\_ &gt; & vec, const [**Date**](classastrea_1_1astro_1_1Date.md) & date) const<br>_Rotates a_ [_**CartesianVector**_](structastrea_1_1astro_1_1CartesianVector.md) _from this frame's coordinates to the parent frame coordinates._ |
|  [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; [**parent**](structastrea_1_1astro_1_1DynamicFrame.md#variable-parent) &gt; | [**transform\_from\_this\_frame**](structastrea_1_1astro_1_1DynamicFrame.md#function-transform_from_this_frame) (const [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; \_self\_ &gt; & vec, const [**Date**](classastrea_1_1astro_1_1Date.md) & date) const<br>_Converts a_ [_**CartesianVector**_](structastrea_1_1astro_1_1CartesianVector.md) _from this frame's coordinates to the parent frame coordinates._ |
|  [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; \_self\_ &gt; | [**transform\_to\_this\_frame**](structastrea_1_1astro_1_1DynamicFrame.md#function-transform_to_this_frame) (const [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; [**parent**](structastrea_1_1astro_1_1DynamicFrame.md#variable-parent) &gt; & vec, const [**Date**](classastrea_1_1astro_1_1Date.md) & date) const<br>_Converts a_ [_**CartesianVector**_](structastrea_1_1astro_1_1CartesianVector.md) _from the parent frame to this frame's coordinates._ |
















## Protected Attributes inherited from astrea::astro::DynamicFrame

See [astrea::astro::DynamicFrame](structastrea_1_1astro_1_1DynamicFrame.md)

| Type | Name |
| ---: | :--- |
|  [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; [**parent**](structastrea_1_1astro_1_1DynamicFrame.md#variable-parent) &gt; | [**\_position**](structastrea_1_1astro_1_1DynamicFrame.md#variable-_position)  <br>_The position vector._  |
|  [**VelocityVector**](namespaceastrea_1_1astro.md#typedef-velocityvector)&lt; [**parent**](structastrea_1_1astro_1_1DynamicFrame.md#variable-parent) &gt; | [**\_velocity**](structastrea_1_1astro_1_1DynamicFrame.md#variable-_velocity)  <br>_The velocity vector._  |
































## Protected Functions inherited from astrea::astro::DynamicFrame

See [astrea::astro::DynamicFrame](structastrea_1_1astro_1_1DynamicFrame.md)

| Type | Name |
| ---: | :--- |
|   | [**DynamicFrame**](structastrea_1_1astro_1_1DynamicFrame.md#function-dynamicframe) (const [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; \_parent\_ &gt; & position, const [**VelocityVector**](namespaceastrea_1_1astro.md#typedef-velocityvector)&lt; \_parent\_ &gt; & velocity) <br>_Constructor for instantaneous dynamic state/frames._  |
|  [**RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; [**parent**](structastrea_1_1astro_1_1DynamicFrame.md#variable-parent) &gt; | [**get\_position**](structastrea_1_1astro_1_1DynamicFrame.md#function-get_position) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) const<br>_Gets the inertial position vector at a given date._  |
|  [**VelocityVector**](namespaceastrea_1_1astro.md#typedef-velocityvector)&lt; [**parent**](structastrea_1_1astro_1_1DynamicFrame.md#variable-parent) &gt; | [**get\_velocity**](structastrea_1_1astro_1_1DynamicFrame.md#function-get_velocity) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) const<br>_Gets the inertial velocity vector at a given date._  |






## Public Types Documentation




### typedef tag\_type 

_Tag type for this frame._ 
```C++
using astrea::astro::frames::VelocityNormalBinormal< _parent_ >::tag_type =  VnbTag<_parent_>;
```




<hr>
## Public Static Attributes Documentation




### variable parent 

_The reference frame of the VNB frame._ 
```C++
auto astrea::astro::frames::VelocityNormalBinormal< _parent_ >::parent;
```




<hr>



### variable tag 

_Empty frame tag satisfying_ IsFrame _._
```C++
tag_type astrea::astro::frames::VelocityNormalBinormal< _parent_ >::tag;
```




<hr>
## Public Functions Documentation




### function VelocityNormalBinormal [1/2]

_Constructor for instantaneous dynamic state/frames._ 
```C++
inline astrea::astro::frames::VelocityNormalBinormal::VelocityNormalBinormal (
    const RadiusVector < parent > & position,
    const VelocityVector < parent > & velocity
) 
```





**Parameters:**


* `position` The position vector in the parent frame. 
* `velocity` The velocity vector in the parent frame. 




        

<hr>



### function VelocityNormalBinormal [2/2]

_Default constructor is deleted to prevent instantiation without a parent frame._ 
```C++
astrea::astro::frames::VelocityNormalBinormal::VelocityNormalBinormal () = delete
```




<hr>



### function get\_dcm 

_Gets the_ [_**Direction**_](namespaceastrea_1_1astro.md#typedef-direction) _Cosine Matrix (_[_**DCM**_](namespaceastrea_1_1astro.md#typedef-dcm) _) for the VNB frame at a given date._
```C++
inline DirectionCosineMatrix < parent , tag > astrea::astro::frames::VelocityNormalBinormal::get_dcm (
    const Date & date
) const
```





**Parameters:**


* `date` The date for which the [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm) is requested. 



**Returns:**

[**DirectionCosineMatrix&lt;parent, VelocityNormalBinormal&gt;**](structastrea_1_1astro_1_1DirectionCosineMatrix.md) The [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm) from parent to VNB. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/frames/definitions/dynamic_frames/VelocityNormalBinormal.hpp`

