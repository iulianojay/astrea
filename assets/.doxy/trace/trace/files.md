
# File List

Here is a list of all files with brief descriptions:


* **dir** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md)     
    * **dir** [**trace**](dir_e30098dbada9bbfb44888190c04e2af0.md)     
        * **dir** [**trace**](dir_f04035ba8afac2675c737f654641e7b5.md)     
            * **dir** [**analysis**](dir_46c4498db40ce3dbd9ced60b5dc27dd1.md)     
                * **file** [**AccessAnalyzer.cpp**](AccessAnalyzer_8cpp.md)     
                * **file** [**AccessAnalyzer.hpp**](AccessAnalyzer_8hpp.md) _Header file for access analysis functions in the astrea access library._     
                * **file** [**MonteCarlo.cpp**](MonteCarlo_8cpp.md)     
                * **file** [**MonteCarlo.hpp**](MonteCarlo_8hpp.md) _Expands a trace configuration with a "monte\_carlo" block into one configuration per parameter combination._     
                * **file** [**PositionCache.cpp**](PositionCache_8cpp.md)     
                * **file** [**PositionCache.hpp**](PositionCache_8hpp.md) _Header file for position caching trace library._     
                * **file** [**SpatialIndex.cpp**](SpatialIndex_8cpp.md)     
                * **file** [**SpatialIndex.hpp**](SpatialIndex_8hpp.md) _Header file for spatial indexing functions in the astrea trace library._     
                * **file** [**TraceConfig.hpp**](TraceConfig_8hpp.md) _Header file for trace configuration in the astrea trace library._     
                * **file** [**analysis.cpp**](analysis_8cpp.md)     
                * **file** [**analysis.hpp**](analysis_8hpp.md) _Header file for trace analysis functions in the astrea trace library._     
                * **dir** [**plots**](dir_6faad7806a2c60f21e03829ae6b33a05.md)     
                    * **file** [**Plotter.cpp**](Plotter_8cpp.md)     
                    * **file** [**Plotter.hpp**](Plotter_8hpp.md) _Header file for plotting utilities in the trace module._     
                * **dir** [**stats**](dir_d68b2e53ed12ccd9980273f79a385518.md)     
                    * **file** [**AccessStats.cpp**](AccessStats_8cpp.md)     
                    * **file** [**AccessStats.hpp**](AccessStats_8hpp.md) _Contains utilities for calculating access statistics._     
                    * **file** [**FoldsOfCoverage.cpp**](FoldsOfCoverage_8cpp.md)     
                    * **file** [**FoldsOfCoverage.hpp**](FoldsOfCoverage_8hpp.md) _Contains the FoldsOfCoverage class._     
                    * **file** [**HyperStats.hpp**](HyperStats_8hpp.md) _Contains utilities for calculating statistics of statistics._     
                    * **file** [**RiseSetStats.cpp**](RiseSetStats_8cpp.md)     
                    * **file** [**RiseSetStats.hpp**](RiseSetStats_8hpp.md) _Contains utilities for calculating riseset statistics._     
                    * **file** [**Stats.hpp**](Stats_8hpp.md) _Contains utilities for calculating statistics._     
            * **dir** [**drivers**](dir_ede4f445fc3b272c23592e211659caf8.md)     
                * **file** [**main.cpp**](main_8cpp.md)     
            * **dir** [**io**](dir_31644feff08ff9a8c24064987b494ea5.md)     
                * **file** [**output.hpp**](output_8hpp.md) _Contains utilities for outputting access analysis info._     
            * **dir** [**platforms**](dir_4dbda61db413396ce1d3b920f98dbf93.md)     
                * **file** [**AccessObject.hpp**](AccessObject_8hpp.md) _AccessObject class for managing access rights._     
                * **dir** [**ground**](dir_f1cb7431ef00eaab1d7c5caeb9788760.md)     
                    * **file** [**GeoRegion.cpp**](GeoRegion_8cpp.md)     
                    * **file** [**GeoRegion.hpp**](GeoRegion_8hpp.md) _Geographic regions (countries, oceans) described by latitude/longitude polygons._     
                    * **file** [**Grid.hpp**](Grid_8hpp.md) _Grid class for managing a grid of ground points._     
                    * **file** [**GroundArchitecture.hpp**](GroundArchitecture_8hpp.md) _GroundArchitecture class definition._     
                    * **file** [**GroundPoint.hpp**](GroundPoint_8hpp.md) _Header file for the GroundPoint class._     
                    * **file** [**GroundStation.hpp**](GroundStation_8hpp.md) _Header file for the GroundStation class._     
                * **dir** [**sensors**](dir_4c34a36d272c54a3547c6d2c18e9dea2.md)     
                    * **file** [**Antenna.cpp**](Antenna_8cpp.md)     
                    * **file** [**Antenna.hpp**](Antenna_8hpp.md) _Antenna class for representing antenna properties and behaviors._     
                    * **file** [**Sensor.cpp**](Sensor_8cpp.md)     
                    * **file** [**Sensor.hpp**](Sensor_8hpp.md) _Sensor class definition for astrea access platform._     
                    * **dir** [**fov**](dir_303a66b90134ad3dff734d202c421315.md)     
                        * **file** [**CircularFieldOfView.cpp**](CircularFieldOfView_8cpp.md)     
                        * **file** [**CircularFieldOfView.hpp**](CircularFieldOfView_8hpp.md)     
                        * **file** [**FieldOfView.hpp**](FieldOfView_8hpp.md) _Field of View (FoV) classes for representing different types of sensor fields of view._     
                        * **file** [**PolygonalFieldOfView.cpp**](PolygonalFieldOfView_8cpp.md)     
                        * **file** [**PolygonalFieldOfView.hpp**](PolygonalFieldOfView_8hpp.md)     
                        * **file** [**RectangularFieldOfView.cpp**](RectangularFieldOfView_8cpp.md)     
                        * **file** [**RectangularFieldOfView.hpp**](RectangularFieldOfView_8hpp.md) _Rectangular field of view for sensors in the astrea trace library._     
                * **dir** [**vehicles**](dir_9708b761f2d3397b5afefec8b7ac12b4.md)     
                    * **file** [**Viewer.hpp**](Viewer_8hpp.md) _Viewer class for managing access and sensors on a spacecraft._     
            * **dir** [**risesets**](dir_3852194babc4edab798292ba09c53d6d.md)     
                * **file** [**AccessArray.cpp**](AccessArray_8cpp.md)     
                * **file** [**AccessArray.hpp**](AccessArray_8hpp.md) _Contains the AccessArray class, which is a collection of RiseSetArrays indexed by sender and receiver IDs, and provides methods for manipulating and querying access times._     
                * **file** [**RiseSetArray.cpp**](RiseSetArray_8cpp.md)     
                * **file** [**RiseSetArray.hpp**](RiseSetArray_8hpp.md) _Contains the RiseSetArray class, which represents an array of rise and set times._     
                * **file** [**margin\_rise\_sets.hpp**](margin__rise__sets_8hpp.md) _Builds rise/set windows from sampled visibility margins, refining each edge to a time tolerance._     
                * **file** [**riseset\_utils.cpp**](riseset__utils_8cpp.md)     
                * **file** [**riseset\_utils.hpp**](riseset__utils_8hpp.md) _Utility functions for manipulating RiseSetArray objects._     
            * **dir** [**types**](dir_99d9bc6205d35ba61d9e386839c646c4.md)     
                * **file** [**IdPair.hpp**](IdPair_8hpp.md)     
                * **file** [**enums.hpp**](enums_8hpp.md) _Contains enums definitions for the astrea access library._     
                * **file** [**typedefs.hpp**](typedefs_8hpp.md) _Contains type definitions for the astrea access library._     
            * **file** [**trace.fwd.hpp**](trace_8fwd_8hpp.md) _Forward declarations for the trace module._     
            * **file** [**trace.hpp**](trace_8hpp.md) _Header file for the access module._ 
            * **file** [**trace.macros.hpp**](trace_8macros_8hpp.md) _Macros for the trace module._     

