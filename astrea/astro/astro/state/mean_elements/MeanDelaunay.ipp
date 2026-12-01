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

#include <math/operations.hpp>

#include <astro/state/mean_elements/mean_element_utilities.hpp>

namespace astrea {
namespace astro {

template <IsFrame auto _frame_, MeanElementTheory _theory_>
MeanDelaunay<_frame_, _theory_>::MeanDelaunay(const MeanKeplerian<_frame_, _theory_>& elements, const GravParam& mu)
{
    using namespace mp_units;
    using namespace mp_units::si;

    const Unitless& ecc = elements.get_eccentricity();

    get_L() = sqrt(mu * elements.get_semimajor());
    get_G() = get_L() * sqrt(1.0 * one - ecc * ecc);
    get_H() = get_G() * cos(elements.get_inclination());

    get_mean_anomaly()        = elements.get_mean_anomaly();
    get_argument_of_perigee() = elements.get_argument_of_perigee();
    get_right_ascension()     = elements.get_right_ascension();
}

template <IsFrame auto _frame_, MeanElementTheory _theory_>
MeanKeplerian<_frame_, _theory_>::MeanKeplerian(const MeanDelaunay<_frame_, _theory_>& elements, const GravParam& mu)
{
    using namespace mp_units;
    using namespace mp_units::si;

    const auto& L = elements.get_L();
    const auto& G = elements.get_G();
    const auto& H = elements.get_H();

    // Rounding can push these just outside their valid ranges for circular or equatorial orbits
    const Unitless gOverL    = math::clamp_within_floating_point_error(G / L, 0.0 * one, 1.0 * one);
    const Unitless hOverG    = math::clamp_within_floating_point_error(H / G, -1.0 * one, 1.0 * one);
    const Unitless eccSquare = 1.0 * one - gOverL * gOverL;

    get_semimajor()           = L * L / mu;
    get_eccentricity()        = (eccSquare > 0.0 * one) ? sqrt(eccSquare) : 0.0 * one;
    get_inclination()         = acos(hOverG);
    get_right_ascension()     = elements.get_right_ascension();
    get_argument_of_perigee() = elements.get_argument_of_perigee();
    get_mean_anomaly()        = elements.get_mean_anomaly();
}

template <IsFrame auto _frame_, MeanElementTheory _theory_>
std::ostream& operator<<(std::ostream& os, MeanDelaunay<_frame_, _theory_> const& elements)
{
    os << "[";
    os << elements.get_L() << ", ";
    os << elements.get_G() << ", ";
    os << elements.get_H() << ", ";
    os << elements.get_mean_anomaly() << ", ";
    os << elements.get_argument_of_perigee() << ", ";
    os << elements.get_right_ascension();
    os << "] (MeanDelaunay, " << mean_theory_to_string(_theory_) << ")";
    return os;
}

} // namespace astro
} // namespace astrea
