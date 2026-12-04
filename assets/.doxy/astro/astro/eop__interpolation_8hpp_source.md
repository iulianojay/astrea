

# File eop\_interpolation.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**systems**](dir_a5d35e082abd602943cf6d70fa2a6872.md) **>** [**eop\_interpolation.hpp**](eop__interpolation_8hpp.md)

[Go to the documentation of this file](eop__interpolation_8hpp.md)


```C++

#pragma once

#include <cstddef>

#include <units/units.hpp>

#include <astro/eop/EarthOrientationParameters.hpp>
#include <astro/time/Date.hpp>

namespace astrea {
namespace astro {
namespace eop {

struct EopInterpolant {
    const EarthOrientationParameters::EopRow& lower; 
    const EarthOrientationParameters::EopRow& upper; 
    Unitless fraction;                               

    template <typename Value_T>
    constexpr Value_T interpolate(Value_T EarthOrientationParameters::EopRow::* field) const noexcept
    {
        return lower.*field + fraction * (upper.*field - lower.*field);
    }
};

inline EopInterpolant get_eop_interpolant(const Date& date) noexcept
{
    using mp_units::one;

    static const auto& DATA = EarthOrientationParameters::DATA;
    static const auto MJD0  = DATA.front().MJD;
    static const auto MJDN  = DATA.back().MJD;
    static const auto STEP  = DATA[1].MJD - DATA[0].MJD;

    if (date <= MJD0) { return { DATA.front(), DATA.front(), 0.0 * one }; }
    else if (date >= MJDN) {
        return { DATA.back(), DATA.back(), 0.0 * one };
    }

    // Assume the step is consistent (which it seems to be) and that the data is sorted by MJD (which it seems to be)
    // TODO: Add introspective properties to the EOP data to allow for more robust searching (e.g., binary search, etc.)
    const auto guessIdx = static_cast<std::size_t>((date - MJD0) / STEP);
    const auto& row     = DATA[guessIdx];

    if (row.MJD == date) { return { row, row, 0.0 * one }; }
    else if (row.MJD > date) {
        const auto& prevRow = DATA[guessIdx - 1];
        return { prevRow, row, (date - prevRow.MJD) / (row.MJD - prevRow.MJD) };
    }

    const auto& nextRow = DATA[guessIdx + 1];
    return { row, nextRow, (date - row.MJD) / (nextRow.MJD - row.MJD) };
}

} // namespace eop
} // namespace astro
} // namespace astrea
```


