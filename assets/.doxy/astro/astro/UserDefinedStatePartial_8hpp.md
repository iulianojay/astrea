

# File UserDefinedStatePartial.hpp



[**FileList**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**UserDefinedStatePartial.hpp**](UserDefinedStatePartial_8hpp.md)

[Go to the source code of this file](UserDefinedStatePartial_8hpp_source.md)

_Type-erased wrapper for user-defined state partial extensions._ [More...](#detailed-description)

* `#include <cassert>`
* `#include <concepts>`
* `#include <iosfwd>`
* `#include <memory>`
* `#include <stdexcept>`
* `#include <string>`
* `#include <type_traits>`
* `#include <typeinfo>`
* `#include <utility>`
* `#include <vector>`
* `#include <astro/state/UserDefinedState.hpp>`
* `#include <astro/types/concepts.hpp>`
* `#include <astro/types/type_traits.hpp>`













## Namespaces

| Type | Name |
| ---: | :--- |
| namespace | [**astrea**](namespaceastrea.md) <br> |
| namespace | [**astro**](namespaceastrea_1_1astro.md) <br> |
| namespace | [**detail**](namespaceastrea_1_1astro_1_1detail.md) <br> |


## Classes

| Type | Name |
| ---: | :--- |
| class | [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) <br>_Type-erased wrapper for user-defined state partial extensions._  |
| struct | [**NullUserDefinedStatePartial**](structastrea_1_1astro_1_1detail_1_1NullUserDefinedStatePartial.md) <br>_A null implementation of a user-defined state partial, used as a default._  |
| struct | [**UserDefinedStatePartialInner**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInner.md) &lt;typename T&gt;<br>_Template class for type-erased user-defined state partial implementations._  |
| struct | [**UserDefinedStatePartialInnerBase**](structastrea_1_1astro_1_1detail_1_1UserDefinedStatePartialInnerBase.md) <br>_Base class for type-erased user-defined state partial implementations._  |


















































## Detailed Description




**Author:**

Jay Iuliano ([iuliano.jay@gmail.com](mailto:iuliano.jay@gmail.com)) 




**Date:**

2026-09-19




**Copyright:**

Copyright (c) 2025-2026 Jay Iuliano


The GNU Lesser General Public License (LGPL)


This file is part of Astrea. Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version. Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should have received a copy of the GNU General Public License along with Astrea. If not, see [https://www.gnu.org/licenses/](https://www.gnu.org/licenses/). 


    

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/UserDefinedStatePartial.hpp`

