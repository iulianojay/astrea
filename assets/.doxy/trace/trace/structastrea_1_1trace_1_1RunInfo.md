

# Struct astrea::trace::RunInfo



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**trace**](namespaceastrea_1_1trace.md) **>** [**RunInfo**](structastrea_1_1trace_1_1RunInfo.md)



_Identifies one run of an analysis in its results database._ 

* `#include <analysis.hpp>`





















## Public Attributes

| Type | Name |
| ---: | :--- |
|  nlohmann::json | [**config**](#variable-config)  <br>_The complete configuration of the run, as given._  |
|  int | [**index**](#variable-index)   = `0`<br>_Run number; 0 for an analysis without a sweep._  |
|  nlohmann::json | [**parameters**](#variable-parameters)   = `nlohmann::json::object()`<br>_Swept lookup chains and their values for this run._  |
|  bool | [**plotRun**](#variable-plotrun)   = `true`<br>_Whether to plot this run's maps when plotting is enabled._  |












































## Public Attributes Documentation




### variable config 

_The complete configuration of the run, as given._ 
```C++
nlohmann::json astrea::trace::RunInfo::config;
```




<hr>



### variable index 

_Run number; 0 for an analysis without a sweep._ 
```C++
int astrea::trace::RunInfo::index;
```




<hr>



### variable parameters 

_Swept lookup chains and their values for this run._ 
```C++
nlohmann::json astrea::trace::RunInfo::parameters;
```




<hr>



### variable plotRun 

_Whether to plot this run's maps when plotting is enabled._ 
```C++
bool astrea::trace::RunInfo::plotRun;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/trace/trace/analysis/analysis.hpp`

