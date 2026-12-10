

# File output.hpp



[**FileList**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**trace**](dir_e30098dbada9bbfb44888190c04e2af0.md) **>** [**trace**](dir_f04035ba8afac2675c737f654641e7b5.md) **>** [**io**](dir_31644feff08ff9a8c24064987b494ea5.md) **>** [**output.hpp**](output_8hpp.md)

[Go to the source code of this file](output_8hpp_source.md)

_Contains utilities for outputting access analysis info._ [More...](#detailed-description)

* `#include <cstdlib>`
* `#include <filesystem>`
* `#include <fstream>`
* `#include <iostream>`
* `#include <numbers>`
* `#include <optional>`
* `#include <sstream>`
* `#include <stdexcept>`
* `#include <gtl/phmap.hpp>`
* `#include <mp-units/systems/si/units.h>`
* `#include <nlohmann/json.hpp>`
* `#include <sqlite_orm/sqlite_orm.h>`
* `#include <astro/frames/definitions.hpp>`
* `#include <astro/platforms/space/Constellation.hpp>`
* `#include <astro/time/Date.hpp>`
* `#include <trace/analysis/stats/AccessStats.hpp>`
* `#include <trace/analysis/stats/FoldsOfCoverage.hpp>`
* `#include <trace/analysis/stats/RiseSetStats.hpp>`
* `#include <trace/platforms/ground/GroundArchitecture.hpp>`
* `#include <trace/risesets/AccessArray.hpp>`
* `#include <trace/risesets/RiseSetArray.hpp>`
* `#include <trace/risesets/riseset_utils.hpp>`













## Namespaces

| Type | Name |
| ---: | :--- |
| namespace | [**astrea**](namespaceastrea.md) <br> |
| namespace | [**trace**](namespaceastrea_1_1trace.md) <br> |


## Classes

| Type | Name |
| ---: | :--- |
| struct | [**AccessMetricsRecord**](structastrea_1_1trace_1_1AccessMetricsRecord.md) <br> |
| class | [**DatabaseOutputManager**](classastrea_1_1trace_1_1DatabaseOutputManager.md) <br>_A class for managing database output operations with a single database instance._  |
| struct | [**FoldsRecord**](structastrea_1_1trace_1_1FoldsRecord.md) <br> |
| struct | [**GroundLocationRecord**](structastrea_1_1trace_1_1GroundLocationRecord.md) <br> |
| struct | [**GroundTrackRecord**](structastrea_1_1trace_1_1GroundTrackRecord.md) <br> |
| class | [**ObjectNames**](classastrea_1_1trace_1_1ObjectNames.md) <br>_Names of every satellite and ground object, by ID, for labelling database records._  |
| struct | [**ReceiverRiseSetMetricsRecord**](structastrea_1_1trace_1_1ReceiverRiseSetMetricsRecord.md) <br> |
| struct | [**RiseSetMetricsRecord**](structastrea_1_1trace_1_1RiseSetMetricsRecord.md) <br> |
| struct | [**RiseSetRecord**](structastrea_1_1trace_1_1RiseSetRecord.md) <br> |
| struct | [**RunRecord**](structastrea_1_1trace_1_1RunRecord.md) <br> |


















































## Detailed Description




**Author:**

Jay Iuliano ([iuliano.jay@gmail.com](mailto:iuliano.jay@gmail.com)) 




**Date:**

2025-08-03




**Copyright:**

Copyright (c) 2025-2026 Jay Iuliano


The GNU Lesser General Public License (LGPL)


This file is part of Astrea. Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version. Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should have received a copy of the GNU General Public License along with Astrea. If not, see [https://www.gnu.org/licenses/](https://www.gnu.org/licenses/). 


    

------------------------------
The documentation for this class was generated from the following file `astrea/trace/trace/io/output.hpp`

