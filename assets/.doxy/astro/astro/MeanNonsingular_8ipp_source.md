

# File MeanNonsingular.ipp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**mean\_elements**](dir_5d9152e416ade7e7963a7f26c70cbc13.md) **>** [**MeanNonsingular.ipp**](MeanNonsingular_8ipp.md)

[Go to the documentation of this file](MeanNonsingular_8ipp.md)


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
MeanNonsingular<_frame_, _theory_>::MeanNonsingular(const MeanKeplerian<_frame_, _theory_>& elements, const GravParam& mu)
{
    using namespace mp_units;
    using namespace mp_units::si;

    const Unitless& ecc    = elements.get_eccentricity();
    const Angle& argPer    = elements.get_argument_of_perigee();

    get_semimajor()           = elements.get_semimajor();
    get_argument_of_latitude() = wrap_angle(argPer + elements.get_mean_anomaly());
    get_inclination()         = elements.get_inclination();
    get_q1()                  = ecc * cos(argPer);
    get_q2()                  = ecc * sin(argPer);
    get_right_ascension()     = elements.get_right_ascension();
}

template <IsFrame auto _frame_, MeanElementTheory _theory_>
MeanKeplerian<_frame_, _theory_>::MeanKeplerian(const MeanNonsingular<_frame_, _theory_>& elements, const GravParam& mu)
{
    using mp_units::sqrt;
    using mp_units::si::atan2;

    const Unitless& q1 = elements.get_q1();
    const Unitless& q2 = elements.get_q2();

    const Angle argPer = wrap_angle(atan2(q2, q1));

    get_semimajor()           = elements.get_semimajor();
    get_eccentricity()        = sqrt(q1 * q1 + q2 * q2);
    get_inclination()         = elements.get_inclination();
    get_right_ascension()     = elements.get_right_ascension();
    get_argument_of_perigee() = argPer;
    get_mean_anomaly()        = wrap_angle(elements.get_argument_of_latitude() - argPer);
}

template <IsFrame auto _frame_, MeanElementTheory _theory_>
std::ostream& operator<<(std::ostream& os, MeanNonsingular<_frame_, _theory_> const& elements)
{
    os << "[";
    os << elements.get_semimajor() << ", ";
    os << elements.get_argument_of_latitude() << ", ";
    os << elements.get_inclination() << ", ";
    os << elements.get_q1() << ", ";
    os << elements.get_q2() << ", ";
    os << elements.get_right_ascension();
    os << "] (MeanNonsingular, " << mean_theory_to_string(_theory_) << ")";
    return os;
}

} // namespace astro
} // namespace astrea
```


