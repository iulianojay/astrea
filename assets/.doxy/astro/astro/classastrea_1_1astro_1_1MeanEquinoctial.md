

# Class astrea::astro::MeanEquinoctial

**template &lt;IsFrame auto \_frame\_, [**MeanElementTheory**](namespaceastrea_1_1astro.md#enum-meanelementtheory) \_theory\_&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**MeanEquinoctial**](classastrea_1_1astro_1_1MeanEquinoctial.md)



_The_ [_**MeanEquinoctial**_](classastrea_1_1astro_1_1MeanEquinoctial.md) _class represents mean equinoctial orbital elements._[More...](#detailed-description)

* `#include <MeanEquinoctial.hpp>`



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
|   | [**MeanEquinoctial**](#function-meanequinoctial-14) () = default<br>_Default constructor for_ [_**MeanEquinoctial**_](classastrea_1_1astro_1_1MeanEquinoctial.md) _._ |
|   | [**MeanEquinoctial**](#function-meanequinoctial-24) (const MeanEquinoctial & other, const GravParam & mu) <br>_Constructs a_ [_**MeanEquinoctial**_](classastrea_1_1astro_1_1MeanEquinoctial.md) _object from another_[_**MeanEquinoctial**_](classastrea_1_1astro_1_1MeanEquinoctial.md) _object._ |
|   | [**MeanEquinoctial**](#function-meanequinoctial-34) (const [**MeanKeplerian**](classastrea_1_1astro_1_1MeanKeplerian.md)&lt; \_frame\_, \_theory\_ &gt; & elements, const GravParam & mu) <br>_Constructs_ [_**MeanEquinoctial**_](classastrea_1_1astro_1_1MeanEquinoctial.md) _elements from_[_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _elements of the same theory._ |
|   | [**MeanEquinoctial**](#function-meanequinoctial-44) (const [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md)&lt; \_frame\_ &gt; & osculating, const GravParam & mu) <br>_Constructs mean elements from osculating_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _elements._ |
|  Unitless & | [**get\_f**](#function-get_f-12) () <br>_Get the mean f value (e cos(Ω + ω))._  |
|  const Unitless & | [**get\_f**](#function-get_f-22) () const<br>_Get the mean f value (e cos(Ω + ω))._  |
|  Unitless & | [**get\_g**](#function-get_g-12) () <br>_Get the mean g value (e sin(Ω + ω))._  |
|  const Unitless & | [**get\_g**](#function-get_g-22) () const<br>_Get the mean g value (e sin(Ω + ω))._  |
|  Unitless & | [**get\_h**](#function-get_h-12) () <br>_Get the mean h value (tan(i/2) cos(Ω))._  |
|  const Unitless & | [**get\_h**](#function-get_h-22) () const<br>_Get the mean h value (tan(i/2) cos(Ω))._  |
|  Unitless & | [**get\_k**](#function-get_k-12) () <br>_Get the mean k value (tan(i/2) sin(Ω))._  |
|  const Unitless & | [**get\_k**](#function-get_k-22) () const<br>_Get the mean k value (tan(i/2) sin(Ω))._  |
|  Angle & | [**get\_mean\_longitude**](#function-get_mean_longitude-12) () <br>_Get the mean longitude (Ω + ω + M)._  |
|  const Angle & | [**get\_mean\_longitude**](#function-get_mean_longitude-22) () const<br>_Get the mean longitude (Ω + ω + M)._  |
|  [**MeanEquinoctialPartial**](classastrea_1_1astro_1_1MeanEquinoctialPartial.md)&lt; \_frame\_, \_theory\_ &gt; | [**get\_secular\_rates**](#function-get_secular_rates) (const GravParam & mu) const<br>_Get the secular rates of the mean elements._  |
|  Distance & | [**get\_semilatus**](#function-get_semilatus-12) () <br>_Get the mean semilatus rectum._  |
|  const Distance & | [**get\_semilatus**](#function-get_semilatus-22) () const<br>_Get the mean semilatus rectum._  |
|   | [**~MeanEquinoctial**](#function-meanequinoctial) () = default<br>_Default destructor for_ [_**MeanEquinoctial**_](classastrea_1_1astro_1_1MeanEquinoctial.md) _._ |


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


The mean counterpart of [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md): the semilatus rectum, the components of the eccentricity vector (f, g) and inclination vector (h, k), and the mean longitude (Ω + ω + M) in place of the true longitude. Like all mean element sets, it carries the mean element theory it was created with, so sets from different theories, or mean and osculating sets, cannot be mixed in arithmetic.


Conversion to and from [**MeanKeplerian**](classastrea_1_1astro_1_1MeanKeplerian.md) of the same theory is purely algebraic. Conversion to and from osculating [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md) elements goes through [**MeanKeplerian**](classastrea_1_1astro_1_1MeanKeplerian.md) and is available for theories where `has_osculating_conversion(theory)` is true.




**Template parameters:**


* `_frame_` The reference frame of the mean elements. 
* `_theory_` The mean element theory the elements were created with. 




    
## Public Functions Documentation




### function MeanEquinoctial [1/4]

_Default constructor for_ [_**MeanEquinoctial**_](classastrea_1_1astro_1_1MeanEquinoctial.md) _._
```C++
astrea::astro::MeanEquinoctial::MeanEquinoctial () = default
```




<hr>



### function MeanEquinoctial [2/4]

_Constructs a_ [_**MeanEquinoctial**_](classastrea_1_1astro_1_1MeanEquinoctial.md) _object from another_[_**MeanEquinoctial**_](classastrea_1_1astro_1_1MeanEquinoctial.md) _object._
```C++
inline astrea::astro::MeanEquinoctial::MeanEquinoctial (
    const MeanEquinoctial & other,
    const GravParam & mu
) 
```





**Parameters:**


* `other` The mean elements to copy. 
* `mu` Unused. Present for uniformity with the other element set conversions. 




        

<hr>



### function MeanEquinoctial [3/4]

_Constructs_ [_**MeanEquinoctial**_](classastrea_1_1astro_1_1MeanEquinoctial.md) _elements from_[_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _elements of the same theory._
```C++
astrea::astro::MeanEquinoctial::MeanEquinoctial (
    const MeanKeplerian < _frame_, _theory_ > & elements,
    const GravParam & mu
) 
```





**Parameters:**


* `elements` The mean [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) elements to convert. 
* `mu` Unused. Present for uniformity with the other element set conversions. 




        

<hr>



### function MeanEquinoctial [4/4]

_Constructs mean elements from osculating_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _elements._
```C++
astrea::astro::MeanEquinoctial::MeanEquinoctial (
    const Equinoctial < _frame_ > & osculating,
    const GravParam & mu
) 
```





**Parameters:**


* `osculating` The osculating elements to convert. 
* `mu` The gravitational parameter of the central body. 



**Exception:**


* `std::domain_error` If the elements are outside the validity of the theory (e.g. critical inclination). 




        

<hr>



### function get\_f [1/2]

_Get the mean f value (e cos(Ω + ω))._ 
```C++
inline Unitless & astrea::astro::MeanEquinoctial::get_f () 
```




<hr>



### function get\_f [2/2]

_Get the mean f value (e cos(Ω + ω))._ 
```C++
inline const Unitless & astrea::astro::MeanEquinoctial::get_f () const
```




<hr>



### function get\_g [1/2]

_Get the mean g value (e sin(Ω + ω))._ 
```C++
inline Unitless & astrea::astro::MeanEquinoctial::get_g () 
```




<hr>



### function get\_g [2/2]

_Get the mean g value (e sin(Ω + ω))._ 
```C++
inline const Unitless & astrea::astro::MeanEquinoctial::get_g () const
```




<hr>



### function get\_h [1/2]

_Get the mean h value (tan(i/2) cos(Ω))._ 
```C++
inline Unitless & astrea::astro::MeanEquinoctial::get_h () 
```




<hr>



### function get\_h [2/2]

_Get the mean h value (tan(i/2) cos(Ω))._ 
```C++
inline const Unitless & astrea::astro::MeanEquinoctial::get_h () const
```




<hr>



### function get\_k [1/2]

_Get the mean k value (tan(i/2) sin(Ω))._ 
```C++
inline Unitless & astrea::astro::MeanEquinoctial::get_k () 
```




<hr>



### function get\_k [2/2]

_Get the mean k value (tan(i/2) sin(Ω))._ 
```C++
inline const Unitless & astrea::astro::MeanEquinoctial::get_k () const
```




<hr>



### function get\_mean\_longitude [1/2]

_Get the mean longitude (Ω + ω + M)._ 
```C++
inline Angle & astrea::astro::MeanEquinoctial::get_mean_longitude () 
```




<hr>



### function get\_mean\_longitude [2/2]

_Get the mean longitude (Ω + ω + M)._ 
```C++
inline const Angle & astrea::astro::MeanEquinoctial::get_mean_longitude () const
```




<hr>



### function get\_secular\_rates 

_Get the secular rates of the mean elements._ 
```C++
MeanEquinoctialPartial < _frame_, _theory_ > astrea::astro::MeanEquinoctial::get_secular_rates (
    const GravParam & mu
) const
```



The mean [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) secular rates, expressed in the equinoctial elements. Available for theories where `has_secular_rates(theory)` is true.




**Parameters:**


* `mu` The gravitational parameter of the central body. 



**Returns:**

The secular rates of the mean elements. 





        

<hr>



### function get\_semilatus [1/2]

_Get the mean semilatus rectum._ 
```C++
inline Distance & astrea::astro::MeanEquinoctial::get_semilatus () 
```




<hr>



### function get\_semilatus [2/2]

_Get the mean semilatus rectum._ 
```C++
inline const Distance & astrea::astro::MeanEquinoctial::get_semilatus () const
```




<hr>



### function ~MeanEquinoctial 

_Default destructor for_ [_**MeanEquinoctial**_](classastrea_1_1astro_1_1MeanEquinoctial.md) _._
```C++
astrea::astro::MeanEquinoctial::~MeanEquinoctial () = default
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/mean_elements/MeanEquinoctial.hpp`

