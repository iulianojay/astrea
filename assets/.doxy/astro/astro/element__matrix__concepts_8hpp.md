

# File element\_matrix\_concepts.hpp



[**FileList**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**framework**](dir_ea9aed3cba2b3a23cdf23ac27b695596.md) **>** [**element\_matrix\_concepts.hpp**](element__matrix__concepts_8hpp.md)

[Go to the source code of this file](element__matrix__concepts_8hpp_source.md)

_Header file for the ElementMatrix concepts._ [More...](#detailed-description)

* `#include <tuple>`
* `#include <type_traits>`
* `#include <utility>`













## Namespaces

| Type | Name |
| ---: | :--- |
| namespace | [**astrea**](namespaceastrea.md) <br> |
| namespace | [**astro**](namespaceastrea_1_1astro.md) <br> |


## Classes

| Type | Name |
| ---: | :--- |
| struct | [**ElementMatrixElementTypes**](structastrea_1_1astro_1_1ElementMatrixElementTypes.md) &lt;typename T&gt;<br>_Helper trait that exposes the ordered element type list for_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _types._ |
| struct | [**ElementMatrixElementTypes&lt; ElementMatrix&lt; n\_row, n\_col, elements... &gt; &gt;**](structastrea_1_1astro_1_1ElementMatrixElementTypes_3_01ElementMatrix_3_01n__row_00_01n__col_00_01elements_8_8_8_01_4_01_4.md) &lt;n\_row, n\_col, elements&gt;<br> |
| struct | [**IsCompatibleElementMatrixImpl**](structastrea_1_1astro_1_1IsCompatibleElementMatrixImpl.md) &lt;typename T1, typename T2&gt;<br>_Helper struct to determine if two ElementMatrices are compatible for operations._  |
| struct | [**IsCompatibleElementMatrixImpl&lt; ElementMatrix&lt; n\_row, n\_col, elements... &gt;, ElementMatrix&lt; n\_row\_u, n\_col\_u, elements\_u... &gt; &gt;**](structastrea_1_1astro_1_1IsCompatibleElementMatrixImpl_3_01ElementMatrix_3_01n__row_00_01n__col_48e062debeff01117e89cd31bdb30c6b.md) &lt;n\_row, n\_col, n\_row\_u, n\_col\_u, elements, elements\_u&gt;<br>_Specialization of_ [_**IsCompatibleElementMatrixImpl**_](structastrea_1_1astro_1_1IsCompatibleElementMatrixImpl.md) _for two_[_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _types._ |
| struct | [**IsElementMatrixT**](structastrea_1_1astro_1_1IsElementMatrixT.md) &lt;typename T&gt;<br>_Helper struct to check if a type is an_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |
| struct | [**IsElementMatrixT&lt; ElementMatrix&lt; R, C, Es... &gt; &gt;**](structastrea_1_1astro_1_1IsElementMatrixT_3_01ElementMatrix_3_01R_00_01C_00_01Es_8_8_8_01_4_01_4.md) &lt;R, C, Es&gt;<br>_Specialization of_ [_**IsElementMatrixT**_](structastrea_1_1astro_1_1IsElementMatrixT.md) _for_[_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _types._ |


















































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
The documentation for this class was generated from the following file `astrea/astro/astro/state/framework/element_matrix_concepts.hpp`

