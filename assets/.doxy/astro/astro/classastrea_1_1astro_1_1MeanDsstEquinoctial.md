

# Class astrea::astro::MeanDsstEquinoctial

**template &lt;IsFrame auto \_frame\_, [**MeanElementTheory**](namespaceastrea_1_1astro.md#enum-meanelementtheory) \_theory\_&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**MeanDsstEquinoctial**](classastrea_1_1astro_1_1MeanDsstEquinoctial.md)



_The_ [_**MeanDsstEquinoctial**_](classastrea_1_1astro_1_1MeanDsstEquinoctial.md) _class represents mean equinoctial elements in the convention of the Draper Semianalytical Satellite Theory (Broucke and Cefola)._[More...](#detailed-description)

* `#include <MeanDsstEquinoctial.hpp>`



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
|   | [**MeanDsstEquinoctial**](#function-meandsstequinoctial-13) () = default<br>_Default constructor for_ [_**MeanDsstEquinoctial**_](classastrea_1_1astro_1_1MeanDsstEquinoctial.md) _._ |
|   | [**MeanDsstEquinoctial**](#function-meandsstequinoctial-23) (const MeanDsstEquinoctial & other, const GravParam & mu) <br>_Constructs a_ [_**MeanDsstEquinoctial**_](classastrea_1_1astro_1_1MeanDsstEquinoctial.md) _object from another_[_**MeanDsstEquinoctial**_](classastrea_1_1astro_1_1MeanDsstEquinoctial.md) _object._ |
|   | [**MeanDsstEquinoctial**](#function-meandsstequinoctial-33) (const [**MeanKeplerian**](classastrea_1_1astro_1_1MeanKeplerian.md)&lt; \_frame\_, \_theory\_ &gt; & elements, const GravParam & mu) <br>_Constructs_ [_**MeanDsstEquinoctial**_](classastrea_1_1astro_1_1MeanDsstEquinoctial.md) _elements from_[_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _elements of the same theory._ |
|  Unitless & | [**get\_h**](#function-get_h-12) () <br>_Get h (e sin(ω + Ω))._  |
|  const Unitless & | [**get\_h**](#function-get_h-22) () const<br>_Get h (e sin(ω + Ω))._  |
|  Unitless & | [**get\_k**](#function-get_k-12) () <br>_Get k (e cos(ω + Ω))._  |
|  const Unitless & | [**get\_k**](#function-get_k-22) () const<br>_Get k (e cos(ω + Ω))._  |
|  Angle & | [**get\_mean\_longitude**](#function-get_mean_longitude-12) () <br>_Get the mean longitude (Ω + ω + M)._  |
|  const Angle & | [**get\_mean\_longitude**](#function-get_mean_longitude-22) () const<br>_Get the mean longitude (Ω + ω + M)._  |
|  Unitless & | [**get\_p**](#function-get_p-12) () <br>_Get p (tan(i/2) sin(Ω))._  |
|  const Unitless & | [**get\_p**](#function-get_p-22) () const<br>_Get p (tan(i/2) sin(Ω))._  |
|  Unitless & | [**get\_q**](#function-get_q-12) () <br>_Get q (tan(i/2) cos(Ω))._  |
|  const Unitless & | [**get\_q**](#function-get_q-22) () const<br>_Get q (tan(i/2) cos(Ω))._  |
|  Distance & | [**get\_semimajor**](#function-get_semimajor-12) () <br>_Get the mean semimajor axis._  |
|  const Distance & | [**get\_semimajor**](#function-get_semimajor-22) () const<br>_Get the mean semimajor axis._  |
|   | [**~MeanDsstEquinoctial**](#function-meandsstequinoctial) () = default<br>_Default destructor for_ [_**MeanDsstEquinoctial**_](classastrea_1_1astro_1_1MeanDsstEquinoctial.md) _._ |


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


The set (a, h, k, p, q, λ) with h = e sin(ω + Ω), k = e cos(ω + Ω), p = tan(i/2) sin(Ω), q = tan(i/2) cos(Ω) and mean longitude λ = Ω + ω + M. This differs from [**MeanEquinoctial**](classastrea_1_1astro_1_1MeanEquinoctial.md), which follows astrea's [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md) convention: it uses the semimajor axis rather than the semilatus rectum, and its (h, k) and (p, q) are named and ordered differently from the (f, g) and (h, k) of [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md). The direct (prograde) form is used, so the set is singular at i = π.


Conversion to and from [**MeanKeplerian**](classastrea_1_1astro_1_1MeanKeplerian.md) of the same theory is purely algebraic.




**Template parameters:**


* `_frame_` The reference frame of the mean elements. 
* `_theory_` The mean element theory the elements were created with. 




    
## Public Functions Documentation




### function MeanDsstEquinoctial [1/3]

_Default constructor for_ [_**MeanDsstEquinoctial**_](classastrea_1_1astro_1_1MeanDsstEquinoctial.md) _._
```C++
astrea::astro::MeanDsstEquinoctial::MeanDsstEquinoctial () = default
```




<hr>



### function MeanDsstEquinoctial [2/3]

_Constructs a_ [_**MeanDsstEquinoctial**_](classastrea_1_1astro_1_1MeanDsstEquinoctial.md) _object from another_[_**MeanDsstEquinoctial**_](classastrea_1_1astro_1_1MeanDsstEquinoctial.md) _object._
```C++
inline astrea::astro::MeanDsstEquinoctial::MeanDsstEquinoctial (
    const MeanDsstEquinoctial & other,
    const GravParam & mu
) 
```





**Parameters:**


* `other` The mean elements to copy. 
* `mu` Unused. Present for uniformity with the other element set conversions. 




        

<hr>



### function MeanDsstEquinoctial [3/3]

_Constructs_ [_**MeanDsstEquinoctial**_](classastrea_1_1astro_1_1MeanDsstEquinoctial.md) _elements from_[_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _elements of the same theory._
```C++
astrea::astro::MeanDsstEquinoctial::MeanDsstEquinoctial (
    const MeanKeplerian < _frame_, _theory_ > & elements,
    const GravParam & mu
) 
```





**Parameters:**


* `elements` The mean [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) elements to convert. 
* `mu` Unused. Present for uniformity with the other element set conversions. 




        

<hr>



### function get\_h [1/2]

_Get h (e sin(ω + Ω))._ 
```C++
inline Unitless & astrea::astro::MeanDsstEquinoctial::get_h () 
```




<hr>



### function get\_h [2/2]

_Get h (e sin(ω + Ω))._ 
```C++
inline const Unitless & astrea::astro::MeanDsstEquinoctial::get_h () const
```




<hr>



### function get\_k [1/2]

_Get k (e cos(ω + Ω))._ 
```C++
inline Unitless & astrea::astro::MeanDsstEquinoctial::get_k () 
```




<hr>



### function get\_k [2/2]

_Get k (e cos(ω + Ω))._ 
```C++
inline const Unitless & astrea::astro::MeanDsstEquinoctial::get_k () const
```




<hr>



### function get\_mean\_longitude [1/2]

_Get the mean longitude (Ω + ω + M)._ 
```C++
inline Angle & astrea::astro::MeanDsstEquinoctial::get_mean_longitude () 
```




<hr>



### function get\_mean\_longitude [2/2]

_Get the mean longitude (Ω + ω + M)._ 
```C++
inline const Angle & astrea::astro::MeanDsstEquinoctial::get_mean_longitude () const
```




<hr>



### function get\_p [1/2]

_Get p (tan(i/2) sin(Ω))._ 
```C++
inline Unitless & astrea::astro::MeanDsstEquinoctial::get_p () 
```




<hr>



### function get\_p [2/2]

_Get p (tan(i/2) sin(Ω))._ 
```C++
inline const Unitless & astrea::astro::MeanDsstEquinoctial::get_p () const
```




<hr>



### function get\_q [1/2]

_Get q (tan(i/2) cos(Ω))._ 
```C++
inline Unitless & astrea::astro::MeanDsstEquinoctial::get_q () 
```




<hr>



### function get\_q [2/2]

_Get q (tan(i/2) cos(Ω))._ 
```C++
inline const Unitless & astrea::astro::MeanDsstEquinoctial::get_q () const
```




<hr>



### function get\_semimajor [1/2]

_Get the mean semimajor axis._ 
```C++
inline Distance & astrea::astro::MeanDsstEquinoctial::get_semimajor () 
```




<hr>



### function get\_semimajor [2/2]

_Get the mean semimajor axis._ 
```C++
inline const Distance & astrea::astro::MeanDsstEquinoctial::get_semimajor () const
```




<hr>



### function ~MeanDsstEquinoctial 

_Default destructor for_ [_**MeanDsstEquinoctial**_](classastrea_1_1astro_1_1MeanDsstEquinoctial.md) _._
```C++
astrea::astro::MeanDsstEquinoctial::~MeanDsstEquinoctial () = default
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/mean_elements/MeanDsstEquinoctial.hpp`

