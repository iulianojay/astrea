

# Class astrea::astro::MeanKeplerian

**template &lt;IsFrame auto \_frame\_, [**MeanElementTheory**](namespaceastrea_1_1astro.md#enum-meanelementtheory) \_theory\_&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**MeanKeplerian**](classastrea_1_1astro_1_1MeanKeplerian.md)



_The_ [_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _class represents mean_[_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _orbital elements._[More...](#detailed-description)

* `#include <MeanKeplerian.hpp>`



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
|   | [**MeanKeplerian**](#function-meankeplerian-19) () = default<br>_Default constructor for_ [_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _._ |
|   | [**MeanKeplerian**](#function-meankeplerian-29) (const MeanKeplerian & other, const GravParam & mu) <br>_Constructs a_ [_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _object from another_[_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _object._ |
|   | [**MeanKeplerian**](#function-meankeplerian-39) (const [**MeanEquinoctial**](classastrea_1_1astro_1_1MeanEquinoctial.md)&lt; \_frame\_, \_theory\_ &gt; & elements, const GravParam & mu) <br>_Constructs_ [_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _elements from_[_**MeanEquinoctial**_](classastrea_1_1astro_1_1MeanEquinoctial.md) _elements of the same theory._ |
|   | [**MeanKeplerian**](#function-meankeplerian-49) (const [**MeanMotionKeplerian**](classastrea_1_1astro_1_1MeanMotionKeplerian.md)&lt; \_frame\_, \_theory\_ &gt; & elements, const GravParam & mu) <br>_Constructs_ [_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _elements from_[_**MeanMotionKeplerian**_](classastrea_1_1astro_1_1MeanMotionKeplerian.md) _elements of the same theory._ |
|   | [**MeanKeplerian**](#function-meankeplerian-59) (const [**MeanNonsingular**](classastrea_1_1astro_1_1MeanNonsingular.md)&lt; \_frame\_, \_theory\_ &gt; & elements, const GravParam & mu) <br>_Constructs_ [_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _elements from_[_**MeanNonsingular**_](classastrea_1_1astro_1_1MeanNonsingular.md) _elements of the same theory._ |
|   | [**MeanKeplerian**](#function-meankeplerian-69) (const [**MeanDsstEquinoctial**](classastrea_1_1astro_1_1MeanDsstEquinoctial.md)&lt; \_frame\_, \_theory\_ &gt; & elements, const GravParam & mu) <br>_Constructs_ [_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _elements from_[_**MeanDsstEquinoctial**_](classastrea_1_1astro_1_1MeanDsstEquinoctial.md) _elements of the same theory._ |
|   | [**MeanKeplerian**](#function-meankeplerian-79) (const [**MeanDelaunay**](classastrea_1_1astro_1_1MeanDelaunay.md)&lt; \_frame\_, \_theory\_ &gt; & elements, const GravParam & mu) <br>_Constructs_ [_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _elements from_[_**MeanDelaunay**_](classastrea_1_1astro_1_1MeanDelaunay.md) _elements of the same theory._ |
|   | [**MeanKeplerian**](#function-meankeplerian-89) (const [**MeanPoincare**](classastrea_1_1astro_1_1MeanPoincare.md)&lt; \_frame\_, \_theory\_ &gt; & elements, const GravParam & mu) <br>_Constructs_ [_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _elements from_[_**MeanPoincare**_](classastrea_1_1astro_1_1MeanPoincare.md) _elements of the same theory._ |
|   | [**MeanKeplerian**](#function-meankeplerian-99) (const [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md)&lt; \_frame\_ &gt; & osculating, const GravParam & mu) <br>_Constructs mean elements from osculating_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _elements._ |
|  Angle & | [**get\_argument\_of\_perigee**](#function-get_argument_of_perigee-12) () <br>_Get the mean argument of perigee._  |
|  const Angle & | [**get\_argument\_of\_perigee**](#function-get_argument_of_perigee-22) () const<br>_Get the mean argument of perigee._  |
|  Unitless & | [**get\_eccentricity**](#function-get_eccentricity-12) () <br>_Get the mean eccentricity._  |
|  const Unitless & | [**get\_eccentricity**](#function-get_eccentricity-22) () const<br>_Get the mean eccentricity._  |
|  Angle & | [**get\_inclination**](#function-get_inclination-12) () <br>_Get the mean inclination._  |
|  const Angle & | [**get\_inclination**](#function-get_inclination-22) () const<br>_Get the mean inclination._  |
|  Angle & | [**get\_mean\_anomaly**](#function-get_mean_anomaly-12) () <br>_Get the mean anomaly._  |
|  const Angle & | [**get\_mean\_anomaly**](#function-get_mean_anomaly-22) () const<br>_Get the mean anomaly._  |
|  Angle & | [**get\_right\_ascension**](#function-get_right_ascension-12) () <br>_Get the mean right ascension of the ascending node._  |
|  const Angle & | [**get\_right\_ascension**](#function-get_right_ascension-22) () const<br>_Get the mean right ascension of the ascending node._  |
|  [**MeanKeplerianPartial**](classastrea_1_1astro_1_1MeanKeplerianPartial.md)&lt; \_frame\_, \_theory\_ &gt; | [**get\_secular\_rates**](#function-get_secular_rates) (const GravParam & mu) const<br>_Get the secular rates of the mean elements._  |
|  Distance & | [**get\_semimajor**](#function-get_semimajor-12) () <br>_Get the mean semimajor axis._  |
|  const Distance & | [**get\_semimajor**](#function-get_semimajor-22) () const<br>_Get the mean semimajor axis._  |
|   | [**~MeanKeplerian**](#function-meankeplerian) () = default<br>_Default destructor for_ [_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _._ |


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


Mean elements are the osculating elements with the short-period (and optionally long-period) perturbations averaged out by an analytical theory. They are only meaningful relative to that theory, so the theory is part of the type: mean elements from different theories, or mean and osculating elements, cannot be mixed in arithmetic.


The elements are the semimajor axis, eccentricity, inclination, right ascension of the ascending node, argument of perigee, and mean anomaly. Convert from osculating elements with `MeanKeplerian < frame , theory >(keplerian, mu)` and back with `Keplerian < frame >(mean, mu)`. Conversions are available for theories where `has_osculating_conversion(theory)` is true; the central body's J2 and equatorial radius are taken from the origin of the frame, so the frame must be inertial and body-centered with the body's equator as its reference plane.




**Template parameters:**


* `_frame_` The reference frame of the mean elements. 
* `_theory_` The mean element theory the elements were created with. 




    
## Public Functions Documentation




### function MeanKeplerian [1/9]

_Default constructor for_ [_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _._
```C++
astrea::astro::MeanKeplerian::MeanKeplerian () = default
```




<hr>



### function MeanKeplerian [2/9]

_Constructs a_ [_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _object from another_[_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _object._
```C++
inline astrea::astro::MeanKeplerian::MeanKeplerian (
    const MeanKeplerian & other,
    const GravParam & mu
) 
```





**Parameters:**


* `other` The mean elements to copy. 
* `mu` Unused. Present for uniformity with the other element set conversions. 




        

<hr>



### function MeanKeplerian [3/9]

_Constructs_ [_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _elements from_[_**MeanEquinoctial**_](classastrea_1_1astro_1_1MeanEquinoctial.md) _elements of the same theory._
```C++
astrea::astro::MeanKeplerian::MeanKeplerian (
    const MeanEquinoctial < _frame_, _theory_ > & elements,
    const GravParam & mu
) 
```



This is a purely algebraic change of element set; no osculating conversion is involved. Include [**MeanEquinoctial.hpp**](MeanEquinoctial_8hpp.md) to use.




**Parameters:**


* `elements` The mean equinoctial elements to convert. 
* `mu` Unused. Present for uniformity with the other element set conversions. 




        

<hr>



### function MeanKeplerian [4/9]

_Constructs_ [_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _elements from_[_**MeanMotionKeplerian**_](classastrea_1_1astro_1_1MeanMotionKeplerian.md) _elements of the same theory._
```C++
astrea::astro::MeanKeplerian::MeanKeplerian (
    const MeanMotionKeplerian < _frame_, _theory_ > & elements,
    const GravParam & mu
) 
```



Available for theories where `has_mean_motion_convention(theory)` is true. Include [**MeanMotionKeplerian.hpp**](MeanMotionKeplerian_8hpp.md) to use.




**Parameters:**


* `elements` The mean elements to convert. 
* `mu` The gravitational parameter of the central body. 




        

<hr>



### function MeanKeplerian [5/9]

_Constructs_ [_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _elements from_[_**MeanNonsingular**_](classastrea_1_1astro_1_1MeanNonsingular.md) _elements of the same theory._
```C++
astrea::astro::MeanKeplerian::MeanKeplerian (
    const MeanNonsingular < _frame_, _theory_ > & elements,
    const GravParam & mu
) 
```



Include [**MeanNonsingular.hpp**](MeanNonsingular_8hpp.md) to use.




**Parameters:**


* `elements` The mean elements to convert. 
* `mu` Unused. Present for uniformity with the other element set conversions. 




        

<hr>



### function MeanKeplerian [6/9]

_Constructs_ [_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _elements from_[_**MeanDsstEquinoctial**_](classastrea_1_1astro_1_1MeanDsstEquinoctial.md) _elements of the same theory._
```C++
astrea::astro::MeanKeplerian::MeanKeplerian (
    const MeanDsstEquinoctial < _frame_, _theory_ > & elements,
    const GravParam & mu
) 
```



Include [**MeanDsstEquinoctial.hpp**](MeanDsstEquinoctial_8hpp.md) to use.




**Parameters:**


* `elements` The mean elements to convert. 
* `mu` Unused. Present for uniformity with the other element set conversions. 




        

<hr>



### function MeanKeplerian [7/9]

_Constructs_ [_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _elements from_[_**MeanDelaunay**_](classastrea_1_1astro_1_1MeanDelaunay.md) _elements of the same theory._
```C++
astrea::astro::MeanKeplerian::MeanKeplerian (
    const MeanDelaunay < _frame_, _theory_ > & elements,
    const GravParam & mu
) 
```



Include [**MeanDelaunay.hpp**](MeanDelaunay_8hpp.md) to use.




**Parameters:**


* `elements` The mean elements to convert. 
* `mu` The gravitational parameter of the central body. 




        

<hr>



### function MeanKeplerian [8/9]

_Constructs_ [_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _elements from_[_**MeanPoincare**_](classastrea_1_1astro_1_1MeanPoincare.md) _elements of the same theory._
```C++
astrea::astro::MeanKeplerian::MeanKeplerian (
    const MeanPoincare < _frame_, _theory_ > & elements,
    const GravParam & mu
) 
```



Include [**MeanPoincare.hpp**](MeanPoincare_8hpp.md) to use.




**Parameters:**


* `elements` The mean elements to convert. 
* `mu` The gravitational parameter of the central body. 




        

<hr>



### function MeanKeplerian [9/9]

_Constructs mean elements from osculating_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _elements._
```C++
astrea::astro::MeanKeplerian::MeanKeplerian (
    const Keplerian < _frame_ > & osculating,
    const GravParam & mu
) 
```





**Parameters:**


* `osculating` The osculating elements to convert. 
* `mu` Unused by the current theories. Present for uniformity with the other element set conversions. 



**Exception:**


* `std::domain_error` If the elements are outside the validity of the theory (e.g. critical inclination). 




        

<hr>



### function get\_argument\_of\_perigee [1/2]

_Get the mean argument of perigee._ 
```C++
inline Angle & astrea::astro::MeanKeplerian::get_argument_of_perigee () 
```




<hr>



### function get\_argument\_of\_perigee [2/2]

_Get the mean argument of perigee._ 
```C++
inline const Angle & astrea::astro::MeanKeplerian::get_argument_of_perigee () const
```




<hr>



### function get\_eccentricity [1/2]

_Get the mean eccentricity._ 
```C++
inline Unitless & astrea::astro::MeanKeplerian::get_eccentricity () 
```




<hr>



### function get\_eccentricity [2/2]

_Get the mean eccentricity._ 
```C++
inline const Unitless & astrea::astro::MeanKeplerian::get_eccentricity () const
```




<hr>



### function get\_inclination [1/2]

_Get the mean inclination._ 
```C++
inline Angle & astrea::astro::MeanKeplerian::get_inclination () 
```




<hr>



### function get\_inclination [2/2]

_Get the mean inclination._ 
```C++
inline const Angle & astrea::astro::MeanKeplerian::get_inclination () const
```




<hr>



### function get\_mean\_anomaly [1/2]

_Get the mean anomaly._ 
```C++
inline Angle & astrea::astro::MeanKeplerian::get_mean_anomaly () 
```




<hr>



### function get\_mean\_anomaly [2/2]

_Get the mean anomaly._ 
```C++
inline const Angle & astrea::astro::MeanKeplerian::get_mean_anomaly () const
```




<hr>



### function get\_right\_ascension [1/2]

_Get the mean right ascension of the ascending node._ 
```C++
inline Angle & astrea::astro::MeanKeplerian::get_right_ascension () 
```




<hr>



### function get\_right\_ascension [2/2]

_Get the mean right ascension of the ascending node._ 
```C++
inline const Angle & astrea::astro::MeanKeplerian::get_right_ascension () const
```




<hr>



### function get\_secular\_rates 

_Get the secular rates of the mean elements._ 
```C++
MeanKeplerianPartial < _frame_, _theory_ > astrea::astro::MeanKeplerian::get_secular_rates (
    const GravParam & mu
) const
```



First order in J2: the semimajor axis, eccentricity and inclination are constant on average, while the right ascension, argument of perigee and mean anomaly drift at the classical J2 nodal, apsidal and mean motion rates. Available for theories where `has_secular_rates(theory)` is true.




**Parameters:**


* `mu` The gravitational parameter of the central body. 



**Returns:**

The secular rates of the mean elements. 





        

<hr>



### function get\_semimajor [1/2]

_Get the mean semimajor axis._ 
```C++
inline Distance & astrea::astro::MeanKeplerian::get_semimajor () 
```




<hr>



### function get\_semimajor [2/2]

_Get the mean semimajor axis._ 
```C++
inline const Distance & astrea::astro::MeanKeplerian::get_semimajor () const
```




<hr>



### function ~MeanKeplerian 

_Default destructor for_ [_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _._
```C++
astrea::astro::MeanKeplerian::~MeanKeplerian () = default
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/mean_elements/MeanKeplerian.hpp`

