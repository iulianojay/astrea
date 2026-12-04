

# Class astrea::astro::Keplerian

**template &lt;IsFrame auto \_frame\_&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md)



_The_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _class represents the_[_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _orbital elements._[More...](#detailed-description)

* `#include <Keplerian.hpp>`



Inherits the following classes: [astrea::astro::OrbitalElementsInterface](classastrea_1_1astro_1_1OrbitalElementsInterface.md)














## Public Types

| Type | Name |
| ---: | :--- |
| typedef [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md#function-keplerian-15)&lt; F &gt; | [**Self**](#typedef-self)  <br> |


## Public Types inherited from astrea::astro::OrbitalElementsInterface

See [astrea::astro::OrbitalElementsInterface](classastrea_1_1astro_1_1OrbitalElementsInterface.md)

| Type | Name |
| ---: | :--- |
| typedef [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md)&lt; sizeof...(Elements\_T), 1, Elements\_T... &gt; | [**ArrayType**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#typedef-arraytype)  <br>_The underlying array type representing the orbital elements._  |
| typedef void | [**OrbitalElementsTag**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#typedef-orbitalelementstag)  <br>_Tag type used by_ IsOrbitalElementsImpl _concept detection._ |










## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  auto | [**frame**](#variable-frame)   = `\_frame\_`<br>_The reference frame of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _elements._ |




























## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**Keplerian**](#function-keplerian-15) () = default<br>_Default constructor for_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _._ |
|   | [**Keplerian**](#function-keplerian-25) (const Keplerian&lt; \_frame\_ &gt; & other, const GravParam & mu) <br>_Constructs a_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _object from another_[_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _object._ |
|   | [**Keplerian**](#function-keplerian-35) (const [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md)&lt; \_frame\_ &gt; & elements, const GravParam & mu) <br>_Constructs a_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _object from_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _elements._ |
|   | [**Keplerian**](#function-keplerian-45) (const [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md)&lt; \_frame\_ &gt; & elements, const GravParam & mu) <br>_Constructs a_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _object from_[_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _elements._ |
|   | [**Keplerian**](#function-keplerian-55) (const [**MeanKeplerian**](classastrea_1_1astro_1_1MeanKeplerian.md)&lt; \_frame\_, theory &gt; & mean, const GravParam & mu) <br>_Constructs osculating_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _elements from mean_[_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _elements._ |
|  Angle & | [**get\_argument\_of\_perigee**](#function-get_argument_of_perigee-12) () <br>_Get the argument of perigee of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._ |
|  const Angle & | [**get\_argument\_of\_perigee**](#function-get_argument_of_perigee-22) () const<br>_Get the argument of perigee of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._ |
|  Unitless & | [**get\_eccentricity**](#function-get_eccentricity-12) () <br>_Get the eccentricity of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._ |
|  const Unitless & | [**get\_eccentricity**](#function-get_eccentricity-22) () const<br>_Get the eccentricity of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._ |
|  Angle & | [**get\_inclination**](#function-get_inclination-12) () <br>_Get the inclination of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._ |
|  const Angle & | [**get\_inclination**](#function-get_inclination-22) () const<br>_Get the inclination of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._ |
|  Angle | [**get\_mean\_anomaly**](#function-get_mean_anomaly) () const<br>_Get the mean anomaly of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._ |
|  MeanMotion | [**get\_mean\_motion**](#function-get_mean_motion) (const GravParam & mu) const<br>_Get the mean motion of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._ |
|  Time | [**get\_orbital\_period**](#function-get_orbital_period) (const GravParam & mu) const<br>_Get the orbital period of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._ |
|  Angle & | [**get\_right\_ascension**](#function-get_right_ascension-12) () <br>_Get the right ascension of the ascending node of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._ |
|  const Angle & | [**get\_right\_ascension**](#function-get_right_ascension-22) () const<br>_Get the right ascension of the ascending node of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._ |
|  Distance & | [**get\_semimajor**](#function-get_semimajor-12) () <br>_Get the semimajor axis of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._ |
|  const Distance & | [**get\_semimajor**](#function-get_semimajor-22) () const<br>_Get the semimajor axis of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._ |
|  SpecificAngularMomentum | [**get\_specific\_angular\_momentum**](#function-get_specific_angular_momentum) (const GravParam & mu) const<br>_Get the specific angular momentum of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._ |
|  Angle & | [**get\_true\_anomaly**](#function-get_true_anomaly-12) () <br>_Get the true anomaly of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._ |
|  const Angle & | [**get\_true\_anomaly**](#function-get_true_anomaly-22) () const<br>_Get the true anomaly of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._ |
|  [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md#function-keplerian-15)&lt; target\_frame &gt; | [**in\_frame**](#function-in_frame) (const [**Date**](classastrea_1_1astro_1_1Date.md) & epoch, const GravParam & mu) const<br>_Converts this_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state to an equivalent_[_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state in a different frame._ |
|  [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md#function-keplerian-15) | [**interpolate**](#function-interpolate) (const Time & thisTime, const Time & otherTime, const [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md#function-keplerian-15) & other, const Time & targetTime) const<br>_Interpolates between two_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vectors._ |
|  [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md#function-keplerian-15)&lt; \_frame\_ &gt; & | [**operator=**](#function-operator) (const [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md#function-keplerian-15)&lt; \_frame\_ &gt; & other) <br>_Copy assignment operator for the Derived\_T._  |
|  [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md#function-keplerian-15)&lt; \_frame\_ &gt; & | [**operator=**](#function-operator_1) ([**Keplerian**](classastrea_1_1astro_1_1Keplerian.md#function-keplerian-15)&lt; \_frame\_ &gt; && other) noexcept<br>_Move assignment operator for the Derived\_T._  |
|  [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md#function-keplerian-15)&lt; \_frame\_ &gt; & | [**operator=**](#function-operator_2) (const Derived\_U & other) <br>_Copy assignment operator for compatible Derived\_Ts._  |
|  [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md#function-keplerian-15)&lt; \_frame\_ &gt; & | [**operator=**](#function-operator_3) (Derived\_U && other) noexcept<br>_Move assignment operator for compatible Derived\_Ts._  |
|  void | [**set\_argument\_of\_perigee**](#function-set_argument_of_perigee) (const Angle & argPerigee) <br>_Get the argument of perigee of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._ |
|  void | [**set\_eccentricity**](#function-set_eccentricity) (const Unitless & eccentricity) <br>_Set the eccentricity of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._ |
|  void | [**set\_inclination**](#function-set_inclination) (const Angle & inclination) <br>_Set the inclination of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._ |
|  void | [**set\_right\_ascension**](#function-set_right_ascension) (const Angle & rightAscension) <br>_Set the right ascension of the ascending node of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._ |
|  void | [**set\_semimajor**](#function-set_semimajor) (const Distance & semimajor) <br>_Set the semimajor axis of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._ |
|  void | [**set\_true\_anomaly**](#function-set_true_anomaly) (const Angle & trueAnomaly) <br>_Get the true anomaly of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._ |
|   | [**~Keplerian**](#function-keplerian) () = default<br>_Destructor for_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _._ |


## Public Functions inherited from astrea::astro::OrbitalElementsInterface

See [astrea::astro::OrbitalElementsInterface](classastrea_1_1astro_1_1OrbitalElementsInterface.md)

| Type | Name |
| ---: | :--- |
|  constexpr | [**OrbitalElementsInterface**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-orbitalelementsinterface-14) () = default<br>_Default constructor for_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _._ |
|  constexpr | [**OrbitalElementsInterface**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-orbitalelementsinterface-24) (const Elements\_T &... elements) <br>_Constructor for_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _with specified elements._ |
|  constexpr | [**OrbitalElementsInterface**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-orbitalelementsinterface-34) (const [**ArrayType**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#typedef-arraytype) & elements) <br>_Constructor for_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _with an existing array of elements._ |
|  constexpr | [**OrbitalElementsInterface**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-orbitalelementsinterface-44) ([**ArrayType**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#typedef-arraytype) && elements) <br>_Constructor for_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _by moving an existing array of elements._ |
|  auto | [**dot**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-dot) (const Derived\_U & other) const<br>_Dot product between compatible Derived\_Ts._  |
|  auto | [**force\_to\_double\_vector**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-force_to_double_vector) () const<br>_Flatten the Derived\_T to a 1D vector of doubles._  |
|  auto | [**force\_to\_element\_array**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-force_to_element_array) () const<br>_Convert the Derived\_T to a raw_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |
|  [**ArrayType::TupleType**](structastrea_1_1astro_1_1ElementMatrix.md#typedef-tupletype) | [**force\_to\_tuple**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-force_to_tuple) () const<br>_Convert the Derived\_T to a raw tuple._  |
|  auto & | [**get**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-get-12) () <br>_Access an element of the array by its flat index._  |
|  const auto & | [**get**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-get-22) () const<br>_Access an element of the array by its flat index (const version)._  |
|  Derived\_T | [**interpolate**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-interpolate) (const Time & thisTime, const Time & otherTime, const Derived\_T & other, const Time & targetTime) const<br>_Interpolates between two_ [_**OrbitalElementsInterface**_](classastrea_1_1astro_1_1OrbitalElementsInterface.md) _states at a given time._ |
|  Derived\_T | [**operator\***](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator) (const T & scalar) const<br>_Inequality comparison between equivalent Derived\_Ts._  |
|  auto | [**operator\***](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator_1) (const T & scalar) const<br> |
|  Derived\_T & | [**operator\*=**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator_2) (const T & scalar) <br>_Multiplication assignment by a scalar._  |
|  Derived\_T | [**operator+**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator_3) (const Derived\_U & other) const<br>_Addition between equivalent Derived\_Ts._  |
|  Derived\_T & | [**operator+=**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator_4) (const Derived\_U & other) <br>_Addition assignment between equivalent Derived\_Ts._  |
|  Derived\_T | [**operator-**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator-) () const<br>_Unary negation of the Derived\_T._  |
|  Derived\_T | [**operator-**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator-_1) (const Derived\_U & other) const<br>_Subtraction between equivalent Derived\_Ts._  |
|  Derived\_T & | [**operator-=**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator-_2) (const Derived\_U & other) <br>_Subtraction assignment between equivalent Derived\_Ts._  |
|  Derived\_T | [**operator/**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator_5) (const T & scalar) const<br>_Division by a scalar._  |
|  auto | [**operator/**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator_6) (const T & scalar) const<br> |
|  Derived\_T & | [**operator/=**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator_7) (const T & scalar) <br>_Division assignment by a scalar._  |
|  Derived\_T & | [**operator=**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator_8) (const Derived\_T & other) <br>_Copy assignment operator for the Derived\_T._  |
|  Derived\_T & | [**operator=**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator_9) (Derived\_T && other) noexcept<br>_Move assignment operator for the Derived\_T._  |
|  Derived\_T & | [**operator=**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator_10) (const Derived\_U & other) <br>_Copy assignment operator for compatible Derived\_Ts._  |
|  Derived\_T & | [**operator=**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-operator_11) (Derived\_U && other) noexcept<br>_Move assignment operator for compatible Derived\_Ts._  |
|  auto | [**transpose**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-transpose) () const<br>_Transpose of the Derived\_T._  |
| virtual constexpr | [**~OrbitalElementsInterface**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-orbitalelementsinterface) () = default<br>_Virtual destructor for_ [_**OrbitalElements**_](classastrea_1_1astro_1_1OrbitalElements.md) _._ |




## Public Static Functions inherited from astrea::astro::OrbitalElementsInterface

See [astrea::astro::OrbitalElementsInterface](classastrea_1_1astro_1_1OrbitalElementsInterface.md)

| Type | Name |
| ---: | :--- |
|  Derived\_T | [**from\_double\_vector**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#function-from_double_vector) (const std::vector&lt; double &gt; & vec) <br>_Create a Derived\_T from a std::vector of doubles._  |












## Protected Attributes inherited from astrea::astro::OrbitalElementsInterface

See [astrea::astro::OrbitalElementsInterface](classastrea_1_1astro_1_1OrbitalElementsInterface.md)

| Type | Name |
| ---: | :--- |
|  [**ArrayType**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#typedef-arraytype) | [**\_elements**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#variable-_elements)  <br>_The underlying Derived\_T representing the orbital elements._  |






































## Detailed Description


The [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) elements are a set of six parameters that describe the orbit of a celestial body. They include the semimajor axis, eccentricity, inclination, right ascension of the ascending node, argument of perigee, and true anomaly. 


    
## Public Types Documentation




### typedef Self 

```C++
using astrea::astro::Keplerian< _frame_ >::Self =  Keplerian<F>;
```




<hr>
## Public Static Attributes Documentation




### variable frame 

_The reference frame of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _elements._
```C++
auto astrea::astro::Keplerian< _frame_ >::frame;
```




<hr>
## Public Functions Documentation




### function Keplerian [1/5]

_Default constructor for_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _._
```C++
astrea::astro::Keplerian::Keplerian () = default
```




<hr>



### function Keplerian [2/5]

_Constructs a_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _object from another_[_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _object._
```C++
inline astrea::astro::Keplerian::Keplerian (
    const Keplerian< _frame_ > & other,
    const GravParam & mu
) 
```





**Parameters:**


* `elements` The [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) elements to copy. 
* `sys` The astrodynamics system context for conversion. 




        

<hr>



### function Keplerian [3/5]

_Constructs a_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _object from_[_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _elements._
```C++
astrea::astro::Keplerian::Keplerian (
    const Cartesian < _frame_ > & elements,
    const GravParam & mu
) 
```





**Parameters:**


* `elements` The [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) elements to convert. 
* `sys` The astrodynamics system context for conversion. 




        

<hr>



### function Keplerian [4/5]

_Constructs a_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _object from_[_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _elements._
```C++
astrea::astro::Keplerian::Keplerian (
    const Equinoctial < _frame_ > & elements,
    const GravParam & mu
) 
```





**Parameters:**


* `elements` The [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md) elements to convert. 
* `sys` The astrodynamics system context for conversion. 




        

<hr>



### function Keplerian [5/5]

_Constructs osculating_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _elements from mean_[_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _elements._
```C++
template<MeanElementTheory theory>
astrea::astro::Keplerian::Keplerian (
    const MeanKeplerian < _frame_, theory > & mean,
    const GravParam & mu
) 
```



Available for mean element theories with an osculating conversion. Include [**MeanKeplerian.hpp**](MeanKeplerian_8hpp.md) to use.




**Template parameters:**


* `theory` The mean element theory of the mean elements. 



**Parameters:**


* `mean` The mean elements to convert. 
* `mu` Unused by the current theories. Present for uniformity with the other element set conversions. 




        

<hr>



### function get\_argument\_of\_perigee [1/2]

_Get the argument of perigee of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._
```C++
inline Angle & astrea::astro::Keplerian::get_argument_of_perigee () 
```





**Returns:**

Angle& Reference to the argument of perigee component of the [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) state vector. 





        

<hr>



### function get\_argument\_of\_perigee [2/2]

_Get the argument of perigee of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._
```C++
inline const Angle & astrea::astro::Keplerian::get_argument_of_perigee () const
```





**Returns:**

const Angle& Reference to the argument of perigee component of the [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) state vector. 





        

<hr>



### function get\_eccentricity [1/2]

_Get the eccentricity of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._
```C++
inline Unitless & astrea::astro::Keplerian::get_eccentricity () 
```





**Returns:**

Unitless& Reference to the eccentricity component of the [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) state vector. 





        

<hr>



### function get\_eccentricity [2/2]

_Get the eccentricity of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._
```C++
inline const Unitless & astrea::astro::Keplerian::get_eccentricity () const
```





**Returns:**

const Unitless& Reference to the eccentricity component of the [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) state vector. 





        

<hr>



### function get\_inclination [1/2]

_Get the inclination of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._
```C++
inline Angle & astrea::astro::Keplerian::get_inclination () 
```





**Returns:**

Angle& Reference to the inclination component of the [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) state vector. 





        

<hr>



### function get\_inclination [2/2]

_Get the inclination of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._
```C++
inline const Angle & astrea::astro::Keplerian::get_inclination () const
```





**Returns:**

const Angle& Reference to the inclination component of the [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) state vector. 





        

<hr>



### function get\_mean\_anomaly 

_Get the mean anomaly of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._
```C++
Angle astrea::astro::Keplerian::get_mean_anomaly () const
```





**Returns:**

Angle Mean anomaly of the [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) state vector. 





        

<hr>



### function get\_mean\_motion 

_Get the mean motion of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._
```C++
MeanMotion astrea::astro::Keplerian::get_mean_motion (
    const GravParam & mu
) const
```





**Parameters:**


* `mu` Gravitational parameter of the central body 



**Returns:**

MeanMotion Mean motion of the [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) state vector. 





        

<hr>



### function get\_orbital\_period 

_Get the orbital period of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._
```C++
Time astrea::astro::Keplerian::get_orbital_period (
    const GravParam & mu
) const
```





**Parameters:**


* `mu` Gravitational parameter of the central body 



**Returns:**

Time Orbital period of the [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) state vector. 





        

<hr>



### function get\_right\_ascension [1/2]

_Get the right ascension of the ascending node of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._
```C++
inline Angle & astrea::astro::Keplerian::get_right_ascension () 
```





**Returns:**

Angle& Reference to the right ascension component of the [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) state vector. 





        

<hr>



### function get\_right\_ascension [2/2]

_Get the right ascension of the ascending node of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._
```C++
inline const Angle & astrea::astro::Keplerian::get_right_ascension () const
```





**Returns:**

const Angle& Reference to the right ascension component of the [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) state vector. 





        

<hr>



### function get\_semimajor [1/2]

_Get the semimajor axis of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._
```C++
inline Distance & astrea::astro::Keplerian::get_semimajor () 
```





**Returns:**

Distance& Reference to the semimajor axis component of the [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) state vector. 





        

<hr>



### function get\_semimajor [2/2]

_Get the semimajor axis of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._
```C++
inline const Distance & astrea::astro::Keplerian::get_semimajor () const
```





**Returns:**

const Distance& Reference to the semimajor axis component of the [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) state vector. 





        

<hr>



### function get\_specific\_angular\_momentum 

_Get the specific angular momentum of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._
```C++
SpecificAngularMomentum astrea::astro::Keplerian::get_specific_angular_momentum (
    const GravParam & mu
) const
```





**Parameters:**


* `mu` Gravitational parameter of the central body 



**Returns:**

SpecificAngularMomentum Specific angular momentum of the [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) state vector. 





        

<hr>



### function get\_true\_anomaly [1/2]

_Get the true anomaly of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._
```C++
inline Angle & astrea::astro::Keplerian::get_true_anomaly () 
```





**Returns:**

Angle& Reference to the true anomaly component of the [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) state vector. 





        

<hr>



### function get\_true\_anomaly [2/2]

_Get the true anomaly of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._
```C++
inline const Angle & astrea::astro::Keplerian::get_true_anomaly () const
```





**Returns:**

const Angle& Reference to the true anomaly component of the [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) state vector. 





        

<hr>



### function in\_frame 

_Converts this_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state to an equivalent_[_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state in a different frame._
```C++
template<IsFrame auto target_frame>
inline Keplerian < target_frame > astrea::astro::Keplerian::in_frame (
    const Date & epoch,
    const GravParam & mu
) const
```



Translates first to [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) elements in the current frame, then transforms to [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) elements in the target frame, and finally converts to [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) elements in the target frame.




**Template parameters:**


* `target_frame` The target frame. 



**Parameters:**


* `epoch` The epoch at which to evaluate the frame transformation. 
* `mu` The gravitational parameter of the central body. 



**Returns:**

Keplerian&lt;target\_frame&gt; This state expressed in the target frame. 





        

<hr>



### function interpolate 

_Interpolates between two_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vectors._
```C++
Keplerian astrea::astro::Keplerian::interpolate (
    const Time & thisTime,
    const Time & otherTime,
    const Keplerian & other,
    const Time & targetTime
) const
```



This method performs linear interpolation between two [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) state vectors at a specified target time.




**Parameters:**


* `thisTime` The time of the first [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) state vector. 
* `otherTime` The time of the second [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) state vector. 
* `other` The second [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) state vector to interpolate with. 
* `targetTime` The target time for interpolation. 



**Returns:**

[**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) Interpolated [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) state vector at the target time. 





        

<hr>



### function operator= 

_Copy assignment operator for the Derived\_T._ 
```C++
inline Keplerian < _frame_ > & astrea::astro::Keplerian::operator= (
    const Keplerian < _frame_ > & other
) 
```





**Parameters:**


* `other` The Derived\_T to copy from. 



**Returns:**

A reference to the assigned Derived\_T. 





        

<hr>



### function operator= 

_Move assignment operator for the Derived\_T._ 
```C++
inline Keplerian < _frame_ > & astrea::astro::Keplerian::operator= (
    Keplerian < _frame_ > && other
) noexcept
```





**Parameters:**


* `other` The Derived\_T to move from. 



**Returns:**

A reference to the assigned Derived\_T. 





        

<hr>



### function operator= 

_Copy assignment operator for compatible Derived\_Ts._ 
```C++
inline Keplerian < _frame_ > & astrea::astro::Keplerian::operator= (
    const Derived_U & other
) 
```





**Template parameters:**


* `elements_u` The types of the elements in the other Derived\_T. 



**Parameters:**


* `other` The Derived\_T to copy from. 



**Returns:**

A reference to the assigned Derived\_T. 





        

<hr>



### function operator= 

_Move assignment operator for compatible Derived\_Ts._ 
```C++
inline Keplerian < _frame_ > & astrea::astro::Keplerian::operator= (
    Derived_U && other
) noexcept
```





**Template parameters:**


* `elements_u` The types of the elements in the other Derived\_T. 



**Parameters:**


* `other` The Derived\_T to move from. 



**Returns:**

A reference to the assigned Derived\_T. 





        

<hr>



### function set\_argument\_of\_perigee 

_Get the argument of perigee of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._
```C++
inline void astrea::astro::Keplerian::set_argument_of_perigee (
    const Angle & argPerigee
) 
```




<hr>



### function set\_eccentricity 

_Set the eccentricity of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._
```C++
inline void astrea::astro::Keplerian::set_eccentricity (
    const Unitless & eccentricity
) 
```




<hr>



### function set\_inclination 

_Set the inclination of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._
```C++
inline void astrea::astro::Keplerian::set_inclination (
    const Angle & inclination
) 
```




<hr>



### function set\_right\_ascension 

_Set the right ascension of the ascending node of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._
```C++
inline void astrea::astro::Keplerian::set_right_ascension (
    const Angle & rightAscension
) 
```




<hr>



### function set\_semimajor 

_Set the semimajor axis of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._
```C++
inline void astrea::astro::Keplerian::set_semimajor (
    const Distance & semimajor
) 
```




<hr>



### function set\_true\_anomaly 

_Get the true anomaly of the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._
```C++
inline void astrea::astro::Keplerian::set_true_anomaly (
    const Angle & trueAnomaly
) 
```




<hr>



### function ~Keplerian 

_Destructor for_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _._
```C++
astrea::astro::Keplerian::~Keplerian () = default
```



Cleans up the [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) object. 


        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/orbital_elements/Keplerian.hpp`

