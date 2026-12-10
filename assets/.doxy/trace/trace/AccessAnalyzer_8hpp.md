

# File AccessAnalyzer.hpp



[**FileList**](files.md) **>** [**analysis**](dir_46c4498db40ce3dbd9ced60b5dc27dd1.md) **>** [**AccessAnalyzer.hpp**](AccessAnalyzer_8hpp.md)

[Go to the source code of this file](AccessAnalyzer_8hpp_source.md)

_Header file for access analysis functions in the astrea access library._ [More...](#detailed-description)

* `#include <memory>`
* `#include <stdexcept>`
* `#include <vector>`
* `#include <gtl/phmap.hpp>`
* `#include <astro/astro.fwd.hpp>`
* `#include <astro/frames/definitions.hpp>`
* `#include <astro/frames/framework/CartesianVector.hpp>`
* `#include <astro/systems/celestial_bodies/Earth/Earth.hpp>`
* `#include <astro/systems/celestial_body_utilities.hpp>`
* `#include <astro/time/Date.hpp>`
* `#include <units/units.hpp>`
* `#include <utilities/ProgressBar.hpp>`
* `#include <trace/analysis/PositionCache.hpp>`
* `#include <trace/analysis/SpatialIndex.hpp>`
* `#include <trace/platforms/sensors/Sensor.hpp>`
* `#include <trace/risesets/AccessArray.hpp>`
* `#include <trace/risesets/RiseSetArray.hpp>`
* `#include <trace/trace.fwd.hpp>`
* `#include <trace/types/typedefs.hpp>`













## Namespaces

| Type | Name |
| ---: | :--- |
| namespace | [**astrea**](namespaceastrea.md) <br> |
| namespace | [**trace**](namespaceastrea_1_1trace.md) <br> |


## Classes

| Type | Name |
| ---: | :--- |
| class | [**AccessAnalyzer**](classastrea_1_1trace_1_1AccessAnalyzer.md) <br>_Finds access windows between viewers, ground stations, and ground grids._  |


















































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
The documentation for this class was generated from the following file `astrea/trace/trace/analysis/AccessAnalyzer.hpp`

