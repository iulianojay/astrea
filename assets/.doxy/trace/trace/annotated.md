
# Class List


Here are the classes, structs, unions and interfaces with brief descriptions:

* **namespace** [**anonymous namespace{astrea/trace/trace/drivers/main.cpp}**](namespace_0d336202321043201155343055340276256040161304270134.md) 
* **namespace** [**astrea**](namespaceastrea.md)     
    * **namespace** [**trace**](namespaceastrea_1_1trace.md)     
        * **class** [**AccessAnalyzer**](classastrea_1_1trace_1_1AccessAnalyzer.md) _Finds access windows between viewers, ground stations, and ground grids._     
        * **class** [**AccessArray**](classastrea_1_1trace_1_1AccessArray.md) _Represents a collection of access times indexed by sender and receiver IDs. This class provides methods to manipulate and query access times for different sender-receiver pairs._     
        * **struct** [**AccessInfo**](structastrea_1_1trace_1_1AccessInfo.md)     
        * **struct** [**AccessMetricsRecord**](structastrea_1_1trace_1_1AccessMetricsRecord.md)     
        * **class** [**AccessObject**](classastrea_1_1trace_1_1AccessObject.md) _Base class for objects that can visually access other objects._     
        * **struct** [**AccessStats**](structastrea_1_1trace_1_1AccessStats.md) _The_ [_**AccessStats**_](structastrea_1_1trace_1_1AccessStats.md) _struct represents statistics for access times based on an_[_**AccessArray**_](classastrea_1_1trace_1_1AccessArray.md) _._    
        * **struct** [**AnalysisResult**](structastrea_1_1trace_1_1AnalysisResult.md) _Aggregated results returned by run\_trace\_analysis._     
        * **struct** [**AnalysisSettings**](structastrea_1_1trace_1_1AnalysisSettings.md)     
        * **class** [**Antenna**](classastrea_1_1trace_1_1Antenna.md) _Represents an antenna with properties such as diameter, efficiency, frequency, and power._     
        * **class** [**AntennaParameters**](classastrea_1_1trace_1_1AntennaParameters.md) _Class for storing and managing antenna parameters._     
        * **class** [**CircularFieldOfView**](classastrea_1_1trace_1_1CircularFieldOfView.md) _Circular field of view implementation._     
        * **struct** [**ConstellationSettings**](structastrea_1_1trace_1_1ConstellationSettings.md)     
        * **class** [**DatabaseOutputManager**](classastrea_1_1trace_1_1DatabaseOutputManager.md) _A class for managing database output operations with a single database instance._     
        * **class** [**FieldOfView**](classastrea_1_1trace_1_1FieldOfView.md) _Base class for Field of View (FoV) representations._     
        * **class** [**FoldsOfCoverage**](classastrea_1_1trace_1_1FoldsOfCoverage.md) _The_ [_**FoldsOfCoverage**_](classastrea_1_1trace_1_1FoldsOfCoverage.md) _class represents the folds of coverage (simultaneous accesses) for each receiver ID over time._    
        * **struct** [**FoldsRecord**](structastrea_1_1trace_1_1FoldsRecord.md)     
        * **class** [**GeoRegion**](classastrea_1_1trace_1_1GeoRegion.md) _A region of the Earth's surface bounded by one or more polygons in geodetic latitude/longitude._     
        * **struct** [**GeographicBin**](structastrea_1_1trace_1_1GeographicBin.md) _Geographic bin for spatial partitioning._     
        * **class** [**Grid**](classastrea_1_1trace_1_1Grid.md) _Class representing a grid of ground points on the surface of a celestial body._     
        * **struct** [**GridSettings**](structastrea_1_1trace_1_1GridSettings.md)     
        * **class** [**GroundArchitecture**](classastrea_1_1trace_1_1GroundArchitecture.md) _A collection of ground stations on the surface of a celestial body._     
        * **struct** [**GroundLocationRecord**](structastrea_1_1trace_1_1GroundLocationRecord.md)     
        * **class** [**GroundPoint**](classastrea_1_1trace_1_1GroundPoint.md) _Represents a point on the surface of a celestial body with latitude, longitude, and altitude._     
        * **struct** [**GroundSettings**](structastrea_1_1trace_1_1GroundSettings.md)     
        * **class** [**GroundStation**](classastrea_1_1trace_1_1GroundStation.md) _Ground station on the surface of a celestial body, with sensors._     
        * **struct** [**GroundTrackRecord**](structastrea_1_1trace_1_1GroundTrackRecord.md)     
        * **struct** [**HyperStats**](structastrea_1_1trace_1_1HyperStats.md) _The_ [_**HyperStats**_](structastrea_1_1trace_1_1HyperStats.md) _struct represents statistics of statistics, allowing for the calculation of statistics on a vector of_[_**Stats&lt;T&gt;**_](structastrea_1_1trace_1_1Stats.md) _._    
        * **struct** [**IdPair**](structastrea_1_1trace_1_1IdPair.md) _Represents a pair of IDs for sender and receiver._     
        * **struct** [**MarginSample**](structastrea_1_1trace_1_1MarginSample.md) _A visibility margin sampled at a time._     
        * **struct** [**MonteCarloRun**](structastrea_1_1trace_1_1MonteCarloRun.md) _One fully resolved configuration produced by expand\_monte\_carlo._     
        * **class** [**ObjectNames**](classastrea_1_1trace_1_1ObjectNames.md) _Names of every satellite and ground object, by ID, for labelling database records._     
        * **struct** [**OutputSettings**](structastrea_1_1trace_1_1OutputSettings.md)     
        * **class** [**PolygonalFieldOfView**](classastrea_1_1trace_1_1PolygonalFieldOfView.md) _Polygonal field of view implementation._     
        * **class** [**PositionCache**](classastrea_1_1trace_1_1PositionCache.md) _Contiguous memory cache for platform positions across time._     
        * **struct** [**ReceiverRiseSetMetricsRecord**](structastrea_1_1trace_1_1ReceiverRiseSetMetricsRecord.md)     
        * **class** [**RectangularFieldOfView**](classastrea_1_1trace_1_1RectangularFieldOfView.md) _Rectangular field of view defined by half-angles about the boresight._     
        * **class** [**RiseSetArray**](classastrea_1_1trace_1_1RiseSetArray.md) _Represents an array of rise and set times._     
        * **struct** [**RiseSetMetricsRecord**](structastrea_1_1trace_1_1RiseSetMetricsRecord.md)     
        * **struct** [**RiseSetRecord**](structastrea_1_1trace_1_1RiseSetRecord.md)     
        * **struct** [**RiseSetStats**](structastrea_1_1trace_1_1RiseSetStats.md) _The_ [_**RiseSetStats**_](structastrea_1_1trace_1_1RiseSetStats.md) _struct represents statistics for rise and set times based on a_[_**RiseSetArray**_](classastrea_1_1trace_1_1RiseSetArray.md) _and a_[_**RiseSetMetric**_](namespaceastrea_1_1trace.md#enum-risesetmetric) _._    
        * **struct** [**RunInfo**](structastrea_1_1trace_1_1RunInfo.md) _Identifies one run of an analysis in its results database._     
        * **struct** [**RunRecord**](structastrea_1_1trace_1_1RunRecord.md)     
        * **class** [**Sensor**](classastrea_1_1trace_1_1Sensor.md) [_**Sensor**_](classastrea_1_1trace_1_1Sensor.md) _class representing a sensor on a platform._    
        * **struct** [**SensorFrameDirection**](structastrea_1_1trace_1_1SensorFrameDirection.md) _Direction of a target in a sensor's own axes._     
        * **class** [**SensorParameters**](classastrea_1_1trace_1_1SensorParameters.md) _Class for storing and managing sensor parameters._     
        * **struct** [**SensorPointing**](structastrea_1_1trace_1_1SensorPointing.md) _Earth-fixed pointing of a sensor at a single timestep._     
        * **struct** [**SensorSettings**](structastrea_1_1trace_1_1SensorSettings.md)     
        * **class** [**SpatialIndex**](classastrea_1_1trace_1_1SpatialIndex.md) _Spatial index for efficient ground point queries._     
        * **struct** [**Stats**](structastrea_1_1trace_1_1Stats.md) _The_ [_**Stats**_](structastrea_1_1trace_1_1Stats.md) _struct represents basic statistics (min, max, average, and percentiles) for a vector of values of type T._    
        * **struct** [**TraceConfig**](structastrea_1_1trace_1_1TraceConfig.md) _Configuration for a trace analysis run._     
        * **class** [**Viewer**](classastrea_1_1trace_1_1Viewer.md) [_**Viewer**_](classastrea_1_1trace_1_1Viewer.md) _class for managing access and sensors on a spacecraft. This class inherits from Spacecraft,_[_**AccessObject**_](classastrea_1_1trace_1_1AccessObject.md) _, and_[_**SensorPlatform**_](namespaceastrea_1_1trace.md#typedef-sensorplatform) _. It provides functionality to manage sensors and access rights for the spacecraft._    
        * **namespace** [**plotting**](namespaceastrea_1_1trace_1_1plotting.md)     
            * **class** [**Plotter**](classastrea_1_1trace_1_1plotting_1_1Plotter.md)     
* **namespace** [**trace**](namespaceastrea_1_1trace_1_1_0d203301006110211050323166154011133017364347115305.md) 
* **namespace** [**trace**](namespaceastrea_1_1trace_1_1_0d206310261355013021137126272200343306366373162305.md) 
* **namespace** [**trace**](namespaceastrea_1_1trace_1_1_0d216040337377036056151334324005303367107057256147.md) 
* **namespace** [**trace**](namespaceastrea_1_1trace_1_1_0d276363356267257220005072016375011350276176176037.md) 
* **struct** [**BoundedPolygon**](structastrea_1_1trace_1_1GeoRegion_1_1BoundedPolygon.md) _A polygon together with its bounding box, so most points are rejected without walking its edges._     
* **namespace** [**plotting**](namespaceastrea_1_1trace_1_1plotting_1_1_0d373150206240176301043375116331142173050131212102.md) 
* **namespace** [**astro**](namespaceastro.md) 
* **namespace** [**frames**](namespaceastro_1_1frames.md) 
* **namespace** [**matplot**](namespacematplot.md) 
* **namespace** [**mp\_units**](namespacemp__units.md) 
* **namespace** [**si**](namespacemp__units_1_1si.md) 
* **namespace** [**std**](namespacestd.md)     
    * **struct** [**hash&lt; astrea::trace::IdPair &gt;**](structstd_1_1hash_3_01astrea_1_1trace_1_1IdPair_01_4.md) _Specialization of std::hash for IdPair to allow it to be used as a key in hash-based containers._     
    * **struct** [**less&lt; astrea::trace::IdPair &gt;**](structstd_1_1less_3_01astrea_1_1trace_1_1IdPair_01_4.md) _Specialization of std::less for IdPair to allow it to be used in ordered containers._     

