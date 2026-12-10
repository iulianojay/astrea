

# Class astrea::trace::AccessAnalyzer



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**trace**](namespaceastrea_1_1trace.md) **>** [**AccessAnalyzer**](classastrea_1_1trace_1_1AccessAnalyzer.md)



_Finds access windows between viewers, ground stations, and ground grids._ [More...](#detailed-description)

* `#include <AccessAnalyzer.hpp>`





































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**AccessAnalyzer**](#function-accessanalyzer) (const Time & resolution, const astro::Date & startDate, const astro::Date & endDate, const bool printProgress=false, const Time & edgeTolerance=1.0 \*mp\_units::si::unit\_symbols::ms) <br>_Constructor for_ [_**AccessAnalyzer**_](classastrea_1_1trace_1_1AccessAnalyzer.md) _with specified resolution and date range._ |
|  [**AccessArray**](classastrea_1_1trace_1_1AccessArray.md) | [**find\_accesses**](#function-find_accesses-12) ([**ViewerConstellation**](namespaceastrea_1_1trace.md#typedef-viewerconstellation) & constel, [**GroundArchitecture**](classastrea_1_1trace_1_1GroundArchitecture.md)&lt; astro::planets::Earth &gt; & grounds, const bool includeInternalAccesses=false) <br>_Find accesses between a constellation of viewers and a ground architecture._  |
|  [**AccessArray**](classastrea_1_1trace_1_1AccessArray.md) | [**find\_accesses**](#function-find_accesses-22) ([**ViewerConstellation**](namespaceastrea_1_1trace.md#typedef-viewerconstellation) & constel, [**Grid**](classastrea_1_1trace_1_1Grid.md)&lt; astro::planets::Earth &gt; & grid, const bool includeInternalAccesses=false) <br>_Find accesses between a constellation of viewers and a ground architecture._  |
|  [**AccessArray**](classastrea_1_1trace_1_1AccessArray.md) | [**find\_internal\_accesses**](#function-find_internal_accesses) ([**ViewerConstellation**](namespaceastrea_1_1trace.md#typedef-viewerconstellation) & constel, const bool clearPositionCache=true) <br>_Find accesses between a constellation of viewers._  |
|   | [**~AccessAnalyzer**](#function-accessanalyzer) () = default<br>_Destructor for_ [_**AccessAnalyzer**_](classastrea_1_1trace_1_1AccessAnalyzer.md) _._ |




























## Detailed Description


Every visibility constraint (each field of view, and the Earth blocking the line of sight) reports a signed angular margin that is non-negative when the target is visible. The geometry is sampled every resolution step h; each visibility change is then located between samples by root finding on the margin, interpolating the sampled positions and sensor pointings with cubic Lagrange polynomials.


Precision, with h the resolution and eps the edge tolerance:
* Each reported edge is within eps of where the interpolated margin crosses zero. The interpolation error shrinks as h^4 (metres for LEO at minute-scale steps); error in the propagated ephemeris itself adds to it.
* An access (or loss of access) lasting at least h always contains a sample, so it is never missed.
* A shorter one that falls entirely between two samples is found whenever the margin, oriented so that the current state is positive, is convex over the surrounding four samples (e.g. a single pass across a field of view). The secant lines of the neighbouring steps then bound the margin from below, so the search always runs; it then golden-section searches the step down to a bracket of 2 eps, by which point a sample lies within about 0.76 eps of the margin's peak. Under convexity, the longest access that can be missed is therefore about 1.5 eps.
* Where the margin is not convex over those samples (it changes curvature within three steps, e.g. a target grazing the corner of a rectangular field of view), an access shorter than h can be missed. The worst case is just under h, so reduce the resolution to bound it.
* Within the first and last steps of the analysis window, interpolated samples are added until the step without a neighbour is shorter than eps, so the same bounds hold up to eps from either end.
* For grids, the satellite footprint used to cull ground points is padded by half the largest ground-track motion per step, so the sample nearest to any between-sample access is still evaluated.




Choosing the resolution: the margin stays convex over three steps while h is short compared with the footprint crossing time T\_c = R\_E rho / v\_g, where rho = asin(r / R\_E sin(theta)) - theta is the footprint's Earth central angle for a nadir cone of half-angle theta at radius r, and v\_g is the ground-track speed (use the narrowest footprint dimension for other sensors). In LEO benchmarks against brute-force truth, steps up to 2 T\_c found essentially every access (misses were sub-second grazes) with millisecond-level edges; between 2 and 4 T\_c, 70-98% of windows were found; beyond that, most accesses shorter than h were lost. See the Trace documentation for the measurements. 


    
## Public Functions Documentation




### function AccessAnalyzer 

_Constructor for_ [_**AccessAnalyzer**_](classastrea_1_1trace_1_1AccessAnalyzer.md) _with specified resolution and date range._
```C++
inline astrea::trace::AccessAnalyzer::AccessAnalyzer (
    const Time & resolution,
    const astro::Date & startDate,
    const astro::Date & endDate,
    const bool printProgress=false,
    const Time & edgeTolerance=1.0 *mp_units::si::unit_symbols::ms
) 
```



Geometry is sampled every resolution step, and each access window edge is then refined between samples to within edgeTolerance, so a coarse resolution still yields precise windows. Accesses (and gaps) shorter than a step are also recovered wherever the visibility margin is convex around them over the neighbouring samples.




**Parameters:**


* `resolution` The time resolution for access calculations. 
* `startDate` The start date for the analysis. 
* `endDate` The end date for the analysis. 
* `printProgress` Flag indicating whether to print progress during calculations. 
* `edgeTolerance` Maximum error of each refined access window edge. 




        

<hr>



### function find\_accesses [1/2]

_Find accesses between a constellation of viewers and a ground architecture._ 
```C++
AccessArray astrea::trace::AccessAnalyzer::find_accesses (
    ViewerConstellation & constel,
    GroundArchitecture < astro::planets::Earth > & grounds,
    const bool includeInternalAccesses=false
) 
```





**Parameters:**


* `constel` The constellation of viewers. 
* `grounds` The ground architecture containing ground stations. 
* `resolution` The time resolution for access calculations. 
* `startDate` The start date for the analysis. 
* `endDate` The end date for the analysis. 
* `sys` The astrodynamics system used for calculations. 



**Returns:**

[**AccessArray**](classastrea_1_1trace_1_1AccessArray.md) A collection of accesses between viewers and ground stations. 





        

<hr>



### function find\_accesses [2/2]

_Find accesses between a constellation of viewers and a ground architecture._ 
```C++
AccessArray astrea::trace::AccessAnalyzer::find_accesses (
    ViewerConstellation & constel,
    Grid < astro::planets::Earth > & grid,
    const bool includeInternalAccesses=false
) 
```





**Parameters:**


* `constel` The constellation of viewers. 
* `grid` The grid containing ground points. 



**Returns:**

[**AccessArray**](classastrea_1_1trace_1_1AccessArray.md) A collection of accesses between viewers and ground stations. 





        

<hr>



### function find\_internal\_accesses 

_Find accesses between a constellation of viewers._ 
```C++
AccessArray astrea::trace::AccessAnalyzer::find_internal_accesses (
    ViewerConstellation & constel,
    const bool clearPositionCache=true
) 
```





**Parameters:**


* `constel` The constellation of viewers. 
* `sys` The astrodynamics system used for calculations. 



**Returns:**

[**AccessArray**](classastrea_1_1trace_1_1AccessArray.md) A collection of accesses between viewers. 





        

<hr>



### function ~AccessAnalyzer 

_Destructor for_ [_**AccessAnalyzer**_](classastrea_1_1trace_1_1AccessAnalyzer.md) _._
```C++
astrea::trace::AccessAnalyzer::~AccessAnalyzer () = default
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/trace/trace/analysis/AccessAnalyzer.hpp`

