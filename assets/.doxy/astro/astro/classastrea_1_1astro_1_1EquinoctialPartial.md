

# Class astrea::astro::EquinoctialPartial

**template &lt;IsFrame auto \_frame\_&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**EquinoctialPartial**](classastrea_1_1astro_1_1EquinoctialPartial.md)



_Class representing a partial derivative of an_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._

* `#include <Equinoctial.hpp>`



Inherits the following classes: [astrea::astro::OrbitalElementsInterface](classastrea_1_1astro_1_1OrbitalElementsInterface.md)
















## Public Types inherited from astrea::astro::OrbitalElementsInterface

See [astrea::astro::OrbitalElementsInterface](classastrea_1_1astro_1_1OrbitalElementsInterface.md)

| Type | Name |
| ---: | :--- |
| typedef [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md)&lt; sizeof...(Elements\_T), 1, Elements\_T... &gt; | [**ArrayType**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#typedef-arraytype)  <br>_The underlying array type representing the orbital elements._  |
| typedef void | [**OrbitalElementsTag**](classastrea_1_1astro_1_1OrbitalElementsInterface.md#typedef-orbitalelementstag)  <br>_Tag type used by_ IsOrbitalElementsImpl _concept detection._ |










## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  auto | [**frame**](#variable-frame)   = `\_frame\_`<br>_The reference frame of the_ [_**EquinoctialPartial**_](classastrea_1_1astro_1_1EquinoctialPartial.md) _state vector._ |




























## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**EquinoctialPartial**](#function-equinoctialpartial) () = default<br>_Default constructor for_ [_**EquinoctialPartial**_](classastrea_1_1astro_1_1EquinoctialPartial.md) _._ |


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






































## Public Static Attributes Documentation




### variable frame 

_The reference frame of the_ [_**EquinoctialPartial**_](classastrea_1_1astro_1_1EquinoctialPartial.md) _state vector._
```C++
auto astrea::astro::EquinoctialPartial< _frame_ >::frame;
```




<hr>
## Public Functions Documentation




### function EquinoctialPartial 

_Default constructor for_ [_**EquinoctialPartial**_](classastrea_1_1astro_1_1EquinoctialPartial.md) _._
```C++
astrea::astro::EquinoctialPartial::EquinoctialPartial () = default
```



Initializes the [**EquinoctialPartial**](classastrea_1_1astro_1_1EquinoctialPartial.md) with zero values. 


        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/orbital_elements/Equinoctial.hpp`

