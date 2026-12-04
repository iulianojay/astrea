

# Struct astrea::trace::MonteCarloRun



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**trace**](namespaceastrea_1_1trace.md) **>** [**MonteCarloRun**](structastrea_1_1trace_1_1MonteCarloRun.md)



_One fully resolved configuration produced by expand\_monte\_carlo._ 

* `#include <MonteCarlo.hpp>`





















## Public Attributes

| Type | Name |
| ---: | :--- |
|  nlohmann::json | [**config**](#variable-config)  <br>_Complete trace config with the "monte\_carlo" block removed._  |
|  std::size\_t | [**index**](#variable-index)  <br>_Position of this run in the sweep._  |
|  std::vector&lt; std::pair&lt; std::string, nlohmann::json &gt; &gt; | [**parameters**](#variable-parameters)  <br>_Swept (lookup chain, value) pairs for this run._  |












































## Public Attributes Documentation




### variable config 

_Complete trace config with the "monte\_carlo" block removed._ 
```C++
nlohmann::json astrea::trace::MonteCarloRun::config;
```




<hr>



### variable index 

_Position of this run in the sweep._ 
```C++
std::size_t astrea::trace::MonteCarloRun::index;
```




<hr>



### variable parameters 

_Swept (lookup chain, value) pairs for this run._ 
```C++
std::vector<std::pair<std::string, nlohmann::json> > astrea::trace::MonteCarloRun::parameters;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/trace/trace/analysis/MonteCarlo.hpp`

