

# File RungeKuttaIntegrator.hpp



[**FileList**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**propagation**](dir_55ae0edd352c6621ebfa1115f28a0fff.md) **>** [**numerical**](dir_89452d20321c19f5539a283cd906a79c.md) **>** [**RungeKuttaIntegrator.hpp**](RungeKuttaIntegrator_8hpp.md)

[Go to the source code of this file](RungeKuttaIntegrator_8hpp_source.md)

_Adaptive Runge-Kutta stepping shared by every astro integrator._ [More...](#detailed-description)

* `#include <array>`
* `#include <cstddef>`
* `#include <iostream>`
* `#include <stdexcept>`
* `#include <utility>`
* `#include <mp-units/math.h>`
* `#include <mp-units/systems/si.h>`
* `#include <units/units.hpp>`
* `#include <astro/astro.fwd.hpp>`
* `#include <astro/propagation/numerical/butcher_tableau.hpp>`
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
| struct | [**IntegratorSettings**](structastrea_1_1astro_1_1IntegratorSettings.md) <br>_Settings shared by every integrator._  |
| class | [**RungeKuttaIntegrator**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md) &lt;class Derived, class Value, class Rate&gt;<br>_Adaptive (or fixed-step) explicit Runge-Kutta integration of a strongly-typed value._  |
| struct | [**StepEventOutcome**](structastrea_1_1astro_1_1StepEventOutcome.md) <br>_What an integrator's event hook reports before each step._  |


















































## Detailed Description




**Author:**

Jay Iuliano ([iuliano.jay@gmail.com](mailto:iuliano.jay@gmail.com)) 




**Date:**

2026-12-30




**Copyright:**

Copyright (c) 2025-2026 Jay Iuliano


The GNU Lesser General Public License (LGPL)


This file is part of Astrea. Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version. Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should have received a copy of the GNU General Public License along with Astrea. If not, see [https://www.gnu.org/licenses/](https://www.gnu.org/licenses/). 


    

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/propagation/numerical/RungeKuttaIntegrator.hpp`

