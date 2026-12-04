

# Struct astrea::astro::detail::UserDefinedStatePartialInner

**template &lt;typename T&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**detail**](namespaceastrea_1_1astro_1_1detail.md) **>** [**UserDefinedStatePartialInner**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInner.md)



_Template class for type-erased user-defined state partial implementations._ [More...](#detailed-description)

* `#include <UserDefinedStatePartial.hpp>`



Inherits the following classes: [astrea::astro::detail::UserDefinedStatePartialInnerBase](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md)






















## Public Attributes

| Type | Name |
| ---: | :--- |
|  T | [**\_value**](#variable-_value)  <br> |
































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**UserDefinedStatePartialInner**](#function-userdefinedstatepartialinner-15) () = default<br> |
|   | [**UserDefinedStatePartialInner**](#function-userdefinedstatepartialinner-25) (const UserDefinedStatePartialInner &) = delete<br> |
|   | [**UserDefinedStatePartialInner**](#function-userdefinedstatepartialinner-35) (UserDefinedStatePartialInner &&) = delete<br> |
|   | [**UserDefinedStatePartialInner**](#function-userdefinedstatepartialinner-45) (const T & x) <br> |
|   | [**UserDefinedStatePartialInner**](#function-userdefinedstatepartialinner-55) (T && x) <br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) &gt; | [**add**](#function-add) (const [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) & other) const<br> |
|  const T & | [**cast\_other**](#function-cast_other) (const [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) & other) const<br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) &gt; | [**clone**](#function-clone) () const<br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) &gt; | [**divide**](#function-divide) (const Unitless & scalar) const<br> |
| virtual bool | [**equals**](#function-equals) (const [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) & other) const<br> |
| virtual std::vector&lt; double &gt; | [**force\_to\_double\_vector**](#function-force_to_double_vector) () const<br> |
| virtual void | [**from\_double\_vector**](#function-from_double_vector) (const std::vector&lt; double &gt; & vec) <br> |
| virtual std::string | [**get\_name**](#function-get_name) () const<br> |
| virtual const void \* | [**get\_ptr**](#function-get_ptr-12) () const<br> |
| virtual void \* | [**get\_ptr**](#function-get_ptr-22) () <br> |
| virtual void | [**inplace\_add**](#function-inplace_add) (const [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) & other) <br> |
| virtual void | [**inplace\_divide**](#function-inplace_divide) (const Unitless & scalar) <br> |
| virtual void | [**inplace\_multiply**](#function-inplace_multiply) (const Unitless & scalar) <br> |
| virtual void | [**inplace\_subtract**](#function-inplace_subtract) (const [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) & other) <br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) &gt; | [**multiply**](#function-multiply) (const Unitless & scalar) const<br> |
| virtual [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) | [**multiply\_by\_time**](#function-multiply_by_time) (const Time & time) const<br> |
|  UserDefinedStatePartialInner & | [**operator=**](#function-operator) (const UserDefinedStatePartialInner &) = delete<br> |
|  UserDefinedStatePartialInner & | [**operator=**](#function-operator_1) (UserDefinedStatePartialInner &&) = delete<br> |
| virtual std::ostream & | [**stream**](#function-stream) (std::ostream & os) const<br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) &gt; | [**subtract**](#function-subtract) (const [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) & other) const<br> |
| virtual const std::type\_info & | [**type**](#function-type) () const<br> |


## Public Functions inherited from astrea::astro::detail::UserDefinedStatePartialInnerBase

See [astrea::astro::detail::UserDefinedStatePartialInnerBase](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md)

| Type | Name |
| ---: | :--- |
| virtual std::unique\_ptr&lt; [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) &gt; | [**add**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-add) (const [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) & other) const = 0<br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) &gt; | [**clone**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-clone) () const = 0<br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) &gt; | [**divide**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-divide) (const Unitless & scalar) const = 0<br> |
| virtual bool | [**equals**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-equals) (const [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) & other) const = 0<br> |
| virtual std::vector&lt; double &gt; | [**force\_to\_double\_vector**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-force_to_double_vector) () const = 0<br> |
| virtual void | [**from\_double\_vector**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-from_double_vector) (const std::vector&lt; double &gt; & vec) = 0<br> |
| virtual std::string | [**get\_name**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-get_name) () const = 0<br> |
| virtual const void \* | [**get\_ptr**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-get_ptr-12) () const = 0<br> |
| virtual void \* | [**get\_ptr**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-get_ptr-22) () = 0<br> |
| virtual void | [**inplace\_add**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-inplace_add) (const [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) & other) = 0<br> |
| virtual void | [**inplace\_divide**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-inplace_divide) (const Unitless & scalar) = 0<br> |
| virtual void | [**inplace\_multiply**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-inplace_multiply) (const Unitless & scalar) = 0<br> |
| virtual void | [**inplace\_subtract**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-inplace_subtract) (const [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) & other) = 0<br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) &gt; | [**multiply**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-multiply) (const Unitless & scalar) const = 0<br> |
| virtual [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) | [**multiply\_by\_time**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-multiply_by_time) (const Time & time) const = 0<br> |
| virtual std::ostream & | [**stream**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-stream) (std::ostream & os) const = 0<br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) &gt; | [**subtract**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-subtract) (const [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) & other) const = 0<br> |
| virtual const std::type\_info & | [**type**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-type) () const = 0<br> |
| virtual  | [**~UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-userdefinedstatepartialinnerbase) () <br> |


## Public Static Functions

| Type | Name |
| ---: | :--- |
|  void | [**from\_double\_vector\_impl**](#function-from_double_vector_impl-13) (U & value, const std::vector&lt; double &gt; & vec) <br> |
|  void | [**from\_double\_vector\_impl**](#function-from_double_vector_impl-23) (U & value, const std::vector&lt; double &gt; & vec) <br> |
|  void | [**from\_double\_vector\_impl**](#function-from_double_vector_impl-33) (U & value, const std::vector&lt; double &gt; & vec) <br> |
|  std::string | [**get\_name\_impl**](#function-get_name_impl-12) (const U &) <br> |
|  std::string | [**get\_name\_impl**](#function-get_name_impl-22) (const U & value) <br> |
|  [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) | [**multiply\_by\_time\_impl**](#function-multiply_by_time_impl-12) (const U & value, const Time & time) <br> |
|  [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) | [**multiply\_by\_time\_impl**](#function-multiply_by_time_impl-22) (const U &, const Time &) <br> |




















































## Detailed Description




**Template parameters:**


* `T` The concrete type of the user-defined state partial. 




    
## Public Attributes Documentation




### variable \_value 

```C++
T astrea::astro::detail::UserDefinedStatePartialInner< T >::_value;
```




<hr>
## Public Functions Documentation




### function UserDefinedStatePartialInner [1/5]

```C++
astrea::astro::detail::UserDefinedStatePartialInner::UserDefinedStatePartialInner () = default
```




<hr>



### function UserDefinedStatePartialInner [2/5]

```C++
astrea::astro::detail::UserDefinedStatePartialInner::UserDefinedStatePartialInner (
    const UserDefinedStatePartialInner &
) = delete
```




<hr>



### function UserDefinedStatePartialInner [3/5]

```C++
astrea::astro::detail::UserDefinedStatePartialInner::UserDefinedStatePartialInner (
    UserDefinedStatePartialInner &&
) = delete
```




<hr>



### function UserDefinedStatePartialInner [4/5]

```C++
inline explicit astrea::astro::detail::UserDefinedStatePartialInner::UserDefinedStatePartialInner (
    const T & x
) 
```




<hr>



### function UserDefinedStatePartialInner [5/5]

```C++
inline explicit astrea::astro::detail::UserDefinedStatePartialInner::UserDefinedStatePartialInner (
    T && x
) 
```




<hr>



### function add 

```C++
inline virtual std::unique_ptr< UserDefinedStatePartialInnerBase > astrea::astro::detail::UserDefinedStatePartialInner::add (
    const UserDefinedStatePartialInnerBase & other
) const
```



Implements [*astrea::astro::detail::UserDefinedStatePartialInnerBase::add*](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-add)


<hr>



### function cast\_other 

```C++
inline const T & astrea::astro::detail::UserDefinedStatePartialInner::cast_other (
    const UserDefinedStatePartialInnerBase & other
) const
```




<hr>



### function clone 

```C++
inline virtual std::unique_ptr< UserDefinedStatePartialInnerBase > astrea::astro::detail::UserDefinedStatePartialInner::clone () const
```



Implements [*astrea::astro::detail::UserDefinedStatePartialInnerBase::clone*](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-clone)


<hr>



### function divide 

```C++
inline virtual std::unique_ptr< UserDefinedStatePartialInnerBase > astrea::astro::detail::UserDefinedStatePartialInner::divide (
    const Unitless & scalar
) const
```



Implements [*astrea::astro::detail::UserDefinedStatePartialInnerBase::divide*](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-divide)


<hr>



### function equals 

```C++
inline virtual bool astrea::astro::detail::UserDefinedStatePartialInner::equals (
    const UserDefinedStatePartialInnerBase & other
) const
```



Implements [*astrea::astro::detail::UserDefinedStatePartialInnerBase::equals*](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-equals)


<hr>



### function force\_to\_double\_vector 

```C++
inline virtual std::vector< double > astrea::astro::detail::UserDefinedStatePartialInner::force_to_double_vector () const
```



Implements [*astrea::astro::detail::UserDefinedStatePartialInnerBase::force\_to\_double\_vector*](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-force_to_double_vector)


<hr>



### function from\_double\_vector 

```C++
inline virtual void astrea::astro::detail::UserDefinedStatePartialInner::from_double_vector (
    const std::vector< double > & vec
) 
```



Implements [*astrea::astro::detail::UserDefinedStatePartialInnerBase::from\_double\_vector*](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-from_double_vector)


<hr>



### function get\_name 

```C++
inline virtual std::string astrea::astro::detail::UserDefinedStatePartialInner::get_name () const
```



Implements [*astrea::astro::detail::UserDefinedStatePartialInnerBase::get\_name*](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-get_name)


<hr>



### function get\_ptr [1/2]

```C++
inline virtual const void * astrea::astro::detail::UserDefinedStatePartialInner::get_ptr () const
```



Implements [*astrea::astro::detail::UserDefinedStatePartialInnerBase::get\_ptr*](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-get_ptr-12)


<hr>



### function get\_ptr [2/2]

```C++
inline virtual void * astrea::astro::detail::UserDefinedStatePartialInner::get_ptr () 
```



Implements [*astrea::astro::detail::UserDefinedStatePartialInnerBase::get\_ptr*](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-get_ptr-22)


<hr>



### function inplace\_add 

```C++
inline virtual void astrea::astro::detail::UserDefinedStatePartialInner::inplace_add (
    const UserDefinedStatePartialInnerBase & other
) 
```



Implements [*astrea::astro::detail::UserDefinedStatePartialInnerBase::inplace\_add*](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-inplace_add)


<hr>



### function inplace\_divide 

```C++
inline virtual void astrea::astro::detail::UserDefinedStatePartialInner::inplace_divide (
    const Unitless & scalar
) 
```



Implements [*astrea::astro::detail::UserDefinedStatePartialInnerBase::inplace\_divide*](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-inplace_divide)


<hr>



### function inplace\_multiply 

```C++
inline virtual void astrea::astro::detail::UserDefinedStatePartialInner::inplace_multiply (
    const Unitless & scalar
) 
```



Implements [*astrea::astro::detail::UserDefinedStatePartialInnerBase::inplace\_multiply*](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-inplace_multiply)


<hr>



### function inplace\_subtract 

```C++
inline virtual void astrea::astro::detail::UserDefinedStatePartialInner::inplace_subtract (
    const UserDefinedStatePartialInnerBase & other
) 
```



Implements [*astrea::astro::detail::UserDefinedStatePartialInnerBase::inplace\_subtract*](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-inplace_subtract)


<hr>



### function multiply 

```C++
inline virtual std::unique_ptr< UserDefinedStatePartialInnerBase > astrea::astro::detail::UserDefinedStatePartialInner::multiply (
    const Unitless & scalar
) const
```



Implements [*astrea::astro::detail::UserDefinedStatePartialInnerBase::multiply*](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-multiply)


<hr>



### function multiply\_by\_time 

```C++
inline virtual UserDefinedState astrea::astro::detail::UserDefinedStatePartialInner::multiply_by_time (
    const Time & time
) const
```



Implements [*astrea::astro::detail::UserDefinedStatePartialInnerBase::multiply\_by\_time*](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-multiply_by_time)


<hr>



### function operator= 

```C++
UserDefinedStatePartialInner & astrea::astro::detail::UserDefinedStatePartialInner::operator= (
    const UserDefinedStatePartialInner &
) = delete
```




<hr>



### function operator= 

```C++
UserDefinedStatePartialInner & astrea::astro::detail::UserDefinedStatePartialInner::operator= (
    UserDefinedStatePartialInner &&
) = delete
```




<hr>



### function stream 

```C++
inline virtual std::ostream & astrea::astro::detail::UserDefinedStatePartialInner::stream (
    std::ostream & os
) const
```



Implements [*astrea::astro::detail::UserDefinedStatePartialInnerBase::stream*](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-stream)


<hr>



### function subtract 

```C++
inline virtual std::unique_ptr< UserDefinedStatePartialInnerBase > astrea::astro::detail::UserDefinedStatePartialInner::subtract (
    const UserDefinedStatePartialInnerBase & other
) const
```



Implements [*astrea::astro::detail::UserDefinedStatePartialInnerBase::subtract*](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-subtract)


<hr>



### function type 

```C++
inline virtual const std::type_info & astrea::astro::detail::UserDefinedStatePartialInner::type () const
```



Implements [*astrea::astro::detail::UserDefinedStatePartialInnerBase::type*](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md#function-type)


<hr>
## Public Static Functions Documentation




### function from\_double\_vector\_impl [1/3]

```C++
template<typename U>
static inline void astrea::astro::detail::UserDefinedStatePartialInner::from_double_vector_impl (
    U & value,
    const std::vector< double > & vec
) 
```




<hr>



### function from\_double\_vector\_impl [2/3]

```C++
template<typename U>
static inline void astrea::astro::detail::UserDefinedStatePartialInner::from_double_vector_impl (
    U & value,
    const std::vector< double > & vec
) 
```




<hr>



### function from\_double\_vector\_impl [3/3]

```C++
template<typename U>
static inline void astrea::astro::detail::UserDefinedStatePartialInner::from_double_vector_impl (
    U & value,
    const std::vector< double > & vec
) 
```




<hr>



### function get\_name\_impl [1/2]

```C++
template<typename U>
static inline std::string astrea::astro::detail::UserDefinedStatePartialInner::get_name_impl (
    const U &
) 
```




<hr>



### function get\_name\_impl [2/2]

```C++
template<typename U>
static inline std::string astrea::astro::detail::UserDefinedStatePartialInner::get_name_impl (
    const U & value
) 
```




<hr>



### function multiply\_by\_time\_impl [1/2]

```C++
template<typename U>
static inline UserDefinedState astrea::astro::detail::UserDefinedStatePartialInner::multiply_by_time_impl (
    const U & value,
    const Time & time
) 
```




<hr>



### function multiply\_by\_time\_impl [2/2]

```C++
template<typename U>
static inline UserDefinedState astrea::astro::detail::UserDefinedStatePartialInner::multiply_by_time_impl (
    const U &,
    const Time &
) 
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/UserDefinedStatePartial.hpp`

