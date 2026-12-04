

# Struct astrea::astro::IsCompatibleElementMatrixImpl&lt; ElementMatrix&lt; n\_row, n\_col, elements... &gt;, ElementMatrix&lt; n\_row\_u, n\_col\_u, elements\_u... &gt; &gt;

**template &lt;std::size\_t n\_row, std::size\_t n\_col, std::size\_t n\_row\_u, std::size\_t n\_col\_u, typename... elements, typename... elements\_u&gt;**



[**ClassList**](annotated.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md) **>** [**IsCompatibleElementMatrixImpl&lt; ElementMatrix&lt; n\_row, n\_col, elements... &gt;, ElementMatrix&lt; n\_row\_u, n\_col\_u, elements\_u... &gt; &gt;**](structastrea_1_1astro_1_1IsCompatibleElementMatrixImpl_3_01ElementMatrix_3_01n__row_00_01n__col_48e062debeff01117e89cd31bdb30c6b.md)



_Specialization of_ [_**IsCompatibleElementMatrixImpl**_](structastrea_1_1astro_1_1IsCompatibleElementMatrixImpl.md) _for two_[_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _types._[More...](#detailed-description)

* `#include <element_matrix_concepts.hpp>`



Inherits the following classes: std::false_type,  std::bool_constant<(std::is_convertible_v< elements, elements_u > &&...)>






























































## Detailed Description




**Template parameters:**


* `n_row` The number of rows in the first [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md). 
* `n_col` The number of columns in the first [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md). 
* `n_row_u` The number of rows in the second [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md). 
* `n_col_u` The number of columns in the second [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md). 
* `elements` The types of the elements in the first [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md). 
* `elements_u` The types of the elements in the second [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md). 




    

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/state/framework/element_matrix_concepts.hpp`

