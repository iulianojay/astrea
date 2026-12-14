

# Class astrea::astro::StmRateBase

**template &lt;typename State\_T&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**StmRateBase**](classastrea_1_1astro_1_1StmRateBase.md)








Inherits the following classes: [astrea::astro::StmBaseImpl](structastrea_1_1astro_1_1StmBaseImpl.md)














## Public Types

| Type | Name |
| ---: | :--- |
| typedef [**StmBaseImpl**](structastrea_1_1astro_1_1StmBaseImpl.md)&lt; [**StmRateBase**](classastrea_1_1astro_1_1StmRateBase.md)&lt; State\_T &gt;, decltype(get\_stm\_rate\_element\_matrix&lt; [**StateArrayType**](classastrea_1_1astro_1_1StmRateBase.md#typedef-statearraytype) &gt;())&gt; | [**Base**](#typedef-base)  <br> |
| typedef typename State\_T::ArrayType | [**StateArrayType**](#typedef-statearraytype)  <br>_The underlying array type representing the state._  |
| typedef State\_T | [**StateType**](#typedef-statetype)  <br>_The underlying state type the stm is associated with._  |
| typedef void | [**StmRateTag**](#typedef-stmratetag)  <br>_Tag type used by_ IsStmRateImpl _concept detection._ |












## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  auto | [**frame**](#variable-frame)   = `State\_T::frame`<br> |




















































































## Public Types Documentation




### typedef Base 

```C++
using astrea::astro::StmRateBase< State_T >::Base =  StmBaseImpl<StmRateBase<State_T>, decltype(get_stm_rate_element_matrix<StateArrayType>())>;
```




<hr>



### typedef StateArrayType 

_The underlying array type representing the state._ 
```C++
using astrea::astro::StmRateBase< State_T >::StateArrayType =  typename State_T::ArrayType;
```




<hr>



### typedef StateType 

_The underlying state type the stm is associated with._ 
```C++
using astrea::astro::StmRateBase< State_T >::StateType =  State_T;
```




<hr>



### typedef StmRateTag 

_Tag type used by_ IsStmRateImpl _concept detection._
```C++
using astrea::astro::StmRateBase< State_T >::StmRateTag =  void;
```




<hr>
## Public Static Attributes Documentation




### variable frame 

```C++
auto astrea::astro::StmRateBase< State_T >::frame;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/framework/StmBase.hpp`

