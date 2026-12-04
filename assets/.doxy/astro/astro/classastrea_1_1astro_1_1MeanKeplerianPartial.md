

# Class astrea::astro::MeanKeplerianPartial

**template &lt;IsFrame auto \_frame\_, [**MeanElementTheory**](namespaceastrea_1_1astro.md#enum-meanelementtheory) \_theory\_&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**MeanKeplerianPartial**](classastrea_1_1astro_1_1MeanKeplerianPartial.md)



_Class representing the rates of a_ [_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _element set._[More...](#detailed-description)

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
|   | [**MeanKeplerianPartial**](#function-meankeplerianpartial) () = default<br>_Default constructor for_ [_**MeanKeplerianPartial**_](classastrea_1_1astro_1_1MeanKeplerianPartial.md) _. Initializes the rates to zero._ |
|  const AngularVelocity & | [**get\_argument\_of\_perigee\_rate**](#function-get_argument_of_perigee_rate) () const<br>_Get the rate of the mean argument of perigee._  |
|  const UnitlessPerTime & | [**get\_eccentricity\_rate**](#function-get_eccentricity_rate) () const<br>_Get the rate of the mean eccentricity._  |
|  const AngularVelocity & | [**get\_inclination\_rate**](#function-get_inclination_rate) () const<br>_Get the rate of the mean inclination._  |
|  const AngularVelocity & | [**get\_mean\_anomaly\_rate**](#function-get_mean_anomaly_rate) () const<br>_Get the rate of the mean anomaly._  |
|  const AngularVelocity & | [**get\_right\_ascension\_rate**](#function-get_right_ascension_rate) () const<br>_Get the rate of the mean right ascension of the ascending node._  |
|  const Velocity & | [**get\_semimajor\_rate**](#function-get_semimajor_rate) () const<br>_Get the rate of the mean semimajor axis._  |
|  [**MeanKeplerian**](classastrea_1_1astro_1_1MeanKeplerian.md)&lt; \_frame\_, \_theory\_ &gt; | [**operator\***](#function-operator) (const Time & time) const<br>_Integrates the rates over a time._  |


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


Multiplying by a time gives the change in the mean elements over that time, so the mean elements at a later time are `elements + rates * dt`.




**Template parameters:**


* `_frame_` The reference frame of the mean elements. 
* `_theory_` The mean element theory the rates were created with. 




    
## Public Functions Documentation




### function MeanKeplerianPartial 

_Default constructor for_ [_**MeanKeplerianPartial**_](classastrea_1_1astro_1_1MeanKeplerianPartial.md) _. Initializes the rates to zero._
```C++
astrea::astro::MeanKeplerianPartial::MeanKeplerianPartial () = default
```




<hr>



### function get\_argument\_of\_perigee\_rate 

_Get the rate of the mean argument of perigee._ 
```C++
inline const AngularVelocity & astrea::astro::MeanKeplerianPartial::get_argument_of_perigee_rate () const
```




<hr>



### function get\_eccentricity\_rate 

_Get the rate of the mean eccentricity._ 
```C++
inline const UnitlessPerTime & astrea::astro::MeanKeplerianPartial::get_eccentricity_rate () const
```




<hr>



### function get\_inclination\_rate 

_Get the rate of the mean inclination._ 
```C++
inline const AngularVelocity & astrea::astro::MeanKeplerianPartial::get_inclination_rate () const
```




<hr>



### function get\_mean\_anomaly\_rate 

_Get the rate of the mean anomaly._ 
```C++
inline const AngularVelocity & astrea::astro::MeanKeplerianPartial::get_mean_anomaly_rate () const
```




<hr>



### function get\_right\_ascension\_rate 

_Get the rate of the mean right ascension of the ascending node._ 
```C++
inline const AngularVelocity & astrea::astro::MeanKeplerianPartial::get_right_ascension_rate () const
```




<hr>



### function get\_semimajor\_rate 

_Get the rate of the mean semimajor axis._ 
```C++
inline const Velocity & astrea::astro::MeanKeplerianPartial::get_semimajor_rate () const
```




<hr>



### function operator\* 

_Integrates the rates over a time._ 
```C++
inline MeanKeplerian < _frame_, _theory_ > astrea::astro::MeanKeplerianPartial::operator* (
    const Time & time
) const
```





**Parameters:**


* `time` The time to integrate over. 



**Returns:**

The change in the mean elements over the time. 





        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/mean_elements/MeanKeplerian.hpp`

