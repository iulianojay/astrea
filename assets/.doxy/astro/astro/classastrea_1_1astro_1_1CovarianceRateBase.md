

# Class astrea::astro::CovarianceRateBase

**template &lt;typename State\_T&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**CovarianceRateBase**](classastrea_1_1astro_1_1CovarianceRateBase.md)








Inherits the following classes: [astrea::astro::CovarianceBaseImpl](structastrea_1_1astro_1_1CovarianceBaseImpl.md)














## Public Types

| Type | Name |
| ---: | :--- |
| typedef [**CovarianceBaseImpl**](structastrea_1_1astro_1_1CovarianceBaseImpl.md)&lt; [**CovarianceRateBase**](classastrea_1_1astro_1_1CovarianceRateBase.md)&lt; State\_T &gt;, [**MatrixType**](classastrea_1_1astro_1_1CovarianceRateBase.md#typedef-matrixtype) &gt; | [**Base**](#typedef-base)  <br> |
| typedef void | [**CovarianceRateTag**](#typedef-covarianceratetag)  <br>_A tag type to identify covariance rate matrices._  |
| typedef decltype(get\_covariance\_rate\_element\_matrix&lt; [**StateArrayType**](classastrea_1_1astro_1_1CovarianceRateBase.md#typedef-statearraytype) &gt;()) | [**MatrixType**](#typedef-matrixtype)  <br>_The underlying array type representing the covariance rate matrix._  |
| typedef typename State\_T::ArrayType | [**StateArrayType**](#typedef-statearraytype)  <br>_The underlying array type representing the state._  |
| typedef State\_T | [**StateType**](#typedef-statetype)  <br>_The underlying state type the covariance rate is associated with._  |












## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  auto | [**frame**](#variable-frame)   = `State\_T::frame`<br>_The frame in which the covariance rate matrix is defined._  |




















































































## Public Types Documentation




### typedef Base 

```C++
using astrea::astro::CovarianceRateBase< State_T >::Base =  CovarianceBaseImpl<CovarianceRateBase<State_T>, MatrixType>;
```




<hr>



### typedef CovarianceRateTag 

_A tag type to identify covariance rate matrices._ 
```C++
using astrea::astro::CovarianceRateBase< State_T >::CovarianceRateTag =  void;
```




<hr>



### typedef MatrixType 

_The underlying array type representing the covariance rate matrix._ 
```C++
using astrea::astro::CovarianceRateBase< State_T >::MatrixType = 
        decltype(get_covariance_rate_element_matrix<StateArrayType>());
```




<hr>



### typedef StateArrayType 

_The underlying array type representing the state._ 
```C++
using astrea::astro::CovarianceRateBase< State_T >::StateArrayType =  typename State_T::ArrayType;
```




<hr>



### typedef StateType 

_The underlying state type the covariance rate is associated with._ 
```C++
using astrea::astro::CovarianceRateBase< State_T >::StateType =  State_T;
```




<hr>
## Public Static Attributes Documentation




### variable frame 

_The frame in which the covariance rate matrix is defined._ 
```C++
auto astrea::astro::CovarianceRateBase< State_T >::frame;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/framework/CovarianceBase.hpp`

