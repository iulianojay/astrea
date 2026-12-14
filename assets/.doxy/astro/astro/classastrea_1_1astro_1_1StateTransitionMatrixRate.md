

# Class astrea::astro::StateTransitionMatrixRate



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**StateTransitionMatrixRate**](classastrea_1_1astro_1_1StateTransitionMatrixRate.md)










































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**StateTransitionMatrixRate**](#function-statetransitionmatrixrate-14) () <br> |
|   | [**StateTransitionMatrixRate**](#function-statetransitionmatrixrate-24) ([**CartesianStmRate**](namespaceastrea_1_1astro.md#typedef-cartesianstmrate)&lt; frame &gt; stmRate) <br> |
|   | [**StateTransitionMatrixRate**](#function-statetransitionmatrixrate-34) ([**KeplerianStmRate**](namespaceastrea_1_1astro.md#typedef-keplerianstmrate)&lt; frame &gt; stmRate) <br> |
|   | [**StateTransitionMatrixRate**](#function-statetransitionmatrixrate-44) ([**EquinoctialStmRate**](namespaceastrea_1_1astro.md#typedef-equinoctialstmrate)&lt; frame &gt; stmRate) <br> |
|  const VariantType & | [**extract**](#function-extract-12) () const<br> |
|  VariantType & | [**extract**](#function-extract-22) () <br> |
|  std::vector&lt; double &gt; | [**force\_to\_double\_vector**](#function-force_to_double_vector) () const<br> |
|  std::size\_t | [**index**](#function-index) () const<br> |
|  StateTransitionMatrixRate | [**operator\***](#function-operator) (const Unitless & multiplier) const<br> |
|  [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md) | [**operator\***](#function-operator_1) (const Time & dt) const<br> |
|  StateTransitionMatrixRate & | [**operator\*=**](#function-operator_2) (const Unitless & multiplier) <br> |
|  StateTransitionMatrixRate | [**operator+**](#function-operator_3) (const StateTransitionMatrixRate & other) const<br> |
|  StateTransitionMatrixRate & | [**operator+=**](#function-operator_4) (const StateTransitionMatrixRate & other) <br> |
|  StateTransitionMatrixRate | [**operator-**](#function-operator-) (const StateTransitionMatrixRate & other) const<br> |
|  StateTransitionMatrixRate & | [**operator-=**](#function-operator-_1) (const StateTransitionMatrixRate & other) <br> |
|  StateTransitionMatrixRate | [**operator/**](#function-operator_5) (const Unitless & divisor) const<br> |
|  StateTransitionMatrixRate & | [**operator/=**](#function-operator_6) (const Unitless & divisor) <br> |
|  bool | [**operator==**](#function-operator_7) (const StateTransitionMatrixRate & other) const<br> |
|   | [**~StateTransitionMatrixRate**](#function-statetransitionmatrixrate) () = default<br> |




























## Public Functions Documentation




### function StateTransitionMatrixRate [1/4]

```C++
inline astrea::astro::StateTransitionMatrixRate::StateTransitionMatrixRate () 
```




<hr>



### function StateTransitionMatrixRate [2/4]

```C++
template<IsFrame auto frame>
inline astrea::astro::StateTransitionMatrixRate::StateTransitionMatrixRate (
    CartesianStmRate < frame > stmRate
) 
```




<hr>



### function StateTransitionMatrixRate [3/4]

```C++
template<IsFrame auto frame>
inline astrea::astro::StateTransitionMatrixRate::StateTransitionMatrixRate (
    KeplerianStmRate < frame > stmRate
) 
```




<hr>



### function StateTransitionMatrixRate [4/4]

```C++
template<IsFrame auto frame>
inline astrea::astro::StateTransitionMatrixRate::StateTransitionMatrixRate (
    EquinoctialStmRate < frame > stmRate
) 
```




<hr>



### function extract [1/2]

```C++
const VariantType & astrea::astro::StateTransitionMatrixRate::extract () const
```




<hr>



### function extract [2/2]

```C++
VariantType & astrea::astro::StateTransitionMatrixRate::extract () 
```




<hr>



### function force\_to\_double\_vector 

```C++
std::vector< double > astrea::astro::StateTransitionMatrixRate::force_to_double_vector () const
```




<hr>



### function index 

```C++
inline std::size_t astrea::astro::StateTransitionMatrixRate::index () const
```




<hr>



### function operator\* 

```C++
StateTransitionMatrixRate astrea::astro::StateTransitionMatrixRate::operator* (
    const Unitless & multiplier
) const
```




<hr>



### function operator\* 

```C++
StateTransitionMatrix astrea::astro::StateTransitionMatrixRate::operator* (
    const Time & dt
) const
```




<hr>



### function operator\*= 

```C++
StateTransitionMatrixRate & astrea::astro::StateTransitionMatrixRate::operator*= (
    const Unitless & multiplier
) 
```




<hr>



### function operator+ 

```C++
StateTransitionMatrixRate astrea::astro::StateTransitionMatrixRate::operator+ (
    const StateTransitionMatrixRate & other
) const
```




<hr>



### function operator+= 

```C++
StateTransitionMatrixRate & astrea::astro::StateTransitionMatrixRate::operator+= (
    const StateTransitionMatrixRate & other
) 
```




<hr>



### function operator- 

```C++
StateTransitionMatrixRate astrea::astro::StateTransitionMatrixRate::operator- (
    const StateTransitionMatrixRate & other
) const
```




<hr>



### function operator-= 

```C++
StateTransitionMatrixRate & astrea::astro::StateTransitionMatrixRate::operator-= (
    const StateTransitionMatrixRate & other
) 
```




<hr>



### function operator/ 

```C++
StateTransitionMatrixRate astrea::astro::StateTransitionMatrixRate::operator/ (
    const Unitless & divisor
) const
```




<hr>



### function operator/= 

```C++
StateTransitionMatrixRate & astrea::astro::StateTransitionMatrixRate::operator/= (
    const Unitless & divisor
) 
```




<hr>



### function operator== 

```C++
bool astrea::astro::StateTransitionMatrixRate::operator== (
    const StateTransitionMatrixRate & other
) const
```




<hr>



### function ~StateTransitionMatrixRate 

```C++
astrea::astro::StateTransitionMatrixRate::~StateTransitionMatrixRate () = default
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/dynamics/StateTransitionMatrixRate.hpp`

