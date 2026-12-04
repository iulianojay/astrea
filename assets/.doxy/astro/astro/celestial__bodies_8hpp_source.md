

# File celestial\_bodies.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**systems**](dir_a5d35e082abd602943cf6d70fa2a6872.md) **>** [**celestial\_bodies.hpp**](celestial__bodies_8hpp.md)

[Go to the documentation of this file](celestial__bodies_8hpp.md)


```C++

#pragma once

#include <astro/systems/celestial_bodies_impl.hpp>

// Keplerian-approximation fallback for get_position_at / get_velocity_at.
// Included AFTER all planet specializations so the fallback primary-template
// definition does not shadow any explicit specialization.
#include <astro/systems/default_celestial_body_orbits.hpp>
```


