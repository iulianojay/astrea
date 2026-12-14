

# File ElementMatrix.hpp



[**FileList**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**framework**](dir_ea9aed3cba2b3a23cdf23ac27b695596.md) **>** [**ElementMatrix.hpp**](ElementMatrix_8hpp.md)

[Go to the source code of this file](ElementMatrix_8hpp_source.md)

_Header file for the ElementMatrix module._ [More...](#detailed-description)

* `#include <iomanip>`
* `#include <iostream>`
* `#include <tuple>`
* `#include <type_traits>`
* `#include <utility>`
* `#include <mp-units/framework/quantity_concepts.h>`
* `#include <mp-units/math.h>`
* `#include <units/units.hpp>`
* `#include <astro/state/framework/element_matrix_concepts.hpp>`
* `#include <astro/types/type_traits.hpp>`













## Namespaces

| Type | Name |
| ---: | :--- |
| namespace | [**astrea**](namespaceastrea.md) <br> |
| namespace | [**astro**](namespaceastrea_1_1astro.md) <br> |
| namespace | [**std**](namespacestd.md) <br> |


## Classes

| Type | Name |
| ---: | :--- |
| struct | [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) &lt;\_n\_row\_, \_n\_col\_, Elements\_T&gt;<br>_Forward declaration of the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _class template._ |
| struct | [**uniform\_element\_array\_impl&lt; size, Element\_T, std::index\_sequence&lt; I... &gt; &gt;**](structastrea_1_1astro_1_1uniform__element__array__impl_3_01size_00_01Element__T_00_01std_1_1inde505323003a2db73f98650448953019ea.md) &lt;size, typename Element\_T, I&gt;<br> |
| struct | [**tuple\_element&lt; I, astrea::astro::ElementMatrix&lt; \_n\_row\_, \_n\_col\_, Elements\_T... &gt; &gt;**](structstd_1_1tuple__element_3_01I_00_01astrea_1_1astro_1_1ElementMatrix_3_01__n__row___00_01__n_a0e4bc43031f973e60f75e0c17e99c2f.md) &lt;I, \_n\_row\_, \_n\_col\_, Elements\_T&gt;<br>_Specialization of std::tuple\_element for ElementMatrix._  |
| struct | [**tuple\_size&lt; astrea::astro::ElementMatrix&lt; \_n\_row\_, \_n\_col\_, Elements\_T... &gt; &gt;**](structstd_1_1tuple__size_3_01astrea_1_1astro_1_1ElementMatrix_3_01__n__row___00_01__n__col___00_01Elements__T_8_8_8_01_4_01_4.md) &lt;\_n\_row\_, \_n\_col\_, Elements\_T&gt;<br>_Specialization of std::tuple\_size for ElementMatrix._  |


















































## Detailed Description




**Author:**

Jay Iuliano ([iuliano.jay@gmail.com](mailto:iuliano.jay@gmail.com)) 




**Date:**

2026-06-01




**Copyright:**

Copyright (c) 2026 Jay Iuliano


The GNU Lesser General Public License (LGPL)


This file is part of Astrea. Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version. Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should have received a copy of the GNU General Public License along with Astrea. If not, see [https://www.gnu.org/licenses/](https://www.gnu.org/licenses/). 


    

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/framework/ElementMatrix.hpp`

