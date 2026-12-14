

# Class astrea::astro::StmBase

**template &lt;typename State\_T&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**StmBase**](classastrea_1_1astro_1_1StmBase.md)








Inherits the following classes: [astrea::astro::StmBaseImpl](structastrea_1_1astro_1_1StmBaseImpl.md)














## Public Types

| Type | Name |
| ---: | :--- |
| typedef [**StmBaseImpl**](structastrea_1_1astro_1_1StmBaseImpl.md)&lt; [**StmBase**](classastrea_1_1astro_1_1StmBase.md)&lt; State\_T &gt;, decltype([**get\_stm\_element\_matrix**](namespaceastrea_1_1astro.md#function-get_stm_element_matrix)&lt; [**StateArrayType**](classastrea_1_1astro_1_1StmBase.md#typedef-statearraytype) &gt;())&gt; | [**Base**](#typedef-base)  <br> |
| typedef typename State\_T::ArrayType | [**StateArrayType**](#typedef-statearraytype)  <br>_The underlying array type representing the state._  |
| typedef State\_T | [**StateType**](#typedef-statetype)  <br>_The underlying state type the stm is associated with._  |
| typedef void | [**StmTag**](#typedef-stmtag)  <br>_Tag type used by_ IsStmImpl _concept detection._ |












## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  auto | [**frame**](#variable-frame)   = `State\_T::frame`<br>_The frame in which the stm is defined._  |




















































































## Public Types Documentation




### typedef Base 

```C++
using astrea::astro::StmBase< State_T >::Base =  StmBaseImpl<StmBase<State_T>, decltype(get_stm_element_matrix<StateArrayType>())>;
```




<hr>



### typedef StateArrayType 

_The underlying array type representing the state._ 
```C++
using astrea::astro::StmBase< State_T >::StateArrayType =  typename State_T::ArrayType;
```




<hr>



### typedef StateType 

_The underlying state type the stm is associated with._ 
```C++
using astrea::astro::StmBase< State_T >::StateType =  State_T;
```




<hr>



### typedef StmTag 

_Tag type used by_ IsStmImpl _concept detection._
```C++
using astrea::astro::StmBase< State_T >::StmTag =  void;
```




<hr>
## Public Static Attributes Documentation




### variable frame 

_The frame in which the stm is defined._ 
```C++
auto astrea::astro::StmBase< State_T >::frame;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/framework/StmBase.hpp`

