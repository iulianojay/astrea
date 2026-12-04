

# Namespace astrea::trace



[**Namespace List**](namespaces.md) **>** [**astrea**](namespaceastrea.md) **>** [**trace**](namespaceastrea_1_1trace.md)


















## Namespaces

| Type | Name |
| ---: | :--- |
| namespace | [**plotting**](namespaceastrea_1_1trace_1_1plotting.md) <br> |


## Classes

| Type | Name |
| ---: | :--- |
| class | [**AccessAnalyzer**](classastrea_1_1trace_1_1AccessAnalyzer.md) <br> |
| class | [**AccessArray**](classastrea_1_1trace_1_1AccessArray.md) <br>_Represents a collection of access times indexed by sender and receiver IDs. This class provides methods to manipulate and query access times for different sender-receiver pairs._  |
| struct | [**AccessInfo**](structastrea_1_1trace_1_1AccessInfo.md) <br> |
| struct | [**AccessMetricsRecord**](structastrea_1_1trace_1_1AccessMetricsRecord.md) <br> |
| class | [**AccessObject**](classastrea_1_1trace_1_1AccessObject.md) <br>_Base class for objects that can visually access other objects._  |
| struct | [**AccessStats**](structastrea_1_1trace_1_1AccessStats.md) <br>_The_ [_**AccessStats**_](structastrea_1_1trace_1_1AccessStats.md) _struct represents statistics for access times based on an_[_**AccessArray**_](classastrea_1_1trace_1_1AccessArray.md) _._ |
| struct | [**AnalysisResult**](structastrea_1_1trace_1_1AnalysisResult.md) <br>_Aggregated results returned by run\_trace\_analysis._  |
| struct | [**AnalysisSettings**](structastrea_1_1trace_1_1AnalysisSettings.md) <br> |
| class | [**Antenna**](classastrea_1_1trace_1_1Antenna.md) <br>_Represents an antenna with properties such as diameter, efficiency, frequency, and power._  |
| class | [**AntennaParameters**](classastrea_1_1trace_1_1AntennaParameters.md) <br>_Class for storing and managing antenna parameters._  |
| class | [**CircularFieldOfView**](classastrea_1_1trace_1_1CircularFieldOfView.md) <br>_Circular field of view implementation._  |
| struct | [**ConstellationSettings**](structastrea_1_1trace_1_1ConstellationSettings.md) <br> |
| class | [**DatabaseOutputManager**](classastrea_1_1trace_1_1DatabaseOutputManager.md) <br>_A class for managing database output operations with a single database instance._  |
| class | [**FieldOfView**](classastrea_1_1trace_1_1FieldOfView.md) <br>_Base class for Field of View (FoV) representations._  |
| class | [**FoldsOfCoverage**](classastrea_1_1trace_1_1FoldsOfCoverage.md) <br>_The_ [_**FoldsOfCoverage**_](classastrea_1_1trace_1_1FoldsOfCoverage.md) _class represents the folds of coverage (simultaneous accesses) for each receiver ID over time._ |
| struct | [**FoldsRecord**](structastrea_1_1trace_1_1FoldsRecord.md) <br> |
| class | [**GeoRegion**](classastrea_1_1trace_1_1GeoRegion.md) <br>_A region of the Earth's surface bounded by one or more polygons in geodetic latitude/longitude._  |
| struct | [**GeographicBin**](structastrea_1_1trace_1_1GeographicBin.md) <br>_Geographic bin for spatial partitioning._  |
| class | [**Grid**](classastrea_1_1trace_1_1Grid.md) &lt;\_body\_&gt;<br>_Class representing a grid of ground points on the surface of a celestial body._  |
| struct | [**GridSettings**](structastrea_1_1trace_1_1GridSettings.md) <br> |
| class | [**GroundArchitecture**](classastrea_1_1trace_1_1GroundArchitecture.md) &lt;\_body\_&gt;<br>_A collection of ground stations on the surface of a celestial body._  |
| struct | [**GroundLocationRecord**](structastrea_1_1trace_1_1GroundLocationRecord.md) <br> |
| class | [**GroundPoint**](classastrea_1_1trace_1_1GroundPoint.md) &lt;\_body\_&gt;<br>_Represents a point on the surface of a celestial body with latitude, longitude, and altitude._  |
| struct | [**GroundSettings**](structastrea_1_1trace_1_1GroundSettings.md) <br> |
| class | [**GroundStation**](classastrea_1_1trace_1_1GroundStation.md) &lt;\_body\_&gt;<br>_Ground station on the surface of a celestial body, with sensors._  |
| struct | [**GroundTrackRecord**](structastrea_1_1trace_1_1GroundTrackRecord.md) <br> |
| struct | [**HyperStats**](structastrea_1_1trace_1_1HyperStats.md) &lt;class T&gt;<br>_The_ [_**HyperStats**_](structastrea_1_1trace_1_1HyperStats.md) _struct represents statistics of statistics, allowing for the calculation of statistics on a vector of_[_**Stats&lt;T&gt;**_](structastrea_1_1trace_1_1Stats.md) _._ |
| struct | [**IdPair**](structastrea_1_1trace_1_1IdPair.md) <br>_Represents a pair of IDs for sender and receiver._  |
| struct | [**MonteCarloRun**](structastrea_1_1trace_1_1MonteCarloRun.md) <br>_One fully resolved configuration produced by expand\_monte\_carlo._  |
| struct | [**OutputSettings**](structastrea_1_1trace_1_1OutputSettings.md) <br> |
| struct | [**PairResult**](structastrea_1_1trace_1_1PairResult.md) <br>_Per-viewer result for one (viewer, ground-point) work item._  |
| class | [**PolygonalFieldOfView**](classastrea_1_1trace_1_1PolygonalFieldOfView.md) <br>_Polygonal field of view implementation._  |
| class | [**PositionCache**](classastrea_1_1trace_1_1PositionCache.md) <br>_Contiguous memory cache for platform positions across time._  |
| struct | [**ReceiverRiseSetMetricsRecord**](structastrea_1_1trace_1_1ReceiverRiseSetMetricsRecord.md) <br> |
| class | [**RectangularFieldOfView**](classastrea_1_1trace_1_1RectangularFieldOfView.md) <br>_Rectangular field of view defined by half-angles about the boresight._  |
| class | [**RiseSetArray**](classastrea_1_1trace_1_1RiseSetArray.md) <br>_Represents an array of rise and set times._  |
| struct | [**RiseSetMetricsRecord**](structastrea_1_1trace_1_1RiseSetMetricsRecord.md) <br> |
| struct | [**RiseSetRecord**](structastrea_1_1trace_1_1RiseSetRecord.md) <br> |
| struct | [**RiseSetStats**](structastrea_1_1trace_1_1RiseSetStats.md) <br>_The_ [_**RiseSetStats**_](structastrea_1_1trace_1_1RiseSetStats.md) _struct represents statistics for rise and set times based on a_[_**RiseSetArray**_](classastrea_1_1trace_1_1RiseSetArray.md) _and a_[_**RiseSetMetric**_](namespaceastrea_1_1trace.md#enum-risesetmetric) _._ |
| class | [**Sensor**](classastrea_1_1trace_1_1Sensor.md) <br>[_**Sensor**_](classastrea_1_1trace_1_1Sensor.md) _class representing a sensor on a platform._ |
| class | [**SensorParameters**](classastrea_1_1trace_1_1SensorParameters.md) <br>_Class for storing and managing sensor parameters._  |
| struct | [**SensorPointing**](structastrea_1_1trace_1_1SensorPointing.md) <br>_Earth-fixed pointing of a sensor at a single timestep._  |
| struct | [**SensorSettings**](structastrea_1_1trace_1_1SensorSettings.md) <br> |
| class | [**SpatialIndex**](classastrea_1_1trace_1_1SpatialIndex.md) <br>_Spatial index for efficient ground point queries._  |
| struct | [**Stats**](structastrea_1_1trace_1_1Stats.md) &lt;class T&gt;<br>_The_ [_**Stats**_](structastrea_1_1trace_1_1Stats.md) _struct represents basic statistics (min, max, average, and percentiles) for a vector of values of type T._ |
| struct | [**TraceConfig**](structastrea_1_1trace_1_1TraceConfig.md) <br>_Configuration for a trace analysis run._  |
| class | [**Viewer**](classastrea_1_1trace_1_1Viewer.md) <br>[_**Viewer**_](classastrea_1_1trace_1_1Viewer.md) _class for managing access and sensors on a spacecraft. This class inherits from Spacecraft,_[_**AccessObject**_](classastrea_1_1trace_1_1AccessObject.md) _, and_[_**SensorPlatform**_](namespaceastrea_1_1trace.md#typedef-sensorplatform) _. It provides functionality to manage sensors and access rights for the spacecraft._ |


## Public Types

| Type | Name |
| ---: | :--- |
| enum [**EnumType**](namespaceastrea_1_1trace.md#typedef-enumtype) | [**AccessMetric**](#enum-accessmetric)  <br>_Enumeration for different access metrics._  |
| typedef std::vector&lt; astro::Date &gt; | [**DateVector**](#typedef-datevector)  <br>_Type alias for a vector of time values._  |
| typedef astro::RadiusVector&lt; astro::frames::earth::earth\_fixed &gt; | [**EcefRadiusVec**](#typedef-ecefradiusvec)  <br>_Type definition for ECEF radius vectors._  |
| typedef astro::RadiusVector&lt; astro::frames::earth::icrf &gt; | [**EciRadiusVec**](#typedef-eciradiusvec)  <br>_Type definition for ECI radius vectors._  |
| typedef astro::DCM&lt; astro::frames::earth::icrf, astro::frames::earth::earth\_fixed &gt; | [**EciToEcefDcm**](#typedef-ecitoecefdcm)  <br>_Rotation from ECI to ECEF at a single instant._  |
| typedef uint32\_t | [**EnumType**](#typedef-enumtype)  <br>_Type definition for enumeration types._  |
| enum [**EnumType**](namespaceastrea_1_1trace.md#typedef-enumtype) | [**GridType**](#enum-gridtype)  <br>_Enumeration for different grid types._  |
| typedef std::vector&lt; std::shared\_ptr&lt; [**GroundPoint**](classastrea_1_1trace_1_1GroundPoint.md)&lt; astro::planets::Earth &gt; &gt; &gt; | [**GroundPointRefVec**](#typedef-groundpointrefvec)  <br>_Type definition for a vector of ground point references._  |
| typedef std::vector&lt; std::shared\_ptr&lt; [**GroundStation**](classastrea_1_1trace_1_1GroundStation.md)&lt; astro::planets::Earth &gt; &gt; &gt; | [**GroundStationRefVec**](#typedef-groundstationrefvec)  <br>_Type alias for a vector of_ [_**GroundStation**_](classastrea_1_1trace_1_1GroundStation.md) _references._ |
| typedef std::pair&lt; Angle, Angle &gt; | [**LatLon**](#typedef-latlon)  <br>_Latitude/Longitude coordinate pair._  |
| typedef std::pair&lt; Angle, Angle &gt; | [**LatRange**](#typedef-latrange)  <br>_Latitude range pair._  |
| typedef std::pair&lt; Angle, Angle &gt; | [**LonRange**](#typedef-lonrange)  <br>_Longitude range pair._  |
| typedef std::vector&lt; std::pair&lt; std::size\_t, std::size\_t &gt; &gt; | [**PairVec**](#typedef-pairvec)  <br>_Type alias for a vector of pairs of size\_t values._  |
| enum  | [**PatternApproximation**](#enum-patternapproximation)  <br>_Enum class for different antenna pattern approximations._  |
| typedef std::vector&lt; std::vector&lt; [**SensorPointing**](structastrea_1_1trace_1_1SensorPointing.md) &gt; &gt; | [**PointingTable**](#typedef-pointingtable)  <br>_Pre-computed Earth-fixed sensor pointing per sensor per timestep._  |
| enum [**EnumType**](namespaceastrea_1_1trace.md#typedef-enumtype) | [**RiseSetMetric**](#enum-risesetmetric)  <br>_Enumeration for different rise/set metrics._  |
| typedef astro::PayloadPlatform&lt; [**Sensor**](classastrea_1_1trace_1_1Sensor.md) &gt; | [**SensorPlatform**](#typedef-sensorplatform)  <br>_Type definition for sensor platforms._  |
| enum [**EnumType**](namespaceastrea_1_1trace.md#typedef-enumtype) | [**StatType**](#enum-stattype)  <br>_Enumeration of statistical measures for_ [_**RiseSetArray**_](classastrea_1_1trace_1_1RiseSetArray.md) _._ |
| typedef astro::Constellation&lt; [**Viewer**](classastrea_1_1trace_1_1Viewer.md) &gt; | [**ViewerConstellation**](#typedef-viewerconstellation)  <br>_Type alias for a constellation of_ [_**Viewer**_](classastrea_1_1trace_1_1Viewer.md) _objects._ |
| typedef std::vector&lt; std::shared\_ptr&lt; [**Viewer**](classastrea_1_1trace_1_1Viewer.md) &gt; &gt; | [**ViewerRefVec**](#typedef-viewerrefvec)  <br>_Type alias for a vector of_ [_**Viewer**_](classastrea_1_1trace_1_1Viewer.md) _references._ |






## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  const gtl::flat\_hash\_map&lt; [**AccessMetric**](namespaceastrea_1_1trace.md#enum-accessmetric), std::string &gt; | [**ACCESS\_METRIC\_STRINGS**](#variable-access_metric_strings)   = `/* multi line expression */`<br> |
|  const std::array&lt; [**AccessMetric**](namespaceastrea_1_1trace.md#enum-accessmetric), 2 &gt; | [**ALL\_ACCESS\_METRICS**](#variable-all_access_metrics)   = `{ AccessMetric::MTTA, AccessMetric::AVG\_DAILY\_VIS }`<br> |
|  const std::array&lt; [**GridType**](namespaceastrea_1_1trace.md#enum-gridtype), 5 &gt; | [**ALL\_GRID\_TYPES**](#variable-all_grid_types)   = `/* multi line expression */`<br> |
|  const std::array&lt; [**RiseSetMetric**](namespaceastrea_1_1trace.md#enum-risesetmetric), 2 &gt; | [**ALL\_RISE\_SET\_METRICS**](#variable-all_rise_set_metrics)   = `{ RiseSetMetric::GAP, RiseSetMetric::ACCESS\_TIME }`<br> |
|  const std::array&lt; [**StatType**](namespaceastrea_1_1trace.md#enum-stattype), 4 &gt; | [**ALL\_STAT\_TYPES**](#variable-all_stat_types)   = `{ StatType::MIN, StatType::AVG, StatType::MAX, StatType::PCT }`<br> |
|  const std::vector&lt; Unitless &gt; | [**DEFAULT\_PERCENTILES**](#variable-default_percentiles)   = `{ 1, 5, 10, 25, 50, 75, 90, 95, 99 }`<br> |
|  const gtl::flat\_hash\_map&lt; [**GridType**](namespaceastrea_1_1trace.md#enum-gridtype), std::string &gt; | [**GRID\_TYPE\_STRINGS**](#variable-grid_type_strings)   = `/* multi line expression */`<br> |
|  const gtl::flat\_hash\_map&lt; [**RiseSetMetric**](namespaceastrea_1_1trace.md#enum-risesetmetric), std::string &gt; | [**RISE\_SET\_METRIC\_STRINGS**](#variable-rise_set_metric_strings)   = `/* multi line expression */`<br> |
|  const gtl::flat\_hash\_map&lt; [**StatType**](namespaceastrea_1_1trace.md#enum-stattype), std::string &gt; | [**STAT\_TYPE\_STRINGS**](#variable-stat_type_strings)   = `/* multi line expression */`<br> |














## Public Functions

| Type | Name |
| ---: | :--- |
|  Angle | [**calculate\_angle\_between\_vectors**](#function-calculate_angle_between_vectors) (const EciRadiusVec & vector1, const EciRadiusVec & vector2) <br> |
|  Angle | [**calculate\_angle\_between\_vectors**](#function-calculate_angle_between_vectors) (const astro::CartesianVector&lt; Distance, astro::frames::earth::icrf &gt; & vector1, const astro::CartesianVector&lt; Distance, astro::frames::earth::icrf &gt; & vector2) <br>_Computes the angle between two radius vectors._  |
|  std::size\_t | [**clear\_previous\_monte\_carlo\_results**](#function-clear_previous_monte_carlo_results) (const std::filesystem::path & outdir) <br>_Delete the output of a previous sweep so a smaller or failed sweep cannot be mixed with stale results._  |
|  std::vector&lt; [**MonteCarloRun**](structastrea_1_1trace_1_1MonteCarloRun.md) &gt; | [**expand\_monte\_carlo**](#function-expand_monte_carlo) (const nlohmann::json & baseConfig) <br>_Expand a trace config into one config per combination of the values in its "monte\_carlo" block._  |
|  std::string | [**get\_object\_name\_from\_id**](#function-get_object_name_from_id) (std::size\_t id, const astro::Constellation&lt; T &gt; & satellites, const U & grounds=U()) <br> |
|  auto | [**make\_database\_storage**](#function-make_database_storage) (const std::filesystem::path & dbPath) <br> |
|  nlohmann::json | [**monte\_carlo\_manifest**](#function-monte_carlo_manifest) (const std::vector&lt; [**MonteCarloRun**](structastrea_1_1trace_1_1MonteCarloRun.md) &gt; & runs) <br>_Summarize a sweep as JSON so each run's output directory can be traced back to its parameter values._  |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator) (std::ostream & os, const [**AccessArray**](classastrea_1_1trace_1_1AccessArray.md) & accessarray) <br>_Overloads the output stream operator for the_ [_**AccessArray**_](classastrea_1_1trace_1_1AccessArray.md) _._ |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_1) (std::ostream & os, const [**RiseSetArray**](classastrea_1_1trace_1_1RiseSetArray.md) & risesets) <br> |
|  void | [**plot\_monte\_carlo\_results**](#function-plot_monte_carlo_results) (const std::filesystem::path & sweepDir, const bool printProgress) <br>_Plot summary metrics across a Monte Carlo sweep by running pytrace/monte\_carlo.py on its output directory._  |
|  bool | [**point\_in\_polygon**](#function-point_in_polygon) (const std::pair&lt; Unitless, Unitless &gt; & point, const std::vector&lt; std::pair&lt; Unitless, Unitless &gt; &gt; & polygon) <br> |
|  [**RiseSetArray**](classastrea_1_1trace_1_1RiseSetArray.md) | [**riseset\_difference**](#function-riseset_difference) (const [**RiseSetArray**](classastrea_1_1trace_1_1RiseSetArray.md) & a, const [**RiseSetArray**](classastrea_1_1trace_1_1RiseSetArray.md) & b) <br>_Difference of two_ [_**RiseSetArray**_](classastrea_1_1trace_1_1RiseSetArray.md) _objects._ |
|  [**RiseSetArray**](classastrea_1_1trace_1_1RiseSetArray.md) | [**riseset\_intersection**](#function-riseset_intersection) (const [**RiseSetArray**](classastrea_1_1trace_1_1RiseSetArray.md) & a, const [**RiseSetArray**](classastrea_1_1trace_1_1RiseSetArray.md) & b) <br>_Intersection of two_ [_**RiseSetArray**_](classastrea_1_1trace_1_1RiseSetArray.md) _objects._ |
|  [**RiseSetArray**](classastrea_1_1trace_1_1RiseSetArray.md) | [**riseset\_union**](#function-riseset_union) (const [**RiseSetArray**](classastrea_1_1trace_1_1RiseSetArray.md) & a, const [**RiseSetArray**](classastrea_1_1trace_1_1RiseSetArray.md) & b) <br>_Union of two_ [_**RiseSetArray**_](classastrea_1_1trace_1_1RiseSetArray.md) _objects._ |
|  [**AnalysisResult**](structastrea_1_1trace_1_1AnalysisResult.md) | [**run\_trace\_analysis**](#function-run_trace_analysis) (const [**TraceConfig**](structastrea_1_1trace_1_1TraceConfig.md) & config) <br>_Run a full trace analysis (propagation + access + statistics) from a_ [_**TraceConfig**_](structastrea_1_1trace_1_1TraceConfig.md) _._ |
|  std::string | [**to\_formatted\_string**](#function-to_formatted_string) (Time t) <br>_Converts a Time object to a formatted string._  |


## Public Static Functions

| Type | Name |
| ---: | :--- |
|  [**AccessArray**](classastrea_1_1trace_1_1AccessArray.md) | [**propagate\_and\_run\_access\_analysis**](#function-propagate_and_run_access_analysis) (astro::Constellation&lt; T &gt; & constellation, U & grounds, const Date & epoch, const Time propTime, const Time accessResolution, const bool printProgress) <br> |
|  std::string | [**quote\_shell\_argument**](#function-quote_shell_argument) (const std::string & value) <br> |


























## Public Types Documentation




### enum AccessMetric 

_Enumeration for different access metrics._ 
```C++
enum astrea::trace::AccessMetric {
    MTTA,
    AVG_DAILY_VIS
};
```




<hr>



### typedef DateVector 

_Type alias for a vector of time values._ 
```C++
using astrea::trace::DateVector =  std::vector<astro::Date>;
```




<hr>



### typedef EcefRadiusVec 

_Type definition for ECEF radius vectors._ 
```C++
typedef astro::CartesianVector< Distance, astro::frames::earth::earth_fixed > astrea::trace::EcefRadiusVec =  astro::RadiusVector<astro::frames::earth::earth_fixed>;
```




<hr>



### typedef EciRadiusVec 

_Type definition for ECI radius vectors._ 
```C++
typedef astro::CartesianVector< Distance, astro::frames::earth::icrf > astrea::trace::EciRadiusVec =  astro::RadiusVector<astro::frames::earth::icrf>;
```




<hr>



### typedef EciToEcefDcm 

_Rotation from ECI to ECEF at a single instant._ 
```C++
using astrea::trace::EciToEcefDcm =  astro::DCM<astro::frames::earth::icrf, astro::frames::earth::earth_fixed>;
```




<hr>



### typedef EnumType 

_Type definition for enumeration types._ 
```C++
using astrea::trace::EnumType =  uint32_t;
```




<hr>



### enum GridType 

_Enumeration for different grid types._ 
```C++
enum astrea::trace::GridType {
    UNIFORM,
    EQUAL_AREA,
    WEIGHTED_NS,
    WEIGHTED_EW,
    MANUAL
};
```




<hr>



### typedef GroundPointRefVec 

_Type definition for a vector of ground point references._ 
```C++
using astrea::trace::GroundPointRefVec =  std::vector<std::shared_ptr<GroundPoint<astro::planets::Earth>>>;
```



This type is used to store references to ground points in the access analysis. 


        

<hr>



### typedef GroundStationRefVec 

_Type alias for a vector of_ [_**GroundStation**_](classastrea_1_1trace_1_1GroundStation.md) _references._
```C++
using astrea::trace::GroundStationRefVec =  std::vector<std::shared_ptr<GroundStation<astro::planets::Earth>>>;
```




<hr>



### typedef LatLon 

_Latitude/Longitude coordinate pair._ 
```C++
using astrea::trace::LatLon =  std::pair<Angle, Angle>;
```



This type is used to represent a geographic location on the Earth's surface. 


        

<hr>



### typedef LatRange 

_Latitude range pair._ 
```C++
using astrea::trace::LatRange =  std::pair<Angle, Angle>;
```



This type is used to represent a range of latitudes for ground coverage analysis. 


        

<hr>



### typedef LonRange 

_Longitude range pair._ 
```C++
using astrea::trace::LonRange =  std::pair<Angle, Angle>;
```



This type is used to represent a range of longitudes for ground coverage analysis. 


        

<hr>



### typedef PairVec 

_Type alias for a vector of pairs of size\_t values._ 
```C++
using astrea::trace::PairVec =  std::vector<std::pair<std::size_t, std::size_t>>;
```




<hr>



### enum PatternApproximation 

_Enum class for different antenna pattern approximations._ 
```C++
enum astrea::trace::PatternApproximation {
    BESSEL,
    SINC_SQUARED
};
```




<hr>



### typedef PointingTable 

_Pre-computed Earth-fixed sensor pointing per sensor per timestep._ 
```C++
using astrea::trace::PointingTable =  std::vector<std::vector<SensorPointing>>;
```



Indexed as [**PointingTable**](namespaceastrea_1_1trace.md#typedef-pointingtable)[sensor\_idx][time\_idx]. Computed once per satellite before the ground-point loop to avoid rebuilding the RIC frame for every (viewer, ground point) pair. 


        

<hr>



### enum RiseSetMetric 

_Enumeration for different rise/set metrics._ 
```C++
enum astrea::trace::RiseSetMetric {
    GAP,
    ACCESS_TIME
};
```




<hr>



### typedef SensorPlatform 

_Type definition for sensor platforms._ 
```C++
using astrea::trace::SensorPlatform =  astro::PayloadPlatform<Sensor>;
```




<hr>



### enum StatType 

_Enumeration of statistical measures for_ [_**RiseSetArray**_](classastrea_1_1trace_1_1RiseSetArray.md) _._
```C++
enum astrea::trace::StatType {
    MIN,
    AVG,
    MAX,
    PCT
};
```




<hr>



### typedef ViewerConstellation 

_Type alias for a constellation of_ [_**Viewer**_](classastrea_1_1trace_1_1Viewer.md) _objects._
```C++
typedef astro::Constellation< Viewer > astrea::trace::ViewerConstellation =  astro::Constellation<Viewer>;
```




<hr>



### typedef ViewerRefVec 

_Type alias for a vector of_ [_**Viewer**_](classastrea_1_1trace_1_1Viewer.md) _references._
```C++
using astrea::trace::ViewerRefVec =  std::vector<std::shared_ptr<Viewer>>;
```




<hr>
## Public Static Attributes Documentation




### variable ACCESS\_METRIC\_STRINGS 

```C++
const gtl::flat_hash_map<AccessMetric, std::string> astrea::trace::ACCESS_METRIC_STRINGS;
```




<hr>



### variable ALL\_ACCESS\_METRICS 

```C++
const std::array<AccessMetric, 2> astrea::trace::ALL_ACCESS_METRICS;
```




<hr>



### variable ALL\_GRID\_TYPES 

```C++
const std::array<GridType, 5> astrea::trace::ALL_GRID_TYPES;
```




<hr>



### variable ALL\_RISE\_SET\_METRICS 

```C++
const std::array<RiseSetMetric, 2> astrea::trace::ALL_RISE_SET_METRICS;
```




<hr>



### variable ALL\_STAT\_TYPES 

```C++
const std::array<StatType, 4> astrea::trace::ALL_STAT_TYPES;
```




<hr>



### variable DEFAULT\_PERCENTILES 

```C++
const std::vector<Unitless> astrea::trace::DEFAULT_PERCENTILES;
```




<hr>



### variable GRID\_TYPE\_STRINGS 

```C++
const gtl::flat_hash_map<GridType, std::string> astrea::trace::GRID_TYPE_STRINGS;
```




<hr>



### variable RISE\_SET\_METRIC\_STRINGS 

```C++
const gtl::flat_hash_map<RiseSetMetric, std::string> astrea::trace::RISE_SET_METRIC_STRINGS;
```




<hr>



### variable STAT\_TYPE\_STRINGS 

```C++
const gtl::flat_hash_map<StatType, std::string> astrea::trace::STAT_TYPE_STRINGS;
```




<hr>
## Public Functions Documentation




### function calculate\_angle\_between\_vectors 

```C++
Angle astrea::trace::calculate_angle_between_vectors (
    const EciRadiusVec & vector1,
    const EciRadiusVec & vector2
) 
```




<hr>



### function calculate\_angle\_between\_vectors 

_Computes the angle between two radius vectors._ 
```C++
Angle astrea::trace::calculate_angle_between_vectors (
    const astro::CartesianVector< Distance, astro::frames::earth::icrf > & vector1,
    const astro::CartesianVector< Distance, astro::frames::earth::icrf > & vector2
) 
```





**Parameters:**


* `vector1` The first radius vector. 
* `vector2` The second radius vector. 



**Returns:**

Angle The angle between the two vectors. 





        

<hr>



### function clear\_previous\_monte\_carlo\_results 

_Delete the output of a previous sweep so a smaller or failed sweep cannot be mixed with stale results._ 
```C++
std::size_t astrea::trace::clear_previous_monte_carlo_results (
    const std::filesystem::path & outdir
) 
```



Conservative by design: it reads "&lt;outdir&gt;/monte\_carlo\_manifest.json" and removes only the "run\_NNNN" directories that manifest lists, plus the "monte\_carlo\_\*.png" and "monte\_carlo\_summary.csv" files in "&lt;outdir&gt;/plots". Anything else in the directory is left alone, and nothing is removed when there is no readable manifest.




**Parameters:**


* `outdir` The base output directory of the sweep. 



**Returns:**

std::size\_t Number of run directories and plot files removed. 





        

<hr>



### function expand\_monte\_carlo 

_Expand a trace config into one config per combination of the values in its "monte\_carlo" block._ 
```C++
std::vector< MonteCarloRun > astrea::trace::expand_monte_carlo (
    const nlohmann::json & baseConfig
) 
```



The block maps a lookup chain to an array of candidate values: 


A uniform list can be written as a range instead of an array. The end is included when it falls on a step, and the values are integers when start, end and spacing are all integers: 


Every combination is run (the Cartesian product, 9 runs above). Chain segments are separated by '-' and walk the config the same way the keys are nested. Through an array, a numeric segment selects that element ("sensors-0-name"); any other segment applies to every element that contains the rest of the path, so "sensors-fov-half\_cross\_track\_deg" updates every rectangular sensor and skips circular ones.


Every chain must match something in the base config, so a mistyped key is an error rather than a silently ignored sweep. The block is expanded once, as written: chains cannot reach into the block itself, and a swept value that happens to contain a "monte\_carlo" key is inserted verbatim rather than expanded again. Combinations are ordered by chain (alphabetically) with the last chain varying fastest.


When the block is absent or empty, a single run holding the unmodified config is returned. Otherwise each run's "output.outdir" becomes "&lt;outdir&gt;/run\_NNNN" so runs never overwrite each other.




**Parameters:**


* `baseConfig` The parsed trace config, optionally containing a "monte\_carlo" block. 



**Returns:**

std::vector&lt;MonteCarloRun&gt; The runs to execute, in order. 




**Exception:**


* `std::runtime_error` If the block is malformed or a chain matches nothing. 




        

<hr>



### function get\_object\_name\_from\_id 

```C++
template<typename T, typename U>
std::string astrea::trace::get_object_name_from_id (
    std::size_t id,
    const astro::Constellation< T > & satellites,
    const U & grounds=U()
) 
```




<hr>



### function make\_database\_storage 

```C++
inline auto astrea::trace::make_database_storage (
    const std::filesystem::path & dbPath
) 
```




<hr>



### function monte\_carlo\_manifest 

_Summarize a sweep as JSON so each run's output directory can be traced back to its parameter values._ 
```C++
nlohmann::json astrea::trace::monte_carlo_manifest (
    const std::vector< MonteCarloRun > & runs
) 
```





**Parameters:**


* `runs` The runs returned by expand\_monte\_carlo. 



**Returns:**

nlohmann::json {"runs": [{"run": i, "outdir": "...", "parameters": {chain: value, ...}}, ...]} 





        

<hr>



### function operator&lt;&lt; 

_Overloads the output stream operator for the_ [_**AccessArray**_](classastrea_1_1trace_1_1AccessArray.md) _._
```C++
std::ostream & astrea::trace::operator<< (
    std::ostream & os,
    const AccessArray & accessarray
) 
```





**Parameters:**


* `os` The output stream. 
* `accessarray` The [**AccessArray**](classastrea_1_1trace_1_1AccessArray.md) to output. 



**Returns:**

std::ostream& The output stream. 





        

<hr>



### function operator&lt;&lt; 

```C++
std::ostream & astrea::trace::operator<< (
    std::ostream & os,
    const RiseSetArray & risesets
) 
```




<hr>



### function plot\_monte\_carlo\_results 

_Plot summary metrics across a Monte Carlo sweep by running pytrace/monte\_carlo.py on its output directory._ 
```C++
void astrea::trace::plot_monte_carlo_results (
    const std::filesystem::path & sweepDir,
    const bool printProgress
) 
```



The directory must hold the manifest and run directories the driver writes for a sweep. Plots and a summary CSV are written to "&lt;sweepDir&gt;/plots". Failures are reported to stderr rather than thrown.




**Parameters:**


* `sweepDir` The base output directory of the sweep. 
* `printProgress` Whether to print the command and timing. 




        

<hr>



### function point\_in\_polygon 

```C++
bool astrea::trace::point_in_polygon (
    const std::pair< Unitless, Unitless > & point,
    const std::vector< std::pair< Unitless, Unitless > > & polygon
) 
```




<hr>



### function riseset\_difference 

_Difference of two_ [_**RiseSetArray**_](classastrea_1_1trace_1_1RiseSetArray.md) _objects._
```C++
RiseSetArray astrea::trace::riseset_difference (
    const RiseSetArray & a,
    const RiseSetArray & b
) 
```





**Parameters:**


* `a` The first [**RiseSetArray**](classastrea_1_1trace_1_1RiseSetArray.md). 
* `b` The second [**RiseSetArray**](classastrea_1_1trace_1_1RiseSetArray.md). 



**Returns:**

[**RiseSetArray**](classastrea_1_1trace_1_1RiseSetArray.md) The difference of the two [**RiseSetArray**](classastrea_1_1trace_1_1RiseSetArray.md) objects. 





        

<hr>



### function riseset\_intersection 

_Intersection of two_ [_**RiseSetArray**_](classastrea_1_1trace_1_1RiseSetArray.md) _objects._
```C++
RiseSetArray astrea::trace::riseset_intersection (
    const RiseSetArray & a,
    const RiseSetArray & b
) 
```





**Parameters:**


* `a` The first [**RiseSetArray**](classastrea_1_1trace_1_1RiseSetArray.md). 
* `b` The second [**RiseSetArray**](classastrea_1_1trace_1_1RiseSetArray.md). 



**Returns:**

[**RiseSetArray**](classastrea_1_1trace_1_1RiseSetArray.md) The intersection of the two [**RiseSetArray**](classastrea_1_1trace_1_1RiseSetArray.md) objects. 





        

<hr>



### function riseset\_union 

_Union of two_ [_**RiseSetArray**_](classastrea_1_1trace_1_1RiseSetArray.md) _objects._
```C++
RiseSetArray astrea::trace::riseset_union (
    const RiseSetArray & a,
    const RiseSetArray & b
) 
```





**Parameters:**


* `a` The first [**RiseSetArray**](classastrea_1_1trace_1_1RiseSetArray.md). 
* `b` The second [**RiseSetArray**](classastrea_1_1trace_1_1RiseSetArray.md). 



**Returns:**

[**RiseSetArray**](classastrea_1_1trace_1_1RiseSetArray.md) The union of the two [**RiseSetArray**](classastrea_1_1trace_1_1RiseSetArray.md) objects. 





        

<hr>



### function run\_trace\_analysis 

_Run a full trace analysis (propagation + access + statistics) from a_ [_**TraceConfig**_](structastrea_1_1trace_1_1TraceConfig.md) _._
```C++
AnalysisResult astrea::trace::run_trace_analysis (
    const TraceConfig & config
) 
```



Builds the constellation, attaches sensors, builds the coverage grid, propagates with J2 mean-element dynamics, runs the access analyzer, and returns the aggregated statistics. Output (DB write, Python plotting) is the responsibility of the caller.




**Parameters:**


* `config` The [**TraceConfig**](structastrea_1_1trace_1_1TraceConfig.md) containing all settings for the analysis. 




        

<hr>



### function to\_formatted\_string 

_Converts a Time object to a formatted string._ 
```C++
std::string astrea::trace::to_formatted_string (
    Time t
) 
```





**Parameters:**


* `t` The Time object to convert. 



**Returns:**

std::string A formatted string representation of the Time object. 





        

<hr>
## Public Static Functions Documentation




### function propagate\_and\_run\_access\_analysis 

```C++
template<typename T, typename U>
static AccessArray astrea::trace::propagate_and_run_access_analysis (
    astro::Constellation< T > & constellation,
    U & grounds,
    const Date & epoch,
    const Time propTime,
    const Time accessResolution,
    const bool printProgress
) 
```




<hr>



### function quote\_shell\_argument 

```C++
static std::string astrea::trace::quote_shell_argument (
    const std::string & value
) 
```




<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/trace/trace/analysis/AccessAnalyzer.cpp`

