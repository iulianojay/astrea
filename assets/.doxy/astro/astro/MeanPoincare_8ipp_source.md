

# File MeanPoincare.ipp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**mean\_elements**](dir_5d9152e416ade7e7963a7f26c70cbc13.md) **>** [**MeanPoincare.ipp**](MeanPoincare_8ipp.md)

[Go to the documentation of this file](MeanPoincare_8ipp.md)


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

#include <astro/state/mean_elements/MeanDelaunay.hpp>
#include <astro/utilities/conversions.hpp>

namespace astrea {
namespace astro {

template <IsFrame auto _frame_, MeanElementTheory _theory_>
MeanPoincare<_frame_, _theory_>::MeanPoincare(const MeanKeplerian<_frame_, _theory_>& elements, const GravParam& mu)
{
    using namespace mp_units;
    using namespace mp_units::si;

    // Delaunay action variables, from which the Poincaré momenta follow
    const MeanDelaunay<_frame_, _theory_> delaunay(elements, mu);
    const SpecificAngularMomentum& L = delaunay.get_L();
    const SpecificAngularMomentum& G = delaunay.get_G();
    const SpecificAngularMomentum& H = delaunay.get_H();

    const Angle& raan                 = elements.get_right_ascension();
    const Angle argPerPlusRaan        = elements.get_argument_of_perigee() + raan;
    const PoincareMomentum eccMomentum = sqrt(2.0 * (L - G));
    const PoincareMomentum incMomentum = sqrt(2.0 * (G - H));

    get_lambda_momentum() = L;
    get_mean_longitude()  = wrap_angle(argPerPlusRaan + elements.get_mean_anomaly());
    get_xi()              = eccMomentum * cos(argPerPlusRaan);
    get_eta()             = -eccMomentum * sin(argPerPlusRaan);
    get_p()               = incMomentum * cos(raan);
    get_q()               = -incMomentum * sin(raan);
}

template <IsFrame auto _frame_, MeanElementTheory _theory_>
MeanKeplerian<_frame_, _theory_>::MeanKeplerian(const MeanPoincare<_frame_, _theory_>& elements, const GravParam& mu)
{
    using mp_units::si::atan2;

    const SpecificAngularMomentum& L = elements.get_lambda_momentum();
    const PoincareMomentum& xi       = elements.get_xi();
    const PoincareMomentum& eta      = elements.get_eta();
    const PoincareMomentum& p        = elements.get_p();
    const PoincareMomentum& q        = elements.get_q();

    const SpecificAngularMomentum G = L - (xi * xi + eta * eta) / 2.0;
    const SpecificAngularMomentum H = G - (p * p + q * q) / 2.0;

    const Angle raan           = wrap_angle(atan2(-q, p));
    const Angle argPerPlusRaan = atan2(-eta, xi);

    // The Delaunay action variables fix a, e and i
    const MeanDelaunay<_frame_, _theory_> delaunay{ L, G, H, 0.0 * mp_units::si::unit_symbols::rad, 0.0 * mp_units::si::unit_symbols::rad, raan };
    const MeanKeplerian<_frame_, _theory_> actions(delaunay, mu);

    get_semimajor()           = actions.get_semimajor();
    get_eccentricity()        = actions.get_eccentricity();
    get_inclination()         = actions.get_inclination();
    get_right_ascension()     = raan;
    get_argument_of_perigee() = wrap_angle(argPerPlusRaan - raan);
    get_mean_anomaly()        = wrap_angle(elements.get_mean_longitude() - argPerPlusRaan);
}

template <IsFrame auto _frame_, MeanElementTheory _theory_>
std::ostream& operator<<(std::ostream& os, MeanPoincare<_frame_, _theory_> const& elements)
{
    os << "[";
    os << elements.get_lambda_momentum() << ", ";
    os << elements.get_mean_longitude() << ", ";
    os << elements.get_xi() << ", ";
    os << elements.get_eta() << ", ";
    os << elements.get_p() << ", ";
    os << elements.get_q();
    os << "] (MeanPoincare, " << mean_theory_to_string(_theory_) << ")";
    return os;
}

} // namespace astro
} // namespace astrea
```


