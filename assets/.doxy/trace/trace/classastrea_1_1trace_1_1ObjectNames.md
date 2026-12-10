

# Class astrea::trace::ObjectNames



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**trace**](namespaceastrea_1_1trace.md) **>** [**ObjectNames**](classastrea_1_1trace_1_1ObjectNames.md)



_Names of every satellite and ground object, by ID, for labelling database records._ [More...](#detailed-description)

* `#include <output.hpp>`





































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ObjectNames**](#function-objectnames) (const astro::Constellation&lt; T &gt; & satellites, const U & grounds) <br> |
|  const std::string & | [**operator()**](#function-operator) (const std::size\_t id) const<br> |




























## Detailed Description


Built once per save, since looking each name up by scanning the constellation and grid is quadratic in the number of objects. Unnamed satellites are labelled "SAT-&lt;id&gt;", and IDs that are not found "Not Found :(". 


    
## Public Functions Documentation




### function ObjectNames 

```C++
template<typename T, typename U>
inline astrea::trace::ObjectNames::ObjectNames (
    const astro::Constellation< T > & satellites,
    const U & grounds
) 
```




<hr>



### function operator() 

```C++
inline const std::string & astrea::trace::ObjectNames::operator() (
    const std::size_t id
) const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/trace/trace/io/output.hpp`

