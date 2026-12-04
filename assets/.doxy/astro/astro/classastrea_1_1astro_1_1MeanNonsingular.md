

# Class astrea::astro::MeanNonsingular

**template &lt;IsFrame auto \_frame\_, [**MeanElementTheory**](namespaceastrea_1_1astro.md#enum-meanelementtheory) \_theory\_&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**MeanNonsingular**](classastrea_1_1astro_1_1MeanNonsingular.md)



_The_ [_**MeanNonsingular**_](classastrea_1_1astro_1_1MeanNonsingular.md) _class represents mean nonsingular orbital elements._[More...](#detailed-description)

* `#include <MeanNonsingular.hpp>`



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
|   | [**MeanNonsingular**](#function-meannonsingular-13) () = default<br>_Default constructor for_ [_**MeanNonsingular**_](classastrea_1_1astro_1_1MeanNonsingular.md) _._ |
|   | [**MeanNonsingular**](#function-meannonsingular-23) (const MeanNonsingular & other, const GravParam & mu) <br>_Constructs a_ [_**MeanNonsingular**_](classastrea_1_1astro_1_1MeanNonsingular.md) _object from another_[_**MeanNonsingular**_](classastrea_1_1astro_1_1MeanNonsingular.md) _object._ |
|   | [**MeanNonsingular**](#function-meannonsingular-33) (const [**MeanKeplerian**](classastrea_1_1astro_1_1MeanKeplerian.md)&lt; \_frame\_, \_theory\_ &gt; & elements, const GravParam & mu) <br>_Constructs_ [_**MeanNonsingular**_](classastrea_1_1astro_1_1MeanNonsingular.md) _elements from_[_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _elements of the same theory._ |
|  Angle & | [**get\_argument\_of\_latitude**](#function-get_argument_of_latitude-12) () <br>_Get the mean argument of latitude (ω + M)._  |
|  const Angle & | [**get\_argument\_of\_latitude**](#function-get_argument_of_latitude-22) () const<br>_Get the mean argument of latitude (ω + M)._  |
|  Angle & | [**get\_inclination**](#function-get_inclination-12) () <br>_Get the mean inclination._  |
|  const Angle & | [**get\_inclination**](#function-get_inclination-22) () const<br>_Get the mean inclination._  |
|  Unitless & | [**get\_q1**](#function-get_q1-12) () <br>_Get q1 (e cos(ω))._  |
|  const Unitless & | [**get\_q1**](#function-get_q1-22) () const<br>_Get q1 (e cos(ω))._  |
|  Unitless & | [**get\_q2**](#function-get_q2-12) () <br>_Get q2 (e sin(ω))._  |
|  const Unitless & | [**get\_q2**](#function-get_q2-22) () const<br>_Get q2 (e sin(ω))._  |
|  Angle & | [**get\_right\_ascension**](#function-get_right_ascension-12) () <br>_Get the mean right ascension of the ascending node._  |
|  const Angle & | [**get\_right\_ascension**](#function-get_right_ascension-22) () const<br>_Get the mean right ascension of the ascending node._  |
|  Distance & | [**get\_semimajor**](#function-get_semimajor-12) () <br>_Get the mean semimajor axis._  |
|  const Distance & | [**get\_semimajor**](#function-get_semimajor-22) () const<br>_Get the mean semimajor axis._  |
|   | [**~MeanNonsingular**](#function-meannonsingular) () = default<br>_Default destructor for_ [_**MeanNonsingular**_](classastrea_1_1astro_1_1MeanNonsingular.md) _._ |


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


The set (a, θ, i, q1, q2, Ω) of Alfriend, Vadali, Gurfil, How and Breger, where θ = ω + M is the mean argument of latitude and (q1, q2) = e (cos ω, sin ω). It is regular for circular orbits, and is the set most commonly used for the differential mean elements of relative motion and formation flying. It is still singular for equatorial orbits.


Conversion to and from [**MeanKeplerian**](classastrea_1_1astro_1_1MeanKeplerian.md) of the same theory is purely algebraic.




**Template parameters:**


* `_frame_` The reference frame of the mean elements. 
* `_theory_` The mean element theory the elements were created with. 




    
## Public Functions Documentation




### function MeanNonsingular [1/3]

_Default constructor for_ [_**MeanNonsingular**_](classastrea_1_1astro_1_1MeanNonsingular.md) _._
```C++
astrea::astro::MeanNonsingular::MeanNonsingular () = default
```




<hr>



### function MeanNonsingular [2/3]

_Constructs a_ [_**MeanNonsingular**_](classastrea_1_1astro_1_1MeanNonsingular.md) _object from another_[_**MeanNonsingular**_](classastrea_1_1astro_1_1MeanNonsingular.md) _object._
```C++
inline astrea::astro::MeanNonsingular::MeanNonsingular (
    const MeanNonsingular & other,
    const GravParam & mu
) 
```





**Parameters:**


* `other` The mean elements to copy. 
* `mu` Unused. Present for uniformity with the other element set conversions. 




        

<hr>



### function MeanNonsingular [3/3]

_Constructs_ [_**MeanNonsingular**_](classastrea_1_1astro_1_1MeanNonsingular.md) _elements from_[_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _elements of the same theory._
```C++
astrea::astro::MeanNonsingular::MeanNonsingular (
    const MeanKeplerian < _frame_, _theory_ > & elements,
    const GravParam & mu
) 
```





**Parameters:**


* `elements` The mean [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) elements to convert. 
* `mu` Unused. Present for uniformity with the other element set conversions. 




        

<hr>



### function get\_argument\_of\_latitude [1/2]

_Get the mean argument of latitude (ω + M)._ 
```C++
inline Angle & astrea::astro::MeanNonsingular::get_argument_of_latitude () 
```




<hr>



### function get\_argument\_of\_latitude [2/2]

_Get the mean argument of latitude (ω + M)._ 
```C++
inline const Angle & astrea::astro::MeanNonsingular::get_argument_of_latitude () const
```




<hr>



### function get\_inclination [1/2]

_Get the mean inclination._ 
```C++
inline Angle & astrea::astro::MeanNonsingular::get_inclination () 
```




<hr>



### function get\_inclination [2/2]

_Get the mean inclination._ 
```C++
inline const Angle & astrea::astro::MeanNonsingular::get_inclination () const
```




<hr>



### function get\_q1 [1/2]

_Get q1 (e cos(ω))._ 
```C++
inline Unitless & astrea::astro::MeanNonsingular::get_q1 () 
```




<hr>



### function get\_q1 [2/2]

_Get q1 (e cos(ω))._ 
```C++
inline const Unitless & astrea::astro::MeanNonsingular::get_q1 () const
```




<hr>



### function get\_q2 [1/2]

_Get q2 (e sin(ω))._ 
```C++
inline Unitless & astrea::astro::MeanNonsingular::get_q2 () 
```




<hr>



### function get\_q2 [2/2]

_Get q2 (e sin(ω))._ 
```C++
inline const Unitless & astrea::astro::MeanNonsingular::get_q2 () const
```




<hr>



### function get\_right\_ascension [1/2]

_Get the mean right ascension of the ascending node._ 
```C++
inline Angle & astrea::astro::MeanNonsingular::get_right_ascension () 
```




<hr>



### function get\_right\_ascension [2/2]

_Get the mean right ascension of the ascending node._ 
```C++
inline const Angle & astrea::astro::MeanNonsingular::get_right_ascension () const
```




<hr>



### function get\_semimajor [1/2]

_Get the mean semimajor axis._ 
```C++
inline Distance & astrea::astro::MeanNonsingular::get_semimajor () 
```




<hr>



### function get\_semimajor [2/2]

_Get the mean semimajor axis._ 
```C++
inline const Distance & astrea::astro::MeanNonsingular::get_semimajor () const
```




<hr>



### function ~MeanNonsingular 

_Default destructor for_ [_**MeanNonsingular**_](classastrea_1_1astro_1_1MeanNonsingular.md) _._
```C++
astrea::astro::MeanNonsingular::~MeanNonsingular () = default
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/mean_elements/MeanNonsingular.hpp`

