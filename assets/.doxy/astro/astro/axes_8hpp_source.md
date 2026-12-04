

# File axes.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**frames**](dir_45ba6462728f0c3fdeb841915d341ea3.md) **>** [**definitions**](dir_0fbce91be2e6463cb25c5b2d70c0c29c.md) **>** [**axes.hpp**](axes_8hpp.md)

[Go to the documentation of this file](axes_8hpp.md)


```C++

#pragma once

#include <astro/frames/framework/Axis.hpp>

namespace astrea {
namespace astro {

namespace axes {

inline constexpr struct icrf final : Axis<"ICRF"> {
    // x - Measured, meant to coincide with EME2000 X-axis at J2000
    // z - Measured, meant to coincide with EME2000 Z-axis at J2000
} icrf;

inline constexpr struct j2000 final : Axis<"EME2000", icrf> {
    // x - mean equator and equinox of date at J2000
    // z - mean pole of date at J2000
} j2000;

// TODO: This is a bit out of line with the reference axis definitions attached to the celestial bodies
// Both might need a refactor. For now, it's fine.
inline constexpr struct cep : Axis<"Earth Celestial Pole", icrf> {
    // x - mean equator and equinox of date at J2000
    // z - mean pole of date at J2000
} cep;

inline constexpr struct teme final : Axis<"TEME", icrf> {
    // x - mean equinox of date
    // z - true pole of date
    // The true equator, mean equinox frame in which SGP4 general perturbations (TLE/OMM) data are published. It is the
    // Earth's true-of-date frame rotated about the pole by the equation of the equinoxes.
} teme;

} // namespace axes

} // namespace astro
} // namespace astrea
```


