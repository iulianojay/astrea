

# File Equinoctial.ipp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**orbital\_elements**](dir_6eb62f1e639545772a8b9a71f7b1d0b7.md) **>** [**Equinoctial.ipp**](Equinoctial_8ipp.md)

[Go to the documentation of this file](Equinoctial_8ipp.md)


```C++
/*
 * The GNU Lesser General Public License (LGPL)
 *
 * Copyright (c) 2025-2026 Jay Iuliano
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 */

#include <iomanip>
#include <iostream>

#include <mp-units/math.h>
#include <mp-units/systems/si.h>
#include <mp-units/systems/si/math.h>

#include <math/interpolation.hpp>

#include <astro/frames/definitions/transformations.hpp>
#include <astro/state/orbital_elements/Keplerian.hpp>
#include <astro/systems/system_utilities.hpp>
#include <astro/types/typedefs.hpp>
#include <astro/utilities/conversions.hpp>

namespace astrea {
namespace astro {

template <IsFrame auto _frame_>
Equinoctial<_frame_>::Equinoctial(const Keplerian<_frame_>& elements, const GravParam& mu)
{
    using namespace mp_units;
    using namespace mp_units::si;
    using namespace mp_units::si;

    // Get r and v
    const auto& a      = elements.get_semimajor();
    const auto& ecc    = elements.get_eccentricity();
    const auto& inc    = elements.get_inclination();
    const auto& raan   = elements.get_right_ascension();
    const auto& argPer = elements.get_argument_of_perigee();
    const auto& theta  = elements.get_true_anomaly();

    // Semilatus rectum
    get_semilatus() = a * (1 - ecc * ecc);

    // Non-dimensionalized parameters
    get_f() = ecc * cos(argPer + raan);
    get_g() = ecc * sin(argPer + raan);
    get_h() = tan(inc / 2.0) * cos(raan);
    get_k() = tan(inc / 2.0) * sin(raan);

    // True longitude
    get_true_longitude() = wrap_angle(raan + argPer + theta);
}

template <IsFrame auto _frame_>
std::ostream& operator<<(std::ostream& os, Equinoctial<_frame_> const& elements)
{
    os << "[";
    os << elements.get_semilatus() << ", ";
    os << elements.get_f() << ", ";
    os << elements.get_g() << ", ";
    os << elements.get_h() << ", ";
    os << elements.get_k() << ", ";
    os << elements.get_true_longitude();
    os << "] (Equinoctial)";
    return os;
}

template <IsFrame auto _frame_>
std::ostream& operator<<(std::ostream& os, EquinoctialPartial<_frame_> const& elements)
{
    os << "[";
    os << elements.template get<0>() << ", ";
    os << elements.template get<1>() << ", ";
    os << elements.template get<2>() << ", ";
    os << elements.template get<3>() << ", ";
    os << elements.template get<4>() << ", ";
    os << elements.template get<5>();
    os << "] (EquinoctialPartial)";
    return os;
}

} // namespace astro
} // namespace astrea
```


