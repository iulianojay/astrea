

# File State.hpp



[**FileList**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**State.hpp**](State_8hpp.md)

[Go to the source code of this file](State_8hpp_source.md)

_Class representing the state of an astronomical object._ [More...](#detailed-description)

* `#include "dynamics/StateTransitionMatrix.hpp"`
* `#include <iosfwd>`
* `#include <optional>`
* `#include <astro/frames/definitions/dynamic_frames/tags.hpp>`
* `#include <astro/state/UserDefinedState.hpp>`
* `#include <astro/state/attitude/Attitude.hpp>`
* `#include <astro/state/attitude/Quaternion.hpp>`
* `#include <astro/state/dynamics.hpp>`
* `#include <astro/state/orbital_elements/OrbitalElements.hpp>`
* `#include <astro/systems/celestial_body_utilities.hpp>`
* `#include <astro/systems/system_utilities.hpp>`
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
| class | [**State**](classastrea_1_1astro_1_1State.md) <br>_Class representing the state of an astronomical object. This class encapsulates the orbital elements, epoch, and the astrodynamics system that the state belongs to. It also optionally includes the attitude of the object as a quaternion._  |
| class | [**StatePartial**](classastrea_1_1astro_1_1StatePartial.md) <br> |


















































## Detailed Description




**Author:**

Jay Iuliano ([iuliano.jay@gmail.com](mailto:iuliano.jay@gmail.com)) 




**Date:**

2025-08-02




**Copyright:**

Copyright (c) 2025-2026 Jay Iuliano


The GNU Lesser General Public License (LGPL)


This file is part of Astrea. Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version. Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should have received a copy of the GNU General Public License along with Astrea. If not, see [https://www.gnu.org/licenses/](https://www.gnu.org/licenses/). 


    

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/State.hpp`

