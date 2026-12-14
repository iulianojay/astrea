

# Class astrea::astro::JacobianBase

**template &lt;typename State\_T&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**JacobianBase**](classastrea_1_1astro_1_1JacobianBase.md)








Inherits the following classes: [astrea::astro::JacobianBaseImpl](structastrea_1_1astro_1_1JacobianBaseImpl.md)














## Public Types

| Type | Name |
| ---: | :--- |
| typedef [**JacobianBaseImpl**](structastrea_1_1astro_1_1JacobianBaseImpl.md)&lt; [**JacobianBase**](classastrea_1_1astro_1_1JacobianBase.md)&lt; State\_T &gt;, [**MatrixType**](classastrea_1_1astro_1_1JacobianBase.md#typedef-matrixtype) &gt; | [**Base**](#typedef-base)  <br> |
| typedef void | [**JacobianTag**](#typedef-jacobiantag)  <br>_Tag type used by_ IsJacobianImpl _concept detection._ |
| typedef decltype([**get\_jacobian\_partial\_matrix**](namespaceastrea_1_1astro.md#function-get_jacobian_partial_matrix)&lt; [**StateArrayType**](classastrea_1_1astro_1_1JacobianBase.md#typedef-statearraytype) &gt;()) | [**MatrixType**](#typedef-matrixtype)  <br>_The underlying array type representing the jacobian._  |
| typedef typename State\_T::ArrayType | [**StateArrayType**](#typedef-statearraytype)  <br>_The underlying array type representing the state._  |
| typedef State\_T | [**StateType**](#typedef-statetype)  <br>_The underlying state type for which the_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _is defined._ |












## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  auto | [**frame**](#variable-frame)   = `State\_T::frame`<br>_The frame in which the jacobian is defined._  |




















































































## Public Types Documentation




### typedef Base 

```C++
using astrea::astro::JacobianBase< State_T >::Base =  JacobianBaseImpl<JacobianBase<State_T>, MatrixType>;
```




<hr>



### typedef JacobianTag 

_Tag type used by_ IsJacobianImpl _concept detection._
```C++
using astrea::astro::JacobianBase< State_T >::JacobianTag =  void;
```




<hr>



### typedef MatrixType 

_The underlying array type representing the jacobian._ 
```C++
using astrea::astro::JacobianBase< State_T >::MatrixType =  decltype(get_jacobian_partial_matrix<StateArrayType>());
```




<hr>



### typedef StateArrayType 

_The underlying array type representing the state._ 
```C++
using astrea::astro::JacobianBase< State_T >::StateArrayType =  typename State_T::ArrayType;
```




<hr>



### typedef StateType 

_The underlying state type for which the_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _is defined._
```C++
using astrea::astro::JacobianBase< State_T >::StateType =  State_T;
```




<hr>
## Public Static Attributes Documentation




### variable frame 

_The frame in which the jacobian is defined._ 
```C++
auto astrea::astro::JacobianBase< State_T >::frame;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/framework/JacobianBase.hpp`

