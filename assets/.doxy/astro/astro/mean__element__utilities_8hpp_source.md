

# File mean\_element\_utilities.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**mean\_elements**](dir_5d9152e416ade7e7963a7f26c70cbc13.md) **>** [**mean\_element\_utilities.hpp**](mean__element__utilities_8hpp.md)

[Go to the documentation of this file](mean__element__utilities_8hpp.md)


```C++

#pragma once

#include <astro/types/enums.hpp>

namespace astrea {
namespace astro {

inline constexpr bool has_osculating_conversion(const MeanElementTheory theory)
{
    return theory == MeanElementTheory::BROUWER;
}

inline constexpr bool has_mean_motion_convention(const MeanElementTheory theory)
{
    return theory == MeanElementTheory::BROUWER || theory == MeanElementTheory::KOZAI || theory == MeanElementTheory::SGP4;
}

inline constexpr bool has_secular_rates(const MeanElementTheory theory)
{
    return theory == MeanElementTheory::BROUWER || theory == MeanElementTheory::KOZAI;
}

inline constexpr const char* mean_theory_to_string(const MeanElementTheory theory)
{
    switch (theory) {
        case MeanElementTheory::BROUWER: return "Brouwer";
        case MeanElementTheory::KOZAI: return "Kozai";
        case MeanElementTheory::SGP4: return "SGP4";
        case MeanElementTheory::DSST: return "DSST";
    }
    return "Unknown";
}

} // namespace astro
} // namespace astrea
```


