

# File MeanDsstEquinoctial.ipp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**mean\_elements**](dir_5d9152e416ade7e7963a7f26c70cbc13.md) **>** [**MeanDsstEquinoctial.ipp**](MeanDsstEquinoctial_8ipp.md)

[Go to the documentation of this file](MeanDsstEquinoctial_8ipp.md)


```C++
/*
 * The GNU Lesser General Public License (LGPL)
 *
 * Copyright (c) 2026 Jay Iuliano
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 */

#include <iostream>

#include <mp-units/math.h>
#include <mp-units/systems/si.h>
#include <mp-units/systems/si/math.h>

#include <astro/state/mean_elements/mean_element_utilities.hpp>
#include <astro/utilities/conversions.hpp>

namespace astrea {
namespace astro {

template <IsFrame auto _frame_, MeanElementTheory _theory_>
MeanDsstEquinoctial<_frame_, _theory_>::MeanDsstEquinoctial(const MeanKeplerian<_frame_, _theory_>& elements, const GravParam& mu)
{
    using namespace mp_units;
    using namespace mp_units::si;

    const Unitless& ecc  = elements.get_eccentricity();
    const Angle& raan    = elements.get_right_ascension();
    const Angle& argPer  = elements.get_argument_of_perigee();
    const Unitless tanHi = tan(elements.get_inclination() / 2.0);

    get_semimajor()      = elements.get_semimajor();
    get_h()              = ecc * sin(argPer + raan);
    get_k()              = ecc * cos(argPer + raan);
    get_p()              = tanHi * sin(raan);
    get_q()              = tanHi * cos(raan);
    get_mean_longitude() = wrap_angle(raan + argPer + elements.get_mean_anomaly());
}

template <IsFrame auto _frame_, MeanElementTheory _theory_>
MeanKeplerian<_frame_, _theory_>::MeanKeplerian(const MeanDsstEquinoctial<_frame_, _theory_>& elements, const GravParam& mu)
{
    using mp_units::sqrt;
    using mp_units::si::atan2;

    const Unitless& h = elements.get_h();
    const Unitless& k = elements.get_k();
    const Unitless& p = elements.get_p();
    const Unitless& q = elements.get_q();

    const Angle raan          = wrap_angle(atan2(p, q));
    const Angle argPerPlusRaan = atan2(h, k);

    get_semimajor()           = elements.get_semimajor();
    get_eccentricity()        = sqrt(h * h + k * k);
    get_inclination()         = wrap_angle(2.0 * atan2(sqrt(p * p + q * q), 1.0 * mp_units::one));
    get_right_ascension()     = raan;
    get_argument_of_perigee() = wrap_angle(argPerPlusRaan - raan);
    get_mean_anomaly()        = wrap_angle(elements.get_mean_longitude() - argPerPlusRaan);
}

template <IsFrame auto _frame_, MeanElementTheory _theory_>
std::ostream& operator<<(std::ostream& os, MeanDsstEquinoctial<_frame_, _theory_> const& elements)
{
    os << "[";
    os << elements.get_semimajor() << ", ";
    os << elements.get_h() << ", ";
    os << elements.get_k() << ", ";
    os << elements.get_p() << ", ";
    os << elements.get_q() << ", ";
    os << elements.get_mean_longitude();
    os << "] (MeanDsstEquinoctial, " << mean_theory_to_string(_theory_) << ")";
    return os;
}

} // namespace astro
} // namespace astrea
```


