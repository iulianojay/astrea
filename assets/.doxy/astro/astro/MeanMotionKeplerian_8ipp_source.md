

# File MeanMotionKeplerian.ipp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**mean\_elements**](dir_5d9152e416ade7e7963a7f26c70cbc13.md) **>** [**MeanMotionKeplerian.ipp**](MeanMotionKeplerian_8ipp.md)

[Go to the documentation of this file](MeanMotionKeplerian_8ipp.md)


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

#include <astro/state/mean_elements/mean_element_conversions.hpp>

namespace astrea {
namespace astro {

template <IsFrame auto _frame_, MeanElementTheory _theory_>
MeanMotionKeplerian<_frame_, _theory_>::MeanMotionKeplerian(const MeanKeplerian<_frame_, _theory_>& elements, const GravParam& mu)
    requires(has_mean_motion_convention(_theory_))
{
    get_mean_motion() = detail::mean_motion_from_semimajor<_frame_>(
        elements.get_semimajor(), elements.get_eccentricity(), elements.get_inclination(), mu
    );
    get_eccentricity()        = elements.get_eccentricity();
    get_inclination()         = elements.get_inclination();
    get_right_ascension()     = elements.get_right_ascension();
    get_argument_of_perigee() = elements.get_argument_of_perigee();
    get_mean_anomaly()        = elements.get_mean_anomaly();
}

template <IsFrame auto _frame_, MeanElementTheory _theory_>
MeanKeplerian<_frame_, _theory_>::MeanKeplerian(const MeanMotionKeplerian<_frame_, _theory_>& elements, const GravParam& mu)
    requires(has_mean_motion_convention(_theory_))
{
    get_semimajor() = detail::semimajor_from_mean_motion<_frame_>(
        elements.get_mean_motion(), elements.get_eccentricity(), elements.get_inclination(), mu
    );
    get_eccentricity()        = elements.get_eccentricity();
    get_inclination()         = elements.get_inclination();
    get_right_ascension()     = elements.get_right_ascension();
    get_argument_of_perigee() = elements.get_argument_of_perigee();
    get_mean_anomaly()        = elements.get_mean_anomaly();
}

template <IsFrame auto _frame_, MeanElementTheory _theory_>
std::ostream& operator<<(std::ostream& os, MeanMotionKeplerian<_frame_, _theory_> const& elements)
{
    os << "[";
    os << elements.get_mean_motion() << ", ";
    os << elements.get_eccentricity() << ", ";
    os << elements.get_inclination() << ", ";
    os << elements.get_right_ascension() << ", ";
    os << elements.get_argument_of_perigee() << ", ";
    os << elements.get_mean_anomaly();
    os << "] (MeanMotionKeplerian, " << mean_theory_to_string(_theory_) << ")";
    return os;
}

} // namespace astro
} // namespace astrea
```


