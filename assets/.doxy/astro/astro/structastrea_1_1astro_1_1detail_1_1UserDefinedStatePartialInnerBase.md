

# Struct astrea::astro::detail::UserDefinedStatePartialInnerBase



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**detail**](namespaceastrea_1_1astro_1_1detail.md) **>** [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md)



_Base class for type-erased user-defined state partial implementations._ 

* `#include <UserDefinedStatePartial.hpp>`





Inherited by the following classes: [astrea::astro::detail::UserDefinedStatePartialInner](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInner.md)
































## Public Functions

| Type | Name |
| ---: | :--- |
| virtual std::unique\_ptr&lt; [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) &gt; | [**add**](#function-add) (const [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) & other) const = 0<br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) &gt; | [**clone**](#function-clone) () const = 0<br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) &gt; | [**divide**](#function-divide) (const Unitless & scalar) const = 0<br> |
| virtual bool | [**equals**](#function-equals) (const [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) & other) const = 0<br> |
| virtual std::vector&lt; double &gt; | [**force\_to\_double\_vector**](#function-force_to_double_vector) () const = 0<br> |
| virtual void | [**from\_double\_vector**](#function-from_double_vector) (const std::vector&lt; double &gt; & vec) = 0<br> |
| virtual std::string | [**get\_name**](#function-get_name) () const = 0<br> |
| virtual const void \* | [**get\_ptr**](#function-get_ptr-12) () const = 0<br> |
| virtual void \* | [**get\_ptr**](#function-get_ptr-22) () = 0<br> |
| virtual void | [**inplace\_add**](#function-inplace_add) (const [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) & other) = 0<br> |
| virtual void | [**inplace\_divide**](#function-inplace_divide) (const Unitless & scalar) = 0<br> |
| virtual void | [**inplace\_multiply**](#function-inplace_multiply) (const Unitless & scalar) = 0<br> |
| virtual void | [**inplace\_subtract**](#function-inplace_subtract) (const [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) & other) = 0<br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) &gt; | [**multiply**](#function-multiply) (const Unitless & scalar) const = 0<br> |
| virtual [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) | [**multiply\_by\_time**](#function-multiply_by_time) (const Time & time) const = 0<br> |
| virtual std::ostream & | [**stream**](#function-stream) (std::ostream & os) const = 0<br> |
| virtual std::unique\_ptr&lt; [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) &gt; | [**subtract**](#function-subtract) (const [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) & other) const = 0<br> |
| virtual const std::type\_info & | [**type**](#function-type) () const = 0<br> |
| virtual  | [**~UserDefinedStatePartialInnerBase**](#function-userdefinedstatepartialinnerbase) () <br> |




























## Public Functions Documentation




### function add 

```C++
virtual std::unique_ptr< UserDefinedStatePartialInnerBase > astrea::astro::detail::UserDefinedStatePartialInnerBase::add (
    const UserDefinedStatePartialInnerBase & other
) const = 0
```




<hr>



### function clone 

```C++
virtual std::unique_ptr< UserDefinedStatePartialInnerBase > astrea::astro::detail::UserDefinedStatePartialInnerBase::clone () const = 0
```




<hr>



### function divide 

```C++
virtual std::unique_ptr< UserDefinedStatePartialInnerBase > astrea::astro::detail::UserDefinedStatePartialInnerBase::divide (
    const Unitless & scalar
) const = 0
```




<hr>



### function equals 

```C++
virtual bool astrea::astro::detail::UserDefinedStatePartialInnerBase::equals (
    const UserDefinedStatePartialInnerBase & other
) const = 0
```




<hr>



### function force\_to\_double\_vector 

```C++
virtual std::vector< double > astrea::astro::detail::UserDefinedStatePartialInnerBase::force_to_double_vector () const = 0
```




<hr>



### function from\_double\_vector 

```C++
virtual void astrea::astro::detail::UserDefinedStatePartialInnerBase::from_double_vector (
    const std::vector< double > & vec
) = 0
```




<hr>



### function get\_name 

```C++
virtual std::string astrea::astro::detail::UserDefinedStatePartialInnerBase::get_name () const = 0
```




<hr>



### function get\_ptr [1/2]

```C++
virtual const void * astrea::astro::detail::UserDefinedStatePartialInnerBase::get_ptr () const = 0
```




<hr>



### function get\_ptr [2/2]

```C++
virtual void * astrea::astro::detail::UserDefinedStatePartialInnerBase::get_ptr () = 0
```




<hr>



### function inplace\_add 

```C++
virtual void astrea::astro::detail::UserDefinedStatePartialInnerBase::inplace_add (
    const UserDefinedStatePartialInnerBase & other
) = 0
```




<hr>



### function inplace\_divide 

```C++
virtual void astrea::astro::detail::UserDefinedStatePartialInnerBase::inplace_divide (
    const Unitless & scalar
) = 0
```




<hr>



### function inplace\_multiply 

```C++
virtual void astrea::astro::detail::UserDefinedStatePartialInnerBase::inplace_multiply (
    const Unitless & scalar
) = 0
```




<hr>



### function inplace\_subtract 

```C++
virtual void astrea::astro::detail::UserDefinedStatePartialInnerBase::inplace_subtract (
    const UserDefinedStatePartialInnerBase & other
) = 0
```




<hr>



### function multiply 

```C++
virtual std::unique_ptr< UserDefinedStatePartialInnerBase > astrea::astro::detail::UserDefinedStatePartialInnerBase::multiply (
    const Unitless & scalar
) const = 0
```




<hr>



### function multiply\_by\_time 

```C++
virtual UserDefinedState astrea::astro::detail::UserDefinedStatePartialInnerBase::multiply_by_time (
    const Time & time
) const = 0
```




<hr>



### function stream 

```C++
virtual std::ostream & astrea::astro::detail::UserDefinedStatePartialInnerBase::stream (
    std::ostream & os
) const = 0
```




<hr>



### function subtract 

```C++
virtual std::unique_ptr< UserDefinedStatePartialInnerBase > astrea::astro::detail::UserDefinedStatePartialInnerBase::subtract (
    const UserDefinedStatePartialInnerBase & other
) const = 0
```




<hr>



### function type 

```C++
virtual const std::type_info & astrea::astro::detail::UserDefinedStatePartialInnerBase::type () const = 0
```




<hr>



### function ~UserDefinedStatePartialInnerBase 

```C++
inline virtual astrea::astro::detail::UserDefinedStatePartialInnerBase::~UserDefinedStatePartialInnerBase () 
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/UserDefinedStatePartial.hpp`

