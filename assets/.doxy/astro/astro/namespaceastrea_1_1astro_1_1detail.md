

# Namespace astrea::astro::detail



[**Namespace List**](namespaces.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**detail**](namespaceastrea_1_1astro_1_1detail.md)




















## Classes

| Type | Name |
| ---: | :--- |
| struct | [**AxisBase**](structastrea_1_1astro_1_1detail_1_1AxisBase.md) <br> |
| struct | [**BarycenterBase**](structastrea_1_1astro_1_1detail_1_1BarycenterBase.md) <br> |
| struct | [**BodyFixedFrameBase**](structastrea_1_1astro_1_1detail_1_1BodyFixedFrameBase.md) <br> |
| struct | [**CelestialBodyBase**](structastrea_1_1astro_1_1detail_1_1CelestialBodyBase.md) <br> |
| struct | [**EquinoctialPlane**](structastrea_1_1astro_1_1detail_1_1EquinoctialPlane.md) &lt;frame&gt;<br>_The unit vectors f and g of the direct equinoctial frame, spanning the orbit plane._  |
| struct | [**EventInner**](structastrea_1_1astro_1_1detail_1_1EventInner.md) &lt;typename T&gt;<br>_A template class for_ [_**Event**_](classastrea_1_1astro_1_1Event.md) _inner implementations._ |
| struct | [**EventInnerBase**](structastrea_1_1astro_1_1detail_1_1EventInnerBase.md) <br>_Pure virtual base class for_ [_**Event**_](classastrea_1_1astro_1_1Event.md) _inner implementations._ |
| struct | [**FrameBase**](structastrea_1_1astro_1_1detail_1_1FrameBase.md) <br>_Empty base class for all frames in astrea. This allows us to use std::derived\_from to check if a type is a frame._  |
| struct | [**NullUserDefinedState**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedState.md) <br>_A null implementation of a user-defined state, used as a default._  |
| struct | [**NullUserDefinedStatePartial**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedStatePartial.md) <br>_A null implementation of a user-defined state partial, used as a default._  |
| struct | [**OriginBase**](structastrea_1_1astro_1_1detail_1_1OriginBase.md) <br> |
| struct | [**SynodicFrameBase**](structastrea_1_1astro_1_1detail_1_1SynodicFrameBase.md) <br> |
| struct | [**UserDefinedStateInner**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInner.md) &lt;typename T&gt;<br>_Template class for type-erased user-defined state implementations._  |
| struct | [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) <br>_Base class for type-erased user-defined state implementations._  |
| struct | [**UserDefinedStatePartialInner**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInner.md) &lt;typename T&gt;<br>_Template class for type-erased user-defined state partial implementations._  |
| struct | [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) <br>_Base class for type-erased user-defined state partial implementations._  |
| struct | [**VehicleInner**](structastrea_1_1astro_1_1detail_1_1VehicleInner.md) &lt;typename T&gt;<br>_A template class for vehicle inner implementations._  |
| struct | [**VehicleInnerBase**](structastrea_1_1astro_1_1detail_1_1VehicleInnerBase.md) <br>_Pure virtual base class for vehicle inner implementations._  |
| struct | [**apply\_nttp\_template**](structastrea_1_1astro_1_1detail_1_1apply__nttp__template.md) &lt;T, typename Tuple&gt;<br> |
| struct | [**apply\_nttp\_template&lt; T, std::tuple&lt; Frames... &gt; &gt;**](structastrea_1_1astro_1_1detail_1_1apply__nttp__template_3_01T_00_01std_1_1tuple_3_01Frames_8_8_8_01_4_01_4.md) &lt;T, Frames&gt;<br> |
| struct | [**apply\_template**](structastrea_1_1astro_1_1detail_1_1apply__template.md) &lt;T, typename Tuple&gt;<br> |
| struct | [**apply\_template&lt; T, std::tuple&lt; Frames... &gt; &gt;**](structastrea_1_1astro_1_1detail_1_1apply__template_3_01T_00_01std_1_1tuple_3_01Frames_8_8_8_01_4_01_4.md) &lt;T, Frames&gt;<br> |
| struct | [**multi\_tuple\_cat**](structastrea_1_1astro_1_1detail_1_1multi__tuple__cat.md) &lt;Tuples&gt;<br> |
| struct | [**multi\_tuple\_cat&lt; First, Rest... &gt;**](structastrea_1_1astro_1_1detail_1_1multi__tuple__cat_3_01First_00_01Rest_8_8_8_01_4.md) &lt;typename First, Rest&gt;<br> |
| struct | [**multi\_tuple\_cat&lt; Only &gt;**](structastrea_1_1astro_1_1detail_1_1multi__tuple__cat_3_01Only_01_4.md) &lt;typename Only&gt;<br> |
| struct | [**multi\_tuple\_cat&lt;&gt;**](structastrea_1_1astro_1_1detail_1_1multi__tuple__cat_3_4.md) &lt;&gt;<br> |
| struct | [**tuple\_cat\_types**](structastrea_1_1astro_1_1detail_1_1tuple__cat__types.md) &lt;typename TupleA, typename TupleB&gt;<br> |
| struct | [**tuple\_cat\_types&lt; std::tuple&lt; As... &gt;, std::tuple&lt; Bs... &gt; &gt;**](structastrea_1_1astro_1_1detail_1_1tuple__cat__types_3_01std_1_1tuple_3_01As_8_8_8_01_4_00_01std8cf8a2c8692dfec60c2615039d60391f.md) &lt;As, Bs&gt;<br> |
| struct | [**tuple\_to\_variant**](structastrea_1_1astro_1_1detail_1_1tuple__to__variant.md) &lt;typename Tuple, Extra&gt;<br> |
| struct | [**tuple\_to\_variant&lt; std::tuple&lt; Ts... &gt;, Extra... &gt;**](structastrea_1_1astro_1_1detail_1_1tuple__to__variant_3_01std_1_1tuple_3_01Ts_8_8_8_01_4_00_01Extra_8_8_8_01_4.md) &lt;Ts, Extra&gt;<br> |


## Public Types

| Type | Name |
| ---: | :--- |
| typedef typename [**tuple\_cat\_types**](structastrea_1_1astro_1_1detail_1_1tuple__cat__types.md)&lt; [**AutomaticallyRegisteredFrames**](namespaceastrea_1_1astro.md#typedef-automaticallyregisteredframes), typename [**ExtraRegisteredFrames**](structastrea_1_1astro_1_1ExtraRegisteredFrames.md)&lt;&gt;::type &gt;::type | [**AllRegisteredFrames**](#typedef-allregisteredframes)  <br>_Alias for the full tuple of registered frames (built-in + user-registered)._  |
| enum  | [**MeanOsculatingDirection**](#enum-meanosculatingdirection)  <br>_The direction of a mean &lt;-&gt; osculating element map._  |




## Public Attributes

| Type | Name |
| ---: | :--- |
|  bool | [**always\_false\_type\_v**](#variable-always_false_type_v)   = `false`<br> |
















## Public Functions

| Type | Name |
| ---: | :--- |
|  [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md)&lt; frame &gt; | [**brouwer\_map**](#function-brouwer_map) (const [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md)&lt; frame &gt; & in, const [**MeanOsculatingDirection**](namespaceastrea_1_1astro_1_1detail.md#enum-meanosculatingdirection) direction, const Unitless & j2, const Distance & radius) <br>_First-order J2 short-period map of Brouwer's theory between mean and osculating_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _elements._ |
|  [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md)&lt; frame &gt; | [**brouwer\_map**](#function-brouwer_map) (const [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md)&lt; frame &gt; & in, const [**MeanOsculatingDirection**](namespaceastrea_1_1astro_1_1detail.md#enum-meanosculatingdirection) direction) <br>_Brouwer's first-order J2 map, taking J2 and the equatorial radius from the origin of the frame._  |
|  [**EquinoctialPlane**](structastrea_1_1astro_1_1detail_1_1EquinoctialPlane.md)&lt; frame &gt; | [**build\_equinoctial\_plane**](#function-build_equinoctial_plane) (const Unitless & p, const Unitless & q) <br>_Build the direct equinoctial frame from p = tan(i/2) sin(Omega) and q = tan(i/2) cos(Omega)._  |
|  [**DirectionCosineMatrix**](structastrea_1_1astro_1_1DirectionCosineMatrix.md)&lt; [**frames::earth::cep**](structastrea_1_1astro_1_1frames_1_1earth_1_1cep.md), frames::earth::itrf &gt; | [**cep\_to\_itrf**](#function-cep_to_itrf) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date, const auto & nutation) <br> |
|  [**DirectionCosineMatrix**](structastrea_1_1astro_1_1DirectionCosineMatrix.md)&lt; in\_frame, out\_frame &gt; | [**icrf\_to\_cep**](#function-icrf_to_cep) (const Unitless & T, const auto & nutation) <br> |
|  AngularVelocity | [**mean\_motion\_from\_semimajor**](#function-mean_motion_from_semimajor) (const Distance & a, const Unitless & ecc, const Angle & inc, const GravParam & mu) <br>_Mean motion, i.e. the secular rate of the mean anomaly, for a given mean semimajor axis._  |
|  auto | [**select\_primary\_fixed\_frame**](#function-select_primary_fixed_frame) (Body\_T body) <br>_Compile-time selection of astrea's primary fixed frame._  |
|  auto | [**select\_primary\_inertial\_frame**](#function-select_primary_inertial_frame) (Body\_T body, Axis\_T axis) <br>_Compile-time selection of astrea's primary inertial frame._  |
|  Distance | [**semimajor\_from\_mean\_motion**](#function-semimajor_from_mean_motion) (const AngularVelocity & n, const Unitless & ecc, const Angle & inc, const GravParam & mu) <br>_Mean semimajor axis for a given mean motion. Inverts mean\_motion\_from\_semimajor._  |




























## Public Types Documentation




### typedef AllRegisteredFrames 

_Alias for the full tuple of registered frames (built-in + user-registered)._ 
```C++
using astrea::astro::detail::AllRegisteredFrames =  typename tuple_cat_types<AutomaticallyRegisteredFrames, typename ExtraRegisteredFrames<>::type>::type;
```




<hr>



### enum MeanOsculatingDirection 

_The direction of a mean &lt;-&gt; osculating element map._ 
```C++
enum astrea::astro::detail::MeanOsculatingDirection {
    MEAN_TO_OSCULATING,
    OSCULATING_TO_MEAN
};
```




<hr>
## Public Attributes Documentation




### variable always\_false\_type\_v 

```C++
bool astrea::astro::detail::always_false_type_v;
```




<hr>
## Public Functions Documentation




### function brouwer\_map 

_First-order J2 short-period map of Brouwer's theory between mean and osculating_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _elements._
```C++
template<IsFrame auto frame>
Keplerian < frame > astrea::astro::detail::brouwer_map (
    const Keplerian < frame > & in,
    const MeanOsculatingDirection direction,
    const Unitless & j2,
    const Distance & radius
) 
```



Formulated as in Schaub & Junkins, "Analytical Mechanics of Space Systems", Appendix F. The same expressions map mean -&gt; osculating and, with J2 negated, give the first-order inverse osculating -&gt; mean, so the round trip closes to O(J2^2). Both sets are expressed with a true anomaly.




**Template parameters:**


* `frame` The frame of the elements. Must be centered on a body whose equator is the reference plane. 



**Parameters:**


* `in` The elements to map. 
* `direction` Whether to map mean -&gt; osculating or osculating -&gt; mean. 
* `j2` The J2 coefficient of the central body. 
* `radius` The equatorial radius of the central body. 



**Returns:**

The mapped elements. 




**Exception:**


* `std::invalid_argument` If the elements are not elliptic. 
* `std::domain_error` If the inclination is critical (cos^2(i) = 1/5), or the result is not elliptic. 




        

<hr>



### function brouwer\_map 

_Brouwer's first-order J2 map, taking J2 and the equatorial radius from the origin of the frame._ 
```C++
template<IsFrame auto frame>
Keplerian < frame > astrea::astro::detail::brouwer_map (
    const Keplerian < frame > & in,
    const MeanOsculatingDirection direction
) 
```





**Template parameters:**


* `frame` The frame of the elements. Must be centered on a celestial body whose equator is the reference plane. 



**Parameters:**


* `in` The elements to map. 
* `direction` Whether to map mean -&gt; osculating or osculating -&gt; mean. 



**Returns:**

The mapped elements. 





        

<hr>



### function build\_equinoctial\_plane 

_Build the direct equinoctial frame from p = tan(i/2) sin(Omega) and q = tan(i/2) cos(Omega)._ 
```C++
template<IsFrame auto frame>
EquinoctialPlane < frame > astrea::astro::detail::build_equinoctial_plane (
    const Unitless & p,
    const Unitless & q
) 
```





**Template parameters:**


* `frame` The reference frame 



**Parameters:**


* `p` The p coordinate 
* `q` The q coordinate 



**Returns:**

[**EquinoctialPlane&lt;frame&gt;**](structastrea_1_1astro_1_1detail_1_1EquinoctialPlane.md) The in-plane unit vectors 





        

<hr>



### function cep\_to\_itrf 

```C++
inline DirectionCosineMatrix < frames::earth::cep , frames::earth::itrf > astrea::astro::detail::cep_to_itrf (
    const Date & date,
    const auto & nutation
) 
```




<hr>



### function icrf\_to\_cep 

```C++
template<IsFrame auto in_frame, IsFrame auto out_frame>
inline DirectionCosineMatrix < in_frame, out_frame > astrea::astro::detail::icrf_to_cep (
    const Unitless & T,
    const auto & nutation
) 
```




<hr>



### function mean\_motion\_from\_semimajor 

_Mean motion, i.e. the secular rate of the mean anomaly, for a given mean semimajor axis._ 
```C++
template<IsFrame auto frame>
AngularVelocity astrea::astro::detail::mean_motion_from_semimajor (
    const Distance & a,
    const Unitless & ecc,
    const Angle & inc,
    const GravParam & mu
) 
```



First order in J2: n = sqrt(mu / a^3) \* (1 + 3/4 J2 (Re / a)^2 (3 cos^2(i) - 1) / (1 - e^2)^(3/2)). This is the relation shared by the Brouwer and Kozai theories, and used by SGP4 for its "Kozai" mean motion. J2 and the equatorial radius are taken from the origin of the frame.




**Template parameters:**


* `frame` The frame of the elements. 



**Parameters:**


* `a` The mean semimajor axis. 
* `ecc` The mean eccentricity. 
* `inc` The mean inclination. 
* `mu` The gravitational parameter of the central body. 



**Returns:**

The mean motion. 





        

<hr>



### function select\_primary\_fixed\_frame 

_Compile-time selection of astrea's primary fixed frame._ 
```C++
template<IsCelestialBody Body_T>
inline auto astrea::astro::detail::select_primary_fixed_frame (
    Body_T body
) 
```




<hr>



### function select\_primary\_inertial\_frame 

_Compile-time selection of astrea's primary inertial frame._ 
```C++
template<IsCelestialBody Body_T, IsAxis Axis_T>
inline auto astrea::astro::detail::select_primary_inertial_frame (
    Body_T body,
    Axis_T axis
) 
```




<hr>



### function semimajor\_from\_mean\_motion 

_Mean semimajor axis for a given mean motion. Inverts mean\_motion\_from\_semimajor._ 
```C++
template<IsFrame auto frame>
Distance astrea::astro::detail::semimajor_from_mean_motion (
    const AngularVelocity & n,
    const Unitless & ecc,
    const Angle & inc,
    const GravParam & mu
) 
```





**Template parameters:**


* `frame` The frame of the elements. 



**Parameters:**


* `n` The mean motion. 
* `ecc` The mean eccentricity. 
* `inc` The mean inclination. 
* `mu` The gravitational parameter of the central body. 



**Returns:**

The mean semimajor axis. 




**Exception:**


* `std::invalid_argument` If the mean motion is not positive or the eccentricity is not elliptic. 
* `std::domain_error` If the inversion does not converge. 




        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/frames/definitions/defined_rotations_earth.hpp`

