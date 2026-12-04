

# File MeanKeplerian.ipp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**mean\_elements**](dir_5d9152e416ade7e7963a7f26c70cbc13.md) **>** [**MeanKeplerian.ipp**](MeanKeplerian_8ipp.md)

[Go to the documentation of this file](MeanKeplerian_8ipp.md)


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

#include <astro/state/mean_elements/mean_element_conversions.hpp>
#include <astro/state/orbital_elements/Keplerian.hpp>
#include <astro/utilities/conversions.hpp>

namespace astrea {
namespace astro {

template <IsFrame auto _frame_, MeanElementTheory _theory_>
MeanKeplerian<_frame_, _theory_>::MeanKeplerian(const Keplerian<_frame_>& osculating, const GravParam& mu)
    requires(has_osculating_conversion(_theory_))
{
    const Keplerian<_frame_> mean = detail::brouwer_map(osculating, detail::MeanOsculatingDirection::OSCULATING_TO_MEAN);

    get_semimajor()           = mean.get_semimajor();
    get_eccentricity()        = mean.get_eccentricity();
    get_inclination()         = mean.get_inclination();
    get_right_ascension()     = mean.get_right_ascension();
    get_argument_of_perigee() = mean.get_argument_of_perigee();
    get_mean_anomaly()        = wrap_angle(convert_true_anomaly_to_mean_anomaly(mean.get_true_anomaly(), mean.get_eccentricity()));
}

template <IsFrame auto _frame_>
template <MeanElementTheory theory>
    requires(has_osculating_conversion(theory))
Keplerian<_frame_>::Keplerian(const MeanKeplerian<_frame_, theory>& mean, const GravParam& mu) :
    Keplerian(detail::brouwer_map(
        Keplerian<_frame_>{ mean.get_semimajor(),
                            mean.get_eccentricity(),
                            mean.get_inclination(),
                            mean.get_right_ascension(),
                            mean.get_argument_of_perigee(),
                            convert_mean_anomaly_to_true_anomaly(mean.get_mean_anomaly(), mean.get_eccentricity()) },
        detail::MeanOsculatingDirection::MEAN_TO_OSCULATING))
{
}

template <IsFrame auto _frame_, MeanElementTheory _theory_>
MeanKeplerianPartial<_frame_, _theory_> MeanKeplerian<_frame_, _theory_>::get_secular_rates(const GravParam& mu) const
    requires(has_secular_rates(_theory_))
{
    using namespace mp_units;
    using namespace mp_units::si;
    using mp_units::si::unit_symbols::rad;

    const Unitless j2     = get_j2<_frame_.origin>();
    const Distance radius = get_equatorial_radius<_frame_.origin>();

    const Unitless eta        = sqrt(1.0 * one - get_eccentricity() * get_eccentricity());
    const Distance semilatus  = get_semimajor() * eta * eta;
    const Unitless j2Factor   = j2 * pow<2>(radius / semilatus);
    const Unitless cosI       = cos(get_inclination());
    const Unitless cosI2      = cosI * cosI;
    const AngularVelocity n   = sqrt(mu / pow<3>(get_semimajor())) * (1.0 * rad);

    return MeanKeplerianPartial<_frame_, _theory_>{ Velocity::zero(),
                                                    UnitlessPerTime::zero(),
                                                    AngularVelocity::zero(),
                                                    -1.5 * j2Factor * cosI * n,
                                                    0.75 * j2Factor * (5.0 * cosI2 - 1.0 * one) * n,
                                                    n * (1.0 * one + 0.75 * j2Factor * eta * (3.0 * cosI2 - 1.0 * one)) };
}

template <IsFrame auto _frame_, MeanElementTheory _theory_>
std::ostream& operator<<(std::ostream& os, MeanKeplerian<_frame_, _theory_> const& elements)
{
    os << "[";
    os << elements.get_semimajor() << ", ";
    os << elements.get_eccentricity() << ", ";
    os << elements.get_inclination() << ", ";
    os << elements.get_right_ascension() << ", ";
    os << elements.get_argument_of_perigee() << ", ";
    os << elements.get_mean_anomaly();
    os << "] (MeanKeplerian, " << mean_theory_to_string(_theory_) << ")";
    return os;
}

} // namespace astro
} // namespace astrea
```


