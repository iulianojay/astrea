

# File ThrustProfile.hpp



[**FileList**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**platforms**](dir_2552b27872b33d254ad75ac21654b66a.md) **>** [**vehicles**](dir_6209fec1d31cfd277683fcd634983a45.md) **>** [**ThrustProfile.hpp**](ThrustProfile_8hpp.md)

[Go to the source code of this file](ThrustProfile_8hpp_source.md)

_A piecewise-constant thrust-acceleration profile expressed in the local orbital (RIC) frame._ [More...](#detailed-description)

* `#include <optional>`
* `#include <vector>`
* `#include <units/units.hpp>`
* `#include <astro/frames/definitions/dynamic_frames/tags.hpp>`
* `#include <astro/frames/definitions/primary_frame.hpp>`
* `#include <astro/time/Date.hpp>`
* `#include <astro/types/typedefs.hpp>`













## Namespaces

| Type | Name |
| ---: | :--- |
| namespace | [**astrea**](namespaceastrea.md) <br> |
| namespace | [**astro**](namespaceastrea_1_1astro.md) <br> |


## Classes

| Type | Name |
| ---: | :--- |
| struct | [**ThrustInterval**](structastrea_1_1astro_1_1ThrustInterval.md) <br>_A window of constant thrust acceleration with a constant direction in the local orbital frame._  |
| class | [**ThrustProfile**](classastrea_1_1astro_1_1ThrustProfile.md) <br>_A time-ordered set of non-overlapping constant-thrust intervals; no thrust outside them._  |


















































## Detailed Description




**Author:**

Jay Iuliano ([iuliano.jay@gmail.com](mailto:iuliano.jay@gmail.com)) 




**Date:**

2026-12-29




**Copyright:**

Copyright (c) 2026 Jay Iuliano


The GNU Lesser General Public License (LGPL)


This file is part of Astrea. Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version. Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should have received a copy of the GNU General Public License along with Astrea. If not, see [https://www.gnu.org/licenses/](https://www.gnu.org/licenses/). 


    

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/platforms/vehicles/ThrustProfile.hpp`

