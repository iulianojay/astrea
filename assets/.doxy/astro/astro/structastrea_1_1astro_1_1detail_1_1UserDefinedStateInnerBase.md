

# Struct astrea::astro::detail::UserDefinedStateInnerBase



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**detail**](namespaceastrea_1_1astro_1_1detail.md) **>** [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md)



_Base class for type-erased user-defined state implementations._ 

* `#include <UserDefinedState.hpp>`





Inherited by the following classes: [astrea::astro::detail::UserDefinedStateInner](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInner.md)
































## Public Functions

| Type | Name |
| ---: | :--- |
| virtual std::unique\_ptr&lt; [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) &gt; | [**add**](#function-add) (const [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) & other) const = 0<br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) &gt; | [**clone**](#function-clone) () const = 0<br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) &gt; | [**divide**](#function-divide) (const Unitless & scalar) const = 0<br> |
| virtual [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) | [**divide\_by\_time**](#function-divide_by_time) (const Time & divisor) const = 0<br> |
| virtual bool | [**equals**](#function-equals) (const [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) & other) const = 0<br> |
| virtual std::vector&lt; double &gt; | [**force\_to\_double\_vector**](#function-force_to_double_vector) () const = 0<br> |
| virtual void | [**from\_double\_vector**](#function-from_double_vector) (const std::vector&lt; double &gt; & vec) = 0<br> |
| virtual std::string | [**get\_name**](#function-get_name) () const = 0<br> |
| virtual const void \* | [**get\_ptr**](#function-get_ptr-12) () const = 0<br> |
| virtual void \* | [**get\_ptr**](#function-get_ptr-22) () = 0<br> |
| virtual void | [**inplace\_add**](#function-inplace_add) (const [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) & other) = 0<br> |
| virtual void | [**inplace\_divide**](#function-inplace_divide) (const Unitless & scalar) = 0<br> |
| virtual void | [**inplace\_multiply**](#function-inplace_multiply) (const Unitless & scalar) = 0<br> |
| virtual void | [**inplace\_subtract**](#function-inplace_subtract) (const [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) & other) = 0<br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) &gt; | [**multiply**](#function-multiply) (const Unitless & scalar) const = 0<br> |
| virtual std::ostream & | [**stream**](#function-stream) (std::ostream & os) const = 0<br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) &gt; | [**subtract**](#function-subtract) (const [**UserDefinedStateInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStateInnerBase.md) & other) const = 0<br> |
| virtual const std::type\_info & | [**type**](#function-type) () const = 0<br> |
| virtual  | [**~UserDefinedStateInnerBase**](#function-userdefinedstateinnerbase) () <br> |




























## Public Functions Documentation




### function add 

```C++
virtual std::unique_ptr< UserDefinedStateInnerBase > astrea::astro::detail::UserDefinedStateInnerBase::add (
    const UserDefinedStateInnerBase & other
) const = 0
```




<hr>



### function clone 

```C++
virtual std::unique_ptr< UserDefinedStateInnerBase > astrea::astro::detail::UserDefinedStateInnerBase::clone () const = 0
```




<hr>



### function divide 

```C++
virtual std::unique_ptr< UserDefinedStateInnerBase > astrea::astro::detail::UserDefinedStateInnerBase::divide (
    const Unitless & scalar
) const = 0
```




<hr>



### function divide\_by\_time 

```C++
virtual UserDefinedStatePartial astrea::astro::detail::UserDefinedStateInnerBase::divide_by_time (
    const Time & divisor
) const = 0
```




<hr>



### function equals 

```C++
virtual bool astrea::astro::detail::UserDefinedStateInnerBase::equals (
    const UserDefinedStateInnerBase & other
) const = 0
```




<hr>



### function force\_to\_double\_vector 

```C++
virtual std::vector< double > astrea::astro::detail::UserDefinedStateInnerBase::force_to_double_vector () const = 0
```




<hr>



### function from\_double\_vector 

```C++
virtual void astrea::astro::detail::UserDefinedStateInnerBase::from_double_vector (
    const std::vector< double > & vec
) = 0
```




<hr>



### function get\_name 

```C++
virtual std::string astrea::astro::detail::UserDefinedStateInnerBase::get_name () const = 0
```




<hr>



### function get\_ptr [1/2]

```C++
virtual const void * astrea::astro::detail::UserDefinedStateInnerBase::get_ptr () const = 0
```




<hr>



### function get\_ptr [2/2]

```C++
virtual void * astrea::astro::detail::UserDefinedStateInnerBase::get_ptr () = 0
```




<hr>



### function inplace\_add 

```C++
virtual void astrea::astro::detail::UserDefinedStateInnerBase::inplace_add (
    const UserDefinedStateInnerBase & other
) = 0
```




<hr>



### function inplace\_divide 

```C++
virtual void astrea::astro::detail::UserDefinedStateInnerBase::inplace_divide (
    const Unitless & scalar
) = 0
```




<hr>



### function inplace\_multiply 

```C++
virtual void astrea::astro::detail::UserDefinedStateInnerBase::inplace_multiply (
    const Unitless & scalar
) = 0
```




<hr>



### function inplace\_subtract 

```C++
virtual void astrea::astro::detail::UserDefinedStateInnerBase::inplace_subtract (
    const UserDefinedStateInnerBase & other
) = 0
```




<hr>



### function multiply 

```C++
virtual std::unique_ptr< UserDefinedStateInnerBase > astrea::astro::detail::UserDefinedStateInnerBase::multiply (
    const Unitless & scalar
) const = 0
```




<hr>



### function stream 

```C++
virtual std::ostream & astrea::astro::detail::UserDefinedStateInnerBase::stream (
    std::ostream & os
) const = 0
```




<hr>



### function subtract 

```C++
virtual std::unique_ptr< UserDefinedStateInnerBase > astrea::astro::detail::UserDefinedStateInnerBase::subtract (
    const UserDefinedStateInnerBase & other
) const = 0
```




<hr>



### function type 

```C++
virtual const std::type_info & astrea::astro::detail::UserDefinedStateInnerBase::type () const = 0
```




<hr>



### function ~UserDefinedStateInnerBase 

```C++
inline virtual astrea::astro::detail::UserDefinedStateInnerBase::~UserDefinedStateInnerBase () 
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/UserDefinedState.hpp`

