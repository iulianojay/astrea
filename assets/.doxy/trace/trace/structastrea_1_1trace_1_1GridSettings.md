

# Struct astrea::trace::GridSettings



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**trace**](namespaceastrea_1_1trace.md) **>** [**GridSettings**](structastrea_1_1trace_1_1GridSettings.md)


























## Public Attributes

| Type | Name |
| ---: | :--- |
|  std::optional&lt; [**LatRange**](namespaceastrea_1_1trace.md#typedef-latrange) &gt; | [**latRange**](#variable-latrange)  <br>_Latitude range of the grid; optional when a region is given._  |
|  std::optional&lt; [**LonRange**](namespaceastrea_1_1trace.md#typedef-lonrange) &gt; | [**lonRange**](#variable-lonrange)  <br>_Longitude range of the grid; optional when a region is given._  |
|  [**GeoRegion**](classastrea_1_1trace_1_1GeoRegion.md) | [**region**](#variable-region)  <br>_Countries and oceans to cover; empty for a rectangular grid._  |
|  Angle | [**spacing**](#variable-spacing)  <br>_Spacing of the grid points._  |
|  [**GridType**](namespaceastrea_1_1trace.md#enum-gridtype) | [**type**](#variable-type)   = `GridType::UNIFORM`<br>[_**Grid**_](classastrea_1_1trace_1_1Grid.md) _generation algorithm._ |
|  Unitless | [**weight**](#variable-weight)   = `0.0 \* mp\_units::one`<br>_Weighting factor for weighted grid types._  |
















## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**GridSettings**](#function-gridsettings-12) () = default<br> |
|   | [**GridSettings**](#function-gridsettings-22) (const nlohmann::json & json) <br> |




























## Public Attributes Documentation




### variable latRange 

_Latitude range of the grid; optional when a region is given._ 
```C++
std::optional<LatRange> astrea::trace::GridSettings::latRange;
```




<hr>



### variable lonRange 

_Longitude range of the grid; optional when a region is given._ 
```C++
std::optional<LonRange> astrea::trace::GridSettings::lonRange;
```




<hr>



### variable region 

_Countries and oceans to cover; empty for a rectangular grid._ 
```C++
GeoRegion astrea::trace::GridSettings::region;
```




<hr>



### variable spacing 

_Spacing of the grid points._ 
```C++
Angle astrea::trace::GridSettings::spacing;
```




<hr>



### variable type 

[_**Grid**_](classastrea_1_1trace_1_1Grid.md) _generation algorithm._
```C++
GridType astrea::trace::GridSettings::type;
```




<hr>



### variable weight 

_Weighting factor for weighted grid types._ 
```C++
Unitless astrea::trace::GridSettings::weight;
```




<hr>
## Public Functions Documentation




### function GridSettings [1/2]

```C++
astrea::trace::GridSettings::GridSettings () = default
```




<hr>



### function GridSettings [2/2]

```C++
inline astrea::trace::GridSettings::GridSettings (
    const nlohmann::json & json
) 
```



A grid is either a latitude/longitude box ("lat\_range\_deg" and "lon\_range\_deg"), or a region given by "country" and/or "ocean", each a name or a list of names, e.g. "country": ["Brazil", "Argentina"]. With a region, the ranges are optional and limit the grid to part of it. "type" is any grid type ("uniform", "equal\_area", "weighted\_ns", "weighted\_ew"); "weight" applies to the weighted types. 


        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/trace/trace/analysis/TraceConfig.hpp`

