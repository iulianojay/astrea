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
#include <astro/state/orbital_elements/Keplerian.hpp>
#include <astro/utilities/conversions.hpp>

namespace astrea {
namespace astro {

template <IsFrame auto _frame_, MeanElementTheory _theory_>
MeanKeplerian<_frame_, _theory_>::MeanKeplerian(const Keplerian<_frame_>& osculating, const GravParam& mu)
    requires(has_osculating_conversion(_theory_))
{
    const Keplerian<_frame_> mean = detail::brouwer_map(osculating, -1.0);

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
        1.0))
{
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
