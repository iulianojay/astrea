

# Class astrea::astro::CovarianceBase

**template &lt;typename State\_T&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**CovarianceBase**](classastrea_1_1astro_1_1CovarianceBase.md)








Inherits the following classes: [astrea::astro::CovarianceBaseImpl](structastrea_1_1astro_1_1CovarianceBaseImpl.md)














## Public Types

| Type | Name |
| ---: | :--- |
| typedef [**CovarianceBaseImpl**](structastrea_1_1astro_1_1CovarianceBaseImpl.md)&lt; [**CovarianceBase**](classastrea_1_1astro_1_1CovarianceBase.md)&lt; State\_T &gt;, [**MatrixType**](classastrea_1_1astro_1_1CovarianceBase.md#typedef-matrixtype) &gt; | [**Base**](#typedef-base)  <br> |
| typedef void | [**CovarianceTag**](#typedef-covariancetag)  <br>_A tag type to identify covariance matrices._  |
| typedef decltype(get\_covariance\_element\_matrix&lt; [**StateArrayType**](classastrea_1_1astro_1_1CovarianceBase.md#typedef-statearraytype) &gt;()) | [**MatrixType**](#typedef-matrixtype)  <br>_The underlying array type representing the covariance matrix._  |
| typedef typename State\_T::ArrayType | [**StateArrayType**](#typedef-statearraytype)  <br>_The underlying array type representing the state._  |
| typedef State\_T | [**StateType**](#typedef-statetype)  <br>_The underlying state type the covariance is associated with._  |












## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  auto | [**frame**](#variable-frame)   = `State\_T::frame`<br>_The frame in which the covariance matrix is defined._  |




















































































## Public Types Documentation




### typedef Base 

```C++
using astrea::astro::CovarianceBase< State_T >::Base =  CovarianceBaseImpl<CovarianceBase<State_T>, MatrixType>;
```




<hr>



### typedef CovarianceTag 

_A tag type to identify covariance matrices._ 
```C++
using astrea::astro::CovarianceBase< State_T >::CovarianceTag =  void;
```




<hr>



### typedef MatrixType 

_The underlying array type representing the covariance matrix._ 
```C++
using astrea::astro::CovarianceBase< State_T >::MatrixType =  decltype(get_covariance_element_matrix<StateArrayType>());
```




<hr>



### typedef StateArrayType 

_The underlying array type representing the state._ 
```C++
using astrea::astro::CovarianceBase< State_T >::StateArrayType =  typename State_T::ArrayType;
```




<hr>



### typedef StateType 

_The underlying state type the covariance is associated with._ 
```C++
using astrea::astro::CovarianceBase< State_T >::StateType =  State_T;
```




<hr>
## Public Static Attributes Documentation




### variable frame 

_The frame in which the covariance matrix is defined._ 
```C++
auto astrea::astro::CovarianceBase< State_T >::frame;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/framework/CovarianceBase.hpp`

