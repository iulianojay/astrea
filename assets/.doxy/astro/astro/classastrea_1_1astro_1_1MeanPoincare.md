

# Class astrea::astro::MeanPoincare

**template &lt;IsFrame auto \_frame\_, [**MeanElementTheory**](namespaceastrea_1_1astro.md#enum-meanelementtheory) \_theory\_&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**MeanPoincare**](classastrea_1_1astro_1_1MeanPoincare.md)



_The_ [_**MeanPoincare**_](classastrea_1_1astro_1_1MeanPoincare.md) _class represents mean Poincaré canonical elements._[More...](#detailed-description)

* `#include <MeanPoincare.hpp>`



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
|   | [**MeanPoincare**](#function-meanpoincare-13) () = default<br>_Default constructor for_ [_**MeanPoincare**_](classastrea_1_1astro_1_1MeanPoincare.md) _._ |
|   | [**MeanPoincare**](#function-meanpoincare-23) (const MeanPoincare & other, const GravParam & mu) <br>_Constructs a_ [_**MeanPoincare**_](classastrea_1_1astro_1_1MeanPoincare.md) _object from another_[_**MeanPoincare**_](classastrea_1_1astro_1_1MeanPoincare.md) _object._ |
|   | [**MeanPoincare**](#function-meanpoincare-33) (const [**MeanKeplerian**](classastrea_1_1astro_1_1MeanKeplerian.md)&lt; \_frame\_, \_theory\_ &gt; & elements, const GravParam & mu) <br>_Constructs_ [_**MeanPoincare**_](classastrea_1_1astro_1_1MeanPoincare.md) _elements from_[_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _elements of the same theory._ |
|  [**PoincareMomentum**](namespaceastrea_1_1astro.md#typedef-poincaremomentum) & | [**get\_eta**](#function-get_eta-12) () <br>_Get η._  |
|  const [**PoincareMomentum**](namespaceastrea_1_1astro.md#typedef-poincaremomentum) & | [**get\_eta**](#function-get_eta-22) () const<br>_Get η._  |
|  SpecificAngularMomentum & | [**get\_lambda\_momentum**](#function-get_lambda_momentum-12) () <br>_Get Λ (sqrt(mu a))._  |
|  const SpecificAngularMomentum & | [**get\_lambda\_momentum**](#function-get_lambda_momentum-22) () const<br>_Get Λ (sqrt(mu a))._  |
|  Angle & | [**get\_mean\_longitude**](#function-get_mean_longitude-12) () <br>_Get the mean longitude λ (Ω + ω + M)._  |
|  const Angle & | [**get\_mean\_longitude**](#function-get_mean_longitude-22) () const<br>_Get the mean longitude λ (Ω + ω + M)._  |
|  [**PoincareMomentum**](namespaceastrea_1_1astro.md#typedef-poincaremomentum) & | [**get\_p**](#function-get_p-12) () <br>_Get p._  |
|  const [**PoincareMomentum**](namespaceastrea_1_1astro.md#typedef-poincaremomentum) & | [**get\_p**](#function-get_p-22) () const<br>_Get p._  |
|  [**PoincareMomentum**](namespaceastrea_1_1astro.md#typedef-poincaremomentum) & | [**get\_q**](#function-get_q-12) () <br>_Get q._  |
|  const [**PoincareMomentum**](namespaceastrea_1_1astro.md#typedef-poincaremomentum) & | [**get\_q**](#function-get_q-22) () const<br>_Get q._  |
|  [**PoincareMomentum**](namespaceastrea_1_1astro.md#typedef-poincaremomentum) & | [**get\_xi**](#function-get_xi-12) () <br>_Get ξ._  |
|  const [**PoincareMomentum**](namespaceastrea_1_1astro.md#typedef-poincaremomentum) & | [**get\_xi**](#function-get_xi-22) () const<br>_Get ξ._  |
|   | [**~MeanPoincare**](#function-meanpoincare) () = default<br>_Default destructor for_ [_**MeanPoincare**_](classastrea_1_1astro_1_1MeanPoincare.md) _._ |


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


The set (Λ, λ, ξ, η, p, q), where Λ = sqrt(mu a), λ = Ω + ω + M is the mean longitude, and


ξ = sqrt(2 (L - G)) cos(ω + Ω), η = -sqrt(2 (L - G)) sin(ω + Ω), p = sqrt(2 (G - H)) cos(Ω), q = -sqrt(2 (G - H)) sin(Ω),


with L, G, H the Delaunay action variables. Unlike the Delaunay set it is regular for circular and equatorial orbits, while remaining canonical. The momenta ξ, η, p and q have units of the square root of a specific angular momentum.


Conversion to and from [**MeanKeplerian**](classastrea_1_1astro_1_1MeanKeplerian.md) of the same theory is purely algebraic, but needs the gravitational parameter.




**Template parameters:**


* `_frame_` The reference frame of the mean elements. 
* `_theory_` The mean element theory the elements were created with. 




    
## Public Functions Documentation




### function MeanPoincare [1/3]

_Default constructor for_ [_**MeanPoincare**_](classastrea_1_1astro_1_1MeanPoincare.md) _._
```C++
astrea::astro::MeanPoincare::MeanPoincare () = default
```




<hr>



### function MeanPoincare [2/3]

_Constructs a_ [_**MeanPoincare**_](classastrea_1_1astro_1_1MeanPoincare.md) _object from another_[_**MeanPoincare**_](classastrea_1_1astro_1_1MeanPoincare.md) _object._
```C++
inline astrea::astro::MeanPoincare::MeanPoincare (
    const MeanPoincare & other,
    const GravParam & mu
) 
```





**Parameters:**


* `other` The mean elements to copy. 
* `mu` Unused. Present for uniformity with the other element set conversions. 




        

<hr>



### function MeanPoincare [3/3]

_Constructs_ [_**MeanPoincare**_](classastrea_1_1astro_1_1MeanPoincare.md) _elements from_[_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _elements of the same theory._
```C++
astrea::astro::MeanPoincare::MeanPoincare (
    const MeanKeplerian < _frame_, _theory_ > & elements,
    const GravParam & mu
) 
```





**Parameters:**


* `elements` The mean [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) elements to convert. 
* `mu` The gravitational parameter of the central body. 




        

<hr>



### function get\_eta [1/2]

_Get η._ 
```C++
inline PoincareMomentum & astrea::astro::MeanPoincare::get_eta () 
```




<hr>



### function get\_eta [2/2]

_Get η._ 
```C++
inline const PoincareMomentum & astrea::astro::MeanPoincare::get_eta () const
```




<hr>



### function get\_lambda\_momentum [1/2]

_Get Λ (sqrt(mu a))._ 
```C++
inline SpecificAngularMomentum & astrea::astro::MeanPoincare::get_lambda_momentum () 
```




<hr>



### function get\_lambda\_momentum [2/2]

_Get Λ (sqrt(mu a))._ 
```C++
inline const SpecificAngularMomentum & astrea::astro::MeanPoincare::get_lambda_momentum () const
```




<hr>



### function get\_mean\_longitude [1/2]

_Get the mean longitude λ (Ω + ω + M)._ 
```C++
inline Angle & astrea::astro::MeanPoincare::get_mean_longitude () 
```




<hr>



### function get\_mean\_longitude [2/2]

_Get the mean longitude λ (Ω + ω + M)._ 
```C++
inline const Angle & astrea::astro::MeanPoincare::get_mean_longitude () const
```




<hr>



### function get\_p [1/2]

_Get p._ 
```C++
inline PoincareMomentum & astrea::astro::MeanPoincare::get_p () 
```




<hr>



### function get\_p [2/2]

_Get p._ 
```C++
inline const PoincareMomentum & astrea::astro::MeanPoincare::get_p () const
```




<hr>



### function get\_q [1/2]

_Get q._ 
```C++
inline PoincareMomentum & astrea::astro::MeanPoincare::get_q () 
```




<hr>



### function get\_q [2/2]

_Get q._ 
```C++
inline const PoincareMomentum & astrea::astro::MeanPoincare::get_q () const
```




<hr>



### function get\_xi [1/2]

_Get ξ._ 
```C++
inline PoincareMomentum & astrea::astro::MeanPoincare::get_xi () 
```




<hr>



### function get\_xi [2/2]

_Get ξ._ 
```C++
inline const PoincareMomentum & astrea::astro::MeanPoincare::get_xi () const
```




<hr>



### function ~MeanPoincare 

_Default destructor for_ [_**MeanPoincare**_](classastrea_1_1astro_1_1MeanPoincare.md) _._
```C++
astrea::astro::MeanPoincare::~MeanPoincare () = default
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/mean_elements/MeanPoincare.hpp`

