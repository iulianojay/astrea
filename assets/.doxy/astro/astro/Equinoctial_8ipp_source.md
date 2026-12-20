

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
#include <astro/state/orbital_elements/Cartesian.hpp>
#include <astro/state/orbital_elements/Keplerian.hpp>
#include <astro/systems/system_utilities.hpp>
#include <astro/types/typedefs.hpp>
#include <astro/utilities/conversions.hpp>

namespace astrea {
namespace astro {

template <IsFrame auto _frame_>
Equinoctial<_frame_>::Equinoctial(const Cartesian<_frame_>& elements, const GravParam& mu)
{
    // Walker, M. J. H., B. Ireland, and J. Owens, “A Set of Modified Equinoctial Orbit Elements,” Celestial Mechanics, 36(4), 409–419 (1985)

    using namespace mp_units;
    using namespace mp_units::si;

    const auto r = elements.get_position();
    const auto v = elements.get_velocity();

    const auto h      = r.cross(v);
    const auto hHat   = h.direction();
    const auto eccVec = v.cross(h) / mu - r.direction();

    // Semilatus rectum
    get_semilatus() = pow<2>(h.norm()) / mu;

    // Non-dimensionalized parameters
    const auto hHatX = hHat.get_x();
    const auto hHatY = hHat.get_y();
    const auto hHatZ = hHat.get_z();

    get_k() = hHatX / (1.0 * one + hHatZ);
    get_h() = -hHatY / (1.0 * one + hHatZ);

    const auto sFactor = 1.0 * one + pow<2>(get_h()) + pow<2>(get_k());

    const auto fx   = 1.0 * one - pow<2>(get_k()) + pow<2>(get_h());
    const auto fy   = 2.0 * get_h() * get_k();
    const auto fz   = -2.0 * get_k();
    const auto fHat = Direction<_frame_>(fx, fy, fz) / sFactor;

    const auto gx   = 2.0 * get_h() * get_k();
    const auto gy   = 1.0 * one + pow<2>(get_k()) - pow<2>(get_h());
    const auto gz   = 2.0 * get_h();
    const auto gHat = Direction<_frame_>(gx, gy, gz) / sFactor;

    get_f()              = eccVec.dot(fHat);
    get_g()              = eccVec.dot(gHat);
    get_true_longitude() = wrap_angle(atan2(r.dot(gHat), r.dot(fHat)));
}

template <IsFrame auto _frame_>
Equinoctial<_frame_>::Equinoctial(const Keplerian<_frame_>& elements, const GravParam& mu)
{
    using namespace mp_units;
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

} // namespace astro
} // namespace astrea
```


