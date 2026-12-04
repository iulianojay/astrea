

# Struct astrea::astro::detail::UserDefinedStateInner

**template &lt;typename T&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**detail**](namespaceastrea_1_1astro_1_1detail.md) **>** [**UserDefinedStateInner**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInner.md)



_Template class for type-erased user-defined state implementations._ [More...](#detailed-description)

* `#include <UserDefinedState.hpp>`



Inherits the following classes: [astrea::astro::detail::UserDefinedStateInnerBase](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md)






















## Public Attributes

| Type | Name |
| ---: | :--- |
|  T | [**\_value**](#variable-_value)  <br> |
































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**UserDefinedStateInner**](#function-userdefinedstateinner-15) () = default<br> |
|   | [**UserDefinedStateInner**](#function-userdefinedstateinner-25) (const UserDefinedStateInner &) = delete<br> |
|   | [**UserDefinedStateInner**](#function-userdefinedstateinner-35) (UserDefinedStateInner &&) = delete<br> |
|   | [**UserDefinedStateInner**](#function-userdefinedstateinner-45) (const T & x) <br> |
|   | [**UserDefinedStateInner**](#function-userdefinedstateinner-55) (T && x) <br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) &gt; | [**add**](#function-add) (const [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) & other) const<br> |
|  const T & | [**cast\_other**](#function-cast_other) (const [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) & other) const<br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) &gt; | [**clone**](#function-clone) () const<br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) &gt; | [**divide**](#function-divide) (const Unitless & scalar) const<br> |
| virtual [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) | [**divide\_by\_time**](#function-divide_by_time) (const Time & divisor) const<br> |
| virtual bool | [**equals**](#function-equals) (const [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) & other) const<br> |
| virtual std::vector&lt; double &gt; | [**force\_to\_double\_vector**](#function-force_to_double_vector) () const<br> |
| virtual void | [**from\_double\_vector**](#function-from_double_vector) (const std::vector&lt; double &gt; & vec) <br> |
| virtual std::string | [**get\_name**](#function-get_name) () const<br> |
| virtual const void \* | [**get\_ptr**](#function-get_ptr-12) () const<br> |
| virtual void \* | [**get\_ptr**](#function-get_ptr-22) () <br> |
| virtual void | [**inplace\_add**](#function-inplace_add) (const [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) & other) <br> |
| virtual void | [**inplace\_divide**](#function-inplace_divide) (const Unitless & scalar) <br> |
| virtual void | [**inplace\_multiply**](#function-inplace_multiply) (const Unitless & scalar) <br> |
| virtual void | [**inplace\_subtract**](#function-inplace_subtract) (const [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) & other) <br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) &gt; | [**multiply**](#function-multiply) (const Unitless & scalar) const<br> |
|  UserDefinedStateInner & | [**operator=**](#function-operator) (const UserDefinedStateInner &) = delete<br> |
|  UserDefinedStateInner & | [**operator=**](#function-operator_1) (UserDefinedStateInner &&) = delete<br> |
| virtual std::ostream & | [**stream**](#function-stream) (std::ostream & os) const<br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) &gt; | [**subtract**](#function-subtract) (const [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) & other) const<br> |
| virtual const std::type\_info & | [**type**](#function-type) () const<br> |


## Public Functions inherited from astrea::astro::detail::UserDefinedStateInnerBase

See [astrea::astro::detail::UserDefinedStateInnerBase](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md)

| Type | Name |
| ---: | :--- |
| virtual std::unique\_ptr&lt; [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) &gt; | [**add**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-add) (const [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) & other) const = 0<br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) &gt; | [**clone**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-clone) () const = 0<br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) &gt; | [**divide**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-divide) (const Unitless & scalar) const = 0<br> |
| virtual [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) | [**divide\_by\_time**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-divide_by_time) (const Time & divisor) const = 0<br> |
| virtual bool | [**equals**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-equals) (const [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) & other) const = 0<br> |
| virtual std::vector&lt; double &gt; | [**force\_to\_double\_vector**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-force_to_double_vector) () const = 0<br> |
| virtual void | [**from\_double\_vector**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-from_double_vector) (const std::vector&lt; double &gt; & vec) = 0<br> |
| virtual std::string | [**get\_name**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-get_name) () const = 0<br> |
| virtual const void \* | [**get\_ptr**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-get_ptr-12) () const = 0<br> |
| virtual void \* | [**get\_ptr**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-get_ptr-22) () = 0<br> |
| virtual void | [**inplace\_add**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-inplace_add) (const [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) & other) = 0<br> |
| virtual void | [**inplace\_divide**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-inplace_divide) (const Unitless & scalar) = 0<br> |
| virtual void | [**inplace\_multiply**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-inplace_multiply) (const Unitless & scalar) = 0<br> |
| virtual void | [**inplace\_subtract**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-inplace_subtract) (const [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) & other) = 0<br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) &gt; | [**multiply**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-multiply) (const Unitless & scalar) const = 0<br> |
| virtual std::ostream & | [**stream**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-stream) (std::ostream & os) const = 0<br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) &gt; | [**subtract**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-subtract) (const [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) & other) const = 0<br> |
| virtual const std::type\_info & | [**type**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-type) () const = 0<br> |
| virtual  | [**~UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-userdefinedstateinnerbase) () <br> |


## Public Static Functions

| Type | Name |
| ---: | :--- |
|  [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) | [**divide\_by\_time\_impl**](#function-divide_by_time_impl-12) (const U & value, const Time & divisor) <br> |
|  [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) | [**divide\_by\_time\_impl**](#function-divide_by_time_impl-22) (const U & value, const Time & divisor) <br> |
|  void | [**from\_double\_vector\_impl**](#function-from_double_vector_impl-13) (U & value, const std::vector&lt; double &gt; & vec) <br> |
|  void | [**from\_double\_vector\_impl**](#function-from_double_vector_impl-23) (U & value, const std::vector&lt; double &gt; & vec) <br> |
|  void | [**from\_double\_vector\_impl**](#function-from_double_vector_impl-33) (U & value, const std::vector&lt; double &gt; & vec) <br> |
|  std::string | [**get\_name\_impl**](#function-get_name_impl-12) (const U &) <br> |
|  std::string | [**get\_name\_impl**](#function-get_name_impl-22) (const U & value) <br> |




















































## Detailed Description




**Template parameters:**


* `T` The concrete type of the user-defined state. 




    
## Public Attributes Documentation




### variable \_value 

```C++
T astrea::astro::detail::UserDefinedStateInner< T >::_value;
```




<hr>
## Public Functions Documentation




### function UserDefinedStateInner [1/5]

```C++
astrea::astro::detail::UserDefinedStateInner::UserDefinedStateInner () = default
```




<hr>



### function UserDefinedStateInner [2/5]

```C++
astrea::astro::detail::UserDefinedStateInner::UserDefinedStateInner (
    const UserDefinedStateInner &
) = delete
```




<hr>



### function UserDefinedStateInner [3/5]

```C++
astrea::astro::detail::UserDefinedStateInner::UserDefinedStateInner (
    UserDefinedStateInner &&
) = delete
```




<hr>



### function UserDefinedStateInner [4/5]

```C++
inline explicit astrea::astro::detail::UserDefinedStateInner::UserDefinedStateInner (
    const T & x
) 
```




<hr>



### function UserDefinedStateInner [5/5]

```C++
inline explicit astrea::astro::detail::UserDefinedStateInner::UserDefinedStateInner (
    T && x
) 
```




<hr>



### function add 

```C++
inline virtual std::unique_ptr< UserDefinedStateInnerBase > astrea::astro::detail::UserDefinedStateInner::add (
    const UserDefinedStateInnerBase & other
) const
```



Implements [*astrea::astro::detail::UserDefinedStateInnerBase::add*](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-add)


<hr>



### function cast\_other 

```C++
inline const T & astrea::astro::detail::UserDefinedStateInner::cast_other (
    const UserDefinedStateInnerBase & other
) const
```




<hr>



### function clone 

```C++
inline virtual std::unique_ptr< UserDefinedStateInnerBase > astrea::astro::detail::UserDefinedStateInner::clone () const
```



Implements [*astrea::astro::detail::UserDefinedStateInnerBase::clone*](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-clone)


<hr>



### function divide 

```C++
inline virtual std::unique_ptr< UserDefinedStateInnerBase > astrea::astro::detail::UserDefinedStateInner::divide (
    const Unitless & scalar
) const
```



Implements [*astrea::astro::detail::UserDefinedStateInnerBase::divide*](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-divide)


<hr>



### function divide\_by\_time 

```C++
virtual UserDefinedStatePartial astrea::astro::detail::UserDefinedStateInner::divide_by_time (
    const Time & divisor
) const
```



Implements [*astrea::astro::detail::UserDefinedStateInnerBase::divide\_by\_time*](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-divide_by_time)


<hr>



### function equals 

```C++
inline virtual bool astrea::astro::detail::UserDefinedStateInner::equals (
    const UserDefinedStateInnerBase & other
) const
```



Implements [*astrea::astro::detail::UserDefinedStateInnerBase::equals*](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-equals)


<hr>



### function force\_to\_double\_vector 

```C++
inline virtual std::vector< double > astrea::astro::detail::UserDefinedStateInner::force_to_double_vector () const
```



Implements [*astrea::astro::detail::UserDefinedStateInnerBase::force\_to\_double\_vector*](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-force_to_double_vector)


<hr>



### function from\_double\_vector 

```C++
inline virtual void astrea::astro::detail::UserDefinedStateInner::from_double_vector (
    const std::vector< double > & vec
) 
```



Implements [*astrea::astro::detail::UserDefinedStateInnerBase::from\_double\_vector*](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-from_double_vector)


<hr>



### function get\_name 

```C++
inline virtual std::string astrea::astro::detail::UserDefinedStateInner::get_name () const
```



Implements [*astrea::astro::detail::UserDefinedStateInnerBase::get\_name*](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-get_name)


<hr>



### function get\_ptr [1/2]

```C++
inline virtual const void * astrea::astro::detail::UserDefinedStateInner::get_ptr () const
```



Implements [*astrea::astro::detail::UserDefinedStateInnerBase::get\_ptr*](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-get_ptr-12)


<hr>



### function get\_ptr [2/2]

```C++
inline virtual void * astrea::astro::detail::UserDefinedStateInner::get_ptr () 
```



Implements [*astrea::astro::detail::UserDefinedStateInnerBase::get\_ptr*](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-get_ptr-22)


<hr>



### function inplace\_add 

```C++
inline virtual void astrea::astro::detail::UserDefinedStateInner::inplace_add (
    const UserDefinedStateInnerBase & other
) 
```



Implements [*astrea::astro::detail::UserDefinedStateInnerBase::inplace\_add*](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-inplace_add)


<hr>



### function inplace\_divide 

```C++
inline virtual void astrea::astro::detail::UserDefinedStateInner::inplace_divide (
    const Unitless & scalar
) 
```



Implements [*astrea::astro::detail::UserDefinedStateInnerBase::inplace\_divide*](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-inplace_divide)


<hr>



### function inplace\_multiply 

```C++
inline virtual void astrea::astro::detail::UserDefinedStateInner::inplace_multiply (
    const Unitless & scalar
) 
```



Implements [*astrea::astro::detail::UserDefinedStateInnerBase::inplace\_multiply*](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-inplace_multiply)


<hr>



### function inplace\_subtract 

```C++
inline virtual void astrea::astro::detail::UserDefinedStateInner::inplace_subtract (
    const UserDefinedStateInnerBase & other
) 
```



Implements [*astrea::astro::detail::UserDefinedStateInnerBase::inplace\_subtract*](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-inplace_subtract)


<hr>



### function multiply 

```C++
inline virtual std::unique_ptr< UserDefinedStateInnerBase > astrea::astro::detail::UserDefinedStateInner::multiply (
    const Unitless & scalar
) const
```



Implements [*astrea::astro::detail::UserDefinedStateInnerBase::multiply*](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-multiply)


<hr>



### function operator= 

```C++
UserDefinedStateInner & astrea::astro::detail::UserDefinedStateInner::operator= (
    const UserDefinedStateInner &
) = delete
```




<hr>



### function operator= 

```C++
UserDefinedStateInner & astrea::astro::detail::UserDefinedStateInner::operator= (
    UserDefinedStateInner &&
) = delete
```




<hr>



### function stream 

```C++
inline virtual std::ostream & astrea::astro::detail::UserDefinedStateInner::stream (
    std::ostream & os
) const
```



Implements [*astrea::astro::detail::UserDefinedStateInnerBase::stream*](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-stream)


<hr>



### function subtract 

```C++
inline virtual std::unique_ptr< UserDefinedStateInnerBase > astrea::astro::detail::UserDefinedStateInner::subtract (
    const UserDefinedStateInnerBase & other
) const
```



Implements [*astrea::astro::detail::UserDefinedStateInnerBase::subtract*](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-subtract)


<hr>



### function type 

```C++
inline virtual const std::type_info & astrea::astro::detail::UserDefinedStateInner::type () const
```



Implements [*astrea::astro::detail::UserDefinedStateInnerBase::type*](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md#function-type)


<hr>
## Public Static Functions Documentation




### function divide\_by\_time\_impl [1/2]

```C++
template<typename U>
static UserDefinedStatePartial astrea::astro::detail::UserDefinedStateInner::divide_by_time_impl (
    const U & value,
    const Time & divisor
) 
```




<hr>



### function divide\_by\_time\_impl [2/2]

```C++
template<typename U>
static UserDefinedStatePartial astrea::astro::detail::UserDefinedStateInner::divide_by_time_impl (
    const U & value,
    const Time & divisor
) 
```




<hr>



### function from\_double\_vector\_impl [1/3]

```C++
template<typename U>
static inline void astrea::astro::detail::UserDefinedStateInner::from_double_vector_impl (
    U & value,
    const std::vector< double > & vec
) 
```




<hr>



### function from\_double\_vector\_impl [2/3]

```C++
template<typename U>
static inline void astrea::astro::detail::UserDefinedStateInner::from_double_vector_impl (
    U & value,
    const std::vector< double > & vec
) 
```




<hr>



### function from\_double\_vector\_impl [3/3]

```C++
template<typename U>
static inline void astrea::astro::detail::UserDefinedStateInner::from_double_vector_impl (
    U & value,
    const std::vector< double > & vec
) 
```




<hr>



### function get\_name\_impl [1/2]

```C++
template<typename U>
static inline std::string astrea::astro::detail::UserDefinedStateInner::get_name_impl (
    const U &
) 
```




<hr>



### function get\_name\_impl [2/2]

```C++
template<typename U>
static inline std::string astrea::astro::detail::UserDefinedStateInner::get_name_impl (
    const U & value
) 
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/UserDefinedState.hpp`

