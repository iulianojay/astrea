

# File celestial\_body\_utilities.hpp



[**FileList**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**systems**](dir_a5d35e082abd602943cf6d70fa2a6872.md) **>** [**celestial\_body\_utilities.hpp**](celestial__body__utilities_8hpp.md)

[Go to the source code of this file](celestial__body__utilities_8hpp_source.md)

_Template function definitions for celestial body property accessors and orbital computations._ [More...](#detailed-description)

* `#include <string>`
* `#include <mp-units/systems/si.h>`
* `#include <astro/utilities/conversions.hpp>`
* `#include <math/chebyshev_util.hpp>`
* `#include <units/units.hpp>`
* `#include <astro/frames/framework/CartesianVector.hpp>`
* `#include <astro/systems/Barycenter.hpp>`
* `#include <astro/systems/CelestialBody.hpp>`
* `#include <astro/systems/CelestialBodyParameters.hpp>`
* `#include <astro/systems/system_concepts.hpp>`
* `#include <astro/time/Date.hpp>`
* `#include <astro/types/enums.hpp>`













## Namespaces

| Type | Name |
| ---: | :--- |
| namespace | [**astrea**](namespaceastrea.md) <br> |
| namespace | [**astro**](namespaceastrea_1_1astro.md) <br> |




















































## Detailed Description




**Author:**

Jay Iuliano ([iuliano.jay@gmail.com](mailto:iuliano.jay@gmail.com))


Separated from [**CelestialBody.hpp**](CelestialBody_8hpp.md) to break the circular include chain: [**CelestialBody.hpp**](CelestialBody_8hpp.md) -&gt; [**CelestialBodyParameters.hpp**](CelestialBodyParameters_8hpp.md) -&gt; [**Date.hpp**](Date_8hpp.md) -&gt; [**CelestialBody.hpp**](CelestialBody_8hpp.md) 

**Date:**

2025-08-02




**Copyright:**

Copyright (c) 2025-2026 Jay Iuliano


The GNU Lesser General Public License (LGPL)


This file is part of Astrea. Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version. Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should have received a copy of the GNU General Public License along with Astrea. If not, see [https://www.gnu.org/licenses/](https://www.gnu.org/licenses/). 


    

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/systems/celestial_body_utilities.hpp`

