

# Class astrea::astro::MeanMotionKeplerian

**template &lt;IsFrame auto \_frame\_, [**MeanElementTheory**](namespaceastrea_1_1astro.md#enum-meanelementtheory) \_theory\_&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**MeanMotionKeplerian**](classastrea_1_1astro_1_1MeanMotionKeplerian.md)



_The_ [_**MeanMotionKeplerian**_](classastrea_1_1astro_1_1MeanMotionKeplerian.md) _class represents mean_[_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _elements with the mean motion in place of the semimajor axis._[More...](#detailed-description)

* `#include <MeanMotionKeplerian.hpp>`



Inherits the following classes: [astrea::astro::MeanElementsInterface](classastrea_1_1astro_1_1MeanElementsInterface.md)
















## Public Types inherited from astrea::astro::MeanElementsInterface

See [astrea::astro::MeanElementsInterface](classastrea_1_1astro_1_1MeanElementsInterface.md)

| Type | Name |
| ---: | :--- |
| typedef [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md)&lt; sizeof...(Elements\_T), 1, Elements\_T... &gt; | [**ArrayType**](classastrea_1_1astro_1_1MeanElementsInterface.md#typedef-arraytype)  <br>_The underlying array type representing the elements._  |
| typedef void | [**MeanElementsTag**](classastrea_1_1astro_1_1MeanElementsInterface.md#typedef-meanelementstag)  <br>_Tag type used to detect mean element sets._  |












## Public Static Attributes inherited from astrea::astro::MeanElementsInterface

See [astrea::astro::MeanElementsInterface](classastrea_1_1astro_1_1MeanElementsInterface.md)

| Type | Name |
| ---: | :--- |
|  auto | [**frame**](classastrea_1_1astro_1_1MeanElementsInterface.md#variable-frame)   = `\_frame\_`<br>_The reference frame of the mean elements._  |
|  [**MeanElementTheory**](namespaceastrea_1_1astro.md#enum-meanelementtheory) | [**theory**](classastrea_1_1astro_1_1MeanElementsInterface.md#variable-theory)   = `\_theory\_`<br>_The mean element theory the elements were created with._  |


























## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**MeanMotionKeplerian**](#function-meanmotionkeplerian-13) () = default<br>_Default constructor for_ [_**MeanMotionKeplerian**_](classastrea_1_1astro_1_1MeanMotionKeplerian.md) _._ |
|   | [**MeanMotionKeplerian**](#function-meanmotionkeplerian-23) (const MeanMotionKeplerian & other, const GravParam & mu) <br>_Constructs a_ [_**MeanMotionKeplerian**_](classastrea_1_1astro_1_1MeanMotionKeplerian.md) _object from another_[_**MeanMotionKeplerian**_](classastrea_1_1astro_1_1MeanMotionKeplerian.md) _object._ |
|   | [**MeanMotionKeplerian**](#function-meanmotionkeplerian-33) (const [**MeanKeplerian**](classastrea_1_1astro_1_1MeanKeplerian.md)&lt; \_frame\_, \_theory\_ &gt; & elements, const GravParam & mu) <br>_Constructs_ [_**MeanMotionKeplerian**_](classastrea_1_1astro_1_1MeanMotionKeplerian.md) _elements from_[_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _elements of the same theory._ |
|  Angle & | [**get\_argument\_of\_perigee**](#function-get_argument_of_perigee-12) () <br>_Get the mean argument of perigee._  |
|  const Angle & | [**get\_argument\_of\_perigee**](#function-get_argument_of_perigee-22) () const<br>_Get the mean argument of perigee._  |
|  Unitless & | [**get\_eccentricity**](#function-get_eccentricity-12) () <br>_Get the mean eccentricity._  |
|  const Unitless & | [**get\_eccentricity**](#function-get_eccentricity-22) () const<br>_Get the mean eccentricity._  |
|  Angle & | [**get\_inclination**](#function-get_inclination-12) () <br>_Get the mean inclination._  |
|  const Angle & | [**get\_inclination**](#function-get_inclination-22) () const<br>_Get the mean inclination._  |
|  Angle & | [**get\_mean\_anomaly**](#function-get_mean_anomaly-12) () <br>_Get the mean anomaly._  |
|  const Angle & | [**get\_mean\_anomaly**](#function-get_mean_anomaly-22) () const<br>_Get the mean anomaly._  |
|  AngularVelocity & | [**get\_mean\_motion**](#function-get_mean_motion-12) () <br>_Get the mean motion._  |
|  const AngularVelocity & | [**get\_mean\_motion**](#function-get_mean_motion-22) () const<br>_Get the mean motion._  |
|  Angle & | [**get\_right\_ascension**](#function-get_right_ascension-12) () <br>_Get the mean right ascension of the ascending node._  |
|  const Angle & | [**get\_right\_ascension**](#function-get_right_ascension-22) () const<br>_Get the mean right ascension of the ascending node._  |
|   | [**~MeanMotionKeplerian**](#function-meanmotionkeplerian) () = default<br>_Default destructor for_ [_**MeanMotionKeplerian**_](classastrea_1_1astro_1_1MeanMotionKeplerian.md) _._ |


## Public Functions inherited from astrea::astro::MeanElementsInterface

See [astrea::astro::MeanElementsInterface](classastrea_1_1astro_1_1MeanElementsInterface.md)

| Type | Name |
| ---: | :--- |
|  constexpr | [**MeanElementsInterface**](classastrea_1_1astro_1_1MeanElementsInterface.md#function-meanelementsinterface-14) () = default<br>_Default constructor for MeanElements._  |
|  constexpr | [**MeanElementsInterface**](classastrea_1_1astro_1_1MeanElementsInterface.md#function-meanelementsinterface-24) (const Elements\_T &... elements) <br>_Constructor for MeanElements with specified elements._  |
|  constexpr | [**MeanElementsInterface**](classastrea_1_1astro_1_1MeanElementsInterface.md#function-meanelementsinterface-34) (const [**ArrayType**](classastrea_1_1astro_1_1MeanElementsInterface.md#typedef-arraytype) & elements) <br>_Constructor for MeanElements with an existing array of elements._  |
|  constexpr | [**MeanElementsInterface**](classastrea_1_1astro_1_1MeanElementsInterface.md#function-meanelementsinterface-44) ([**ArrayType**](classastrea_1_1astro_1_1MeanElementsInterface.md#typedef-arraytype) && elements) <br>_Constructor for MeanElements by moving an existing array of elements._  |
|  auto | [**force\_to\_double\_vector**](classastrea_1_1astro_1_1MeanElementsInterface.md#function-force_to_double_vector) () const<br>_Flatten to a 1D vector of doubles._  |
|  auto | [**force\_to\_element\_array**](classastrea_1_1astro_1_1MeanElementsInterface.md#function-force_to_element_array) () const<br>_Convert to a raw_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |
|  [**ArrayType::TupleType**](structastrea_1_1astro_1_1ElementMatrix.md#typedef-tupletype) | [**force\_to\_tuple**](classastrea_1_1astro_1_1MeanElementsInterface.md#function-force_to_tuple) () const<br>_Convert to a raw tuple._  |
|  auto & | [**get**](classastrea_1_1astro_1_1MeanElementsInterface.md#function-get-12) () <br>_Access an element of the array by its flat index._  |
|  const auto & | [**get**](classastrea_1_1astro_1_1MeanElementsInterface.md#function-get-22) () const<br>_Access an element of the array by its flat index (const version)._  |
|  Derived\_T | [**operator\***](classastrea_1_1astro_1_1MeanElementsInterface.md#function-operator) (const T & scalar) const<br>_Multiplication by a scalar._  |
|  Derived\_T & | [**operator\*=**](classastrea_1_1astro_1_1MeanElementsInterface.md#function-operator_1) (const T & scalar) <br>_Multiplication assignment by a scalar._  |
|  Derived\_T | [**operator+**](classastrea_1_1astro_1_1MeanElementsInterface.md#function-operator_2) (const Derived\_T & other) const<br>_Element-wise addition._  |
|  Derived\_T & | [**operator+=**](classastrea_1_1astro_1_1MeanElementsInterface.md#function-operator_3) (const Derived\_T & other) <br>_Element-wise addition assignment._  |
|  Derived\_T | [**operator-**](classastrea_1_1astro_1_1MeanElementsInterface.md#function-operator-) () const<br>_Unary negation._  |
|  Derived\_T | [**operator-**](classastrea_1_1astro_1_1MeanElementsInterface.md#function-operator-_1) (const Derived\_T & other) const<br>_Element-wise subtraction._  |
|  Derived\_T & | [**operator-=**](classastrea_1_1astro_1_1MeanElementsInterface.md#function-operator-_2) (const Derived\_T & other) <br>_Element-wise subtraction assignment._  |
|  Derived\_T | [**operator/**](classastrea_1_1astro_1_1MeanElementsInterface.md#function-operator_4) (const T & scalar) const<br>_Division by a scalar._  |
|  Derived\_T & | [**operator/=**](classastrea_1_1astro_1_1MeanElementsInterface.md#function-operator_5) (const T & scalar) <br>_Division assignment by a scalar._  |




## Public Static Functions inherited from astrea::astro::MeanElementsInterface

See [astrea::astro::MeanElementsInterface](classastrea_1_1astro_1_1MeanElementsInterface.md)

| Type | Name |
| ---: | :--- |
|  Derived\_T | [**from\_double\_vector**](classastrea_1_1astro_1_1MeanElementsInterface.md#function-from_double_vector) (const std::vector&lt; double &gt; & vec) <br>_Create mean elements from a std::vector of doubles._  |












## Protected Attributes inherited from astrea::astro::MeanElementsInterface

See [astrea::astro::MeanElementsInterface](classastrea_1_1astro_1_1MeanElementsInterface.md)

| Type | Name |
| ---: | :--- |
|  [**ArrayType**](classastrea_1_1astro_1_1MeanElementsInterface.md#typedef-arraytype) | [**\_elements**](classastrea_1_1astro_1_1MeanElementsInterface.md#variable-_elements)  <br>_The underlying array of mean elements._  |






































## Detailed Description


This is the form in which two-line elements and general perturbations (OMM) data are published. The mean motion is the secular rate of the mean anomaly, in radians per unit time, so unlike a revolutions-per-day figure it can't be confused with the two-body `sqrt(mu / a^3)`: the two differ by the J2 contribution, which is why the conversion to [**MeanKeplerian**](classastrea_1_1astro_1_1MeanKeplerian.md) is theory dependent. The conversion is available for theories where `has_mean_motion_convention(theory)` is true and uses the first-order J2 relation, taking J2 and the equatorial radius from the origin of the frame.




**Template parameters:**


* `_frame_` The reference frame of the mean elements. 
* `_theory_` The mean element theory the elements were created with. 




    
## Public Functions Documentation




### function MeanMotionKeplerian [1/3]

_Default constructor for_ [_**MeanMotionKeplerian**_](classastrea_1_1astro_1_1MeanMotionKeplerian.md) _._
```C++
astrea::astro::MeanMotionKeplerian::MeanMotionKeplerian () = default
```




<hr>



### function MeanMotionKeplerian [2/3]

_Constructs a_ [_**MeanMotionKeplerian**_](classastrea_1_1astro_1_1MeanMotionKeplerian.md) _object from another_[_**MeanMotionKeplerian**_](classastrea_1_1astro_1_1MeanMotionKeplerian.md) _object._
```C++
inline astrea::astro::MeanMotionKeplerian::MeanMotionKeplerian (
    const MeanMotionKeplerian & other,
    const GravParam & mu
) 
```





**Parameters:**


* `other` The mean elements to copy. 
* `mu` Unused. Present for uniformity with the other element set conversions. 




        

<hr>



### function MeanMotionKeplerian [3/3]

_Constructs_ [_**MeanMotionKeplerian**_](classastrea_1_1astro_1_1MeanMotionKeplerian.md) _elements from_[_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _elements of the same theory._
```C++
astrea::astro::MeanMotionKeplerian::MeanMotionKeplerian (
    const MeanKeplerian < _frame_, _theory_ > & elements,
    const GravParam & mu
) 
```





**Parameters:**


* `elements` The mean [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) elements to convert. 
* `mu` The gravitational parameter of the central body. 




        

<hr>



### function get\_argument\_of\_perigee [1/2]

_Get the mean argument of perigee._ 
```C++
inline Angle & astrea::astro::MeanMotionKeplerian::get_argument_of_perigee () 
```




<hr>



### function get\_argument\_of\_perigee [2/2]

_Get the mean argument of perigee._ 
```C++
inline const Angle & astrea::astro::MeanMotionKeplerian::get_argument_of_perigee () const
```




<hr>



### function get\_eccentricity [1/2]

_Get the mean eccentricity._ 
```C++
inline Unitless & astrea::astro::MeanMotionKeplerian::get_eccentricity () 
```




<hr>



### function get\_eccentricity [2/2]

_Get the mean eccentricity._ 
```C++
inline const Unitless & astrea::astro::MeanMotionKeplerian::get_eccentricity () const
```




<hr>



### function get\_inclination [1/2]

_Get the mean inclination._ 
```C++
inline Angle & astrea::astro::MeanMotionKeplerian::get_inclination () 
```




<hr>



### function get\_inclination [2/2]

_Get the mean inclination._ 
```C++
inline const Angle & astrea::astro::MeanMotionKeplerian::get_inclination () const
```




<hr>



### function get\_mean\_anomaly [1/2]

_Get the mean anomaly._ 
```C++
inline Angle & astrea::astro::MeanMotionKeplerian::get_mean_anomaly () 
```




<hr>



### function get\_mean\_anomaly [2/2]

_Get the mean anomaly._ 
```C++
inline const Angle & astrea::astro::MeanMotionKeplerian::get_mean_anomaly () const
```




<hr>



### function get\_mean\_motion [1/2]

_Get the mean motion._ 
```C++
inline AngularVelocity & astrea::astro::MeanMotionKeplerian::get_mean_motion () 
```




<hr>



### function get\_mean\_motion [2/2]

_Get the mean motion._ 
```C++
inline const AngularVelocity & astrea::astro::MeanMotionKeplerian::get_mean_motion () const
```




<hr>



### function get\_right\_ascension [1/2]

_Get the mean right ascension of the ascending node._ 
```C++
inline Angle & astrea::astro::MeanMotionKeplerian::get_right_ascension () 
```




<hr>



### function get\_right\_ascension [2/2]

_Get the mean right ascension of the ascending node._ 
```C++
inline const Angle & astrea::astro::MeanMotionKeplerian::get_right_ascension () const
```




<hr>



### function ~MeanMotionKeplerian 

_Default destructor for_ [_**MeanMotionKeplerian**_](classastrea_1_1astro_1_1MeanMotionKeplerian.md) _._
```C++
astrea::astro::MeanMotionKeplerian::~MeanMotionKeplerian () = default
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/mean_elements/MeanMotionKeplerian.hpp`

