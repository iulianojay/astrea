

# Class astrea::trace::GeoRegion



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**trace**](namespaceastrea_1_1trace.md) **>** [**GeoRegion**](classastrea_1_1trace_1_1GeoRegion.md)



_A region of the Earth's surface bounded by one or more polygons in geodetic latitude/longitude._ [More...](#detailed-description)

* `#include <GeoRegion.hpp>`

















## Public Types

| Type | Name |
| ---: | :--- |
| typedef std::vector&lt; [**Ring**](classastrea_1_1trace_1_1GeoRegion.md#typedef-ring) &gt; | [**Polygon**](#typedef-polygon)  <br>_An outer ring followed by any holes._  |
| typedef std::vector&lt; std::pair&lt; double, double &gt; &gt; | [**Ring**](#typedef-ring)  <br>_A closed ring of (longitude, latitude) vertices in degrees._  |




















## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**GeoRegion**](#function-georegion-12) () = default<br>_Construct an empty region, which contains no points._  |
|   | [**GeoRegion**](#function-georegion-22) (std::vector&lt; [**Polygon**](classastrea_1_1trace_1_1GeoRegion.md#typedef-polygon) &gt; polygons, std::string name) <br>_Construct a region from polygons._  |
|  bool | [**contains**](#function-contains) (const Angle & latitude, const Angle & longitude) const<br>_Check whether a point lies inside the region._  |
|  bool | [**empty**](#function-empty) () const<br>_Whether the region has no polygons._  |
|  const std::string & | [**get\_name**](#function-get_name) () const<br>_Name of the region._  |
|  [**LatRange**](namespaceastrea_1_1trace.md#typedef-latrange) | [**lat\_bounds**](#function-lat_bounds) () const<br>_Latitude extent of the region._  |
|  [**LonRange**](namespaceastrea_1_1trace.md#typedef-lonrange) | [**lon\_bounds**](#function-lon_bounds) () const<br>_Longitude extent of the region. Regions crossing the antimeridian span the full [-180, 180] range._  |
|  [**GeoRegion**](classastrea_1_1trace_1_1GeoRegion.md#function-georegion-12) & | [**operator\|=**](#function-operator) (const [**GeoRegion**](classastrea_1_1trace_1_1GeoRegion.md#function-georegion-12) & other) <br>_Add another region to this one, so that this region contains the points of both._  |


## Public Static Functions

| Type | Name |
| ---: | :--- |
|  [**GeoRegion**](classastrea_1_1trace_1_1GeoRegion.md#function-georegion-12) | [**country**](#function-country) (const std::string & name) <br>_Look up a country by name in the bundled Natural Earth data._  |
|  [**GeoRegion**](classastrea_1_1trace_1_1GeoRegion.md#function-georegion-12) | [**from\_geojson**](#function-from_geojson) (const nlohmann::json & geometry, std::string name) <br>_Build a region from a GeoJSON_ [_**Polygon**_](classastrea_1_1trace_1_1GeoRegion.md#typedef-polygon) _or MultiPolygon geometry._ |
|  [**GeoRegion**](classastrea_1_1trace_1_1GeoRegion.md#function-georegion-12) | [**ocean**](#function-ocean) (const std::string & name) <br>_Look up an ocean or sea by name in the bundled Natural Earth data, ignoring case._  |


























## Detailed Description


Polygons are treated as planar in longitude/latitude, which matches how Natural Earth and GeoJSON data are drawn: features crossing the antimeridian are split into parts on either side of it, and polar caps close along +/-90 deg. Each polygon holds an outer ring followed by any holes, combined with the even-odd rule, and a point is in the region if it lies in any of its polygons.


Named countries and oceans are looked up in the bundled Natural Earth 1:110m data (see data/natural\_earth). 


    
## Public Types Documentation




### typedef Polygon 

_An outer ring followed by any holes._ 
```C++
using astrea::trace::GeoRegion::Polygon =  std::vector<Ring>;
```




<hr>



### typedef Ring 

_A closed ring of (longitude, latitude) vertices in degrees._ 
```C++
using astrea::trace::GeoRegion::Ring =  std::vector<std::pair<double, double>>;
```




<hr>
## Public Functions Documentation




### function GeoRegion [1/2]

_Construct an empty region, which contains no points._ 
```C++
astrea::trace::GeoRegion::GeoRegion () = default
```




<hr>



### function GeoRegion [2/2]

_Construct a region from polygons._ 
```C++
astrea::trace::GeoRegion::GeoRegion (
    std::vector< Polygon > polygons,
    std::string name
) 
```





**Parameters:**


* `polygons` Polygons in (longitude, latitude) degrees; each is an outer ring followed by any holes. 
* `name` Human-readable name of the region. 



**Exception:**


* `std::invalid_argument` If any ring has fewer than three vertices or a coordinate is out of range. 




        

<hr>



### function contains 

_Check whether a point lies inside the region._ 
```C++
bool astrea::trace::GeoRegion::contains (
    const Angle & latitude,
    const Angle & longitude
) const
```





**Parameters:**


* `latitude` Geodetic latitude of the point. 
* `longitude` Longitude of the point; any value is wrapped into [-180, 180). 



**Returns:**

true If the point is inside the region. 





        

<hr>



### function empty 

_Whether the region has no polygons._ 
```C++
inline bool astrea::trace::GeoRegion::empty () const
```





**Returns:**

true If the region is empty. 





        

<hr>



### function get\_name 

_Name of the region._ 
```C++
inline const std::string & astrea::trace::GeoRegion::get_name () const
```





**Returns:**

const std::string& The name. 





        

<hr>



### function lat\_bounds 

_Latitude extent of the region._ 
```C++
LatRange astrea::trace::GeoRegion::lat_bounds () const
```





**Returns:**

[**LatRange**](namespaceastrea_1_1trace.md#typedef-latrange) (minimum, maximum) latitude. 




**Exception:**


* `std::logic_error` If the region is empty. 




        

<hr>



### function lon\_bounds 

_Longitude extent of the region. Regions crossing the antimeridian span the full [-180, 180] range._ 
```C++
LonRange astrea::trace::GeoRegion::lon_bounds () const
```





**Returns:**

[**LonRange**](namespaceastrea_1_1trace.md#typedef-lonrange) (minimum, maximum) longitude. 




**Exception:**


* `std::logic_error` If the region is empty. 




        

<hr>



### function operator\|= 

_Add another region to this one, so that this region contains the points of both._ 
```C++
GeoRegion & astrea::trace::GeoRegion::operator|= (
    const GeoRegion & other
) 
```





**Parameters:**


* `other` The region to add. 



**Returns:**

[**GeoRegion**](classastrea_1_1trace_1_1GeoRegion.md)& This region. 





        

<hr>
## Public Static Functions Documentation




### function country 

_Look up a country by name in the bundled Natural Earth data._ 
```C++
static GeoRegion astrea::trace::GeoRegion::country (
    const std::string & name
) 
```



Matches the country's short name, long name, administrative name, or ISO 3166-1 alpha-3 code, ignoring case, e.g. "Brazil", "united states of america" or "BRA".




**Parameters:**


* `name` The country to find. 



**Returns:**

[**GeoRegion**](classastrea_1_1trace_1_1GeoRegion.md) The country's boundary. 




**Exception:**


* `std::invalid_argument` If no country matches, listing near matches. 




        

<hr>



### function from\_geojson 

_Build a region from a GeoJSON_ [_**Polygon**_](classastrea_1_1trace_1_1GeoRegion.md#typedef-polygon) _or MultiPolygon geometry._
```C++
static GeoRegion astrea::trace::GeoRegion::from_geojson (
    const nlohmann::json & geometry,
    std::string name
) 
```





**Parameters:**


* `geometry` A GeoJSON geometry object. 
* `name` Human-readable name of the region. 



**Returns:**

[**GeoRegion**](classastrea_1_1trace_1_1GeoRegion.md) The region. 




**Exception:**


* `std::invalid_argument` If the geometry is not a [**Polygon**](classastrea_1_1trace_1_1GeoRegion.md#typedef-polygon) or MultiPolygon. 




        

<hr>



### function ocean 

_Look up an ocean or sea by name in the bundled Natural Earth data, ignoring case._ 
```C++
static GeoRegion astrea::trace::GeoRegion::ocean (
    const std::string & name
) 
```



Examples: "North Atlantic Ocean", "Indian Ocean", "Mediterranean Sea", "Gulf of Mexico".




**Parameters:**


* `name` The ocean or sea to find. 



**Returns:**

[**GeoRegion**](classastrea_1_1trace_1_1GeoRegion.md) The ocean's boundary. 




**Exception:**


* `std::invalid_argument` If no ocean or sea matches, listing near matches. 




        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/trace/trace/platforms/ground/GeoRegion.hpp`

