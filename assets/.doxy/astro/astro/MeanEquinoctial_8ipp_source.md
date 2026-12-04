

# File MeanEquinoctial.ipp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**mean\_elements**](dir_5d9152e416ade7e7963a7f26c70cbc13.md) **>** [**MeanEquinoctial.ipp**](MeanEquinoctial_8ipp.md)

[Go to the documentation of this file](MeanEquinoctial_8ipp.md)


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

#include <astro/state/orbital_elements/Equinoctial.hpp>
#include <astro/utilities/conversions.hpp>

namespace astrea {
namespace astro {

template <IsFrame auto _frame_, MeanElementTheory _theory_>
MeanEquinoctial<_frame_, _theory_>::MeanEquinoctial(const MeanKeplerian<_frame_, _theory_>& elements, const GravParam& mu)
{
    using namespace mp_units;
    using namespace mp_units::si;

    const auto& a      = elements.get_semimajor();
    const auto& ecc    = elements.get_eccentricity();
    const auto& inc    = elements.get_inclination();
    const auto& raan   = elements.get_right_ascension();
    const auto& argPer = elements.get_argument_of_perigee();
    const auto& anom   = elements.get_mean_anomaly();

    get_semilatus() = a * (1 - ecc * ecc);

    get_f() = ecc * cos(argPer + raan);
    get_g() = ecc * sin(argPer + raan);
    get_h() = tan(inc / 2.0) * cos(raan);
    get_k() = tan(inc / 2.0) * sin(raan);

    get_mean_longitude() = wrap_angle(raan + argPer + anom);
}

template <IsFrame auto _frame_, MeanElementTheory _theory_>
MeanEquinoctial<_frame_, _theory_>::MeanEquinoctial(const Equinoctial<_frame_>& osculating, const GravParam& mu)
    requires(has_osculating_conversion(_theory_))
    :
    MeanEquinoctial(MeanKeplerian<_frame_, _theory_>(Keplerian<_frame_>(osculating, mu), mu), mu)
{
}

template <IsFrame auto _frame_, MeanElementTheory _theory_>
MeanKeplerian<_frame_, _theory_>::MeanKeplerian(const MeanEquinoctial<_frame_, _theory_>& elements, const GravParam& mu)
{
    using mp_units::sqrt;
    using mp_units::si::atan2;

    const auto& semilatus = elements.get_semilatus();
    const auto& f         = elements.get_f();
    const auto& g         = elements.get_g();
    const auto& h         = elements.get_h();
    const auto& k         = elements.get_k();

    const auto eccSq      = f * f + g * g;
    const auto hSqPlusKSq = h * h + k * k;

    get_semimajor()           = semilatus / (1 - eccSq);
    get_eccentricity()        = sqrt(eccSq);
    get_inclination()         = wrap_angle(atan2(2.0 * sqrt(hSqPlusKSq), 1 - hSqPlusKSq));
    get_right_ascension()     = wrap_angle(atan2(k, h));
    get_argument_of_perigee() = wrap_angle(atan2(g * h - f * k, f * h + g * k));
    get_mean_anomaly()        = wrap_angle(elements.get_mean_longitude() - (get_right_ascension() + get_argument_of_perigee()));
}

template <IsFrame auto _frame_>
template <MeanElementTheory theory>
    requires(has_osculating_conversion(theory))
Equinoctial<_frame_>::Equinoctial(const MeanEquinoctial<_frame_, theory>& elements, const GravParam& mu) :
    Equinoctial(Keplerian<_frame_>(MeanKeplerian<_frame_, theory>(elements, mu), mu), mu)
{
}

template <IsFrame auto _frame_, MeanElementTheory _theory_>
MeanEquinoctialPartial<_frame_, _theory_> MeanEquinoctial<_frame_, _theory_>::get_secular_rates(const GravParam& mu) const
    requires(has_secular_rates(_theory_))
{
    const MeanKeplerian<_frame_, _theory_> keplerian(*this, mu);
    const MeanKeplerianPartial<_frame_, _theory_> rates = keplerian.get_secular_rates(mu);

    const AngularVelocity& raanRate  = rates.get_right_ascension_rate();
    const AngularVelocity& argPerRate = rates.get_argument_of_perigee_rate();
    const AngularVelocity longitudeRate = raanRate + argPerRate;

    // f = e cos(Ω + ω), g = e sin(Ω + ω), h = tan(i/2) cos(Ω), k = tan(i/2) sin(Ω), with a, e and i constant on average
    return MeanEquinoctialPartial<_frame_, _theory_>{ Velocity::zero(),
                                                      -get_g() * longitudeRate / (1.0 * mp_units::si::unit_symbols::rad),
                                                      get_f() * longitudeRate / (1.0 * mp_units::si::unit_symbols::rad),
                                                      -get_k() * raanRate / (1.0 * mp_units::si::unit_symbols::rad),
                                                      get_h() * raanRate / (1.0 * mp_units::si::unit_symbols::rad),
                                                      longitudeRate + rates.get_mean_anomaly_rate() };
}

template <IsFrame auto _frame_, MeanElementTheory _theory_>
std::ostream& operator<<(std::ostream& os, MeanEquinoctial<_frame_, _theory_> const& elements)
{
    os << "[";
    os << elements.get_semilatus() << ", ";
    os << elements.get_f() << ", ";
    os << elements.get_g() << ", ";
    os << elements.get_h() << ", ";
    os << elements.get_k() << ", ";
    os << elements.get_mean_longitude();
    os << "] (MeanEquinoctial, " << mean_theory_to_string(_theory_) << ")";
    return os;
}

} // namespace astro
} // namespace astrea
```


