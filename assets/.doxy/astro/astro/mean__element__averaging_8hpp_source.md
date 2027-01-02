

# File mean\_element\_averaging.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**mean\_elements**](dir_5d9152e416ade7e7963a7f26c70cbc13.md) **>** [**mean\_element\_averaging.hpp**](mean__element__averaging_8hpp.md)

[Go to the documentation of this file](mean__element__averaging_8hpp.md)


```C++

#pragma once

#include <cstddef>

#include <astro/astro.fwd.hpp>
#include <astro/state/MeanElementSet.hpp>
#include <astro/systems/celestial_body_utilities.hpp>

namespace astrea {
namespace astro {

MeanElementSet compute_mean_element_set(
    const State& state,
    Integrator& integrator,
    const Vehicle& vehicle,
    std::size_t revolutions          = 1,
    std::size_t samplesPerRevolution = 64,
    const GravParam& mu              = get_mu<frames::primary.origin>()
);

} // namespace astro
} // namespace astrea
```


