/**
 * @file MeanDelaunay.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief This file defines the MeanDelaunay class and its associated methods.
 * @date 2026-12-01
 *
 * @copyright Copyright (c) 2026 Jay Iuliano
 *
 * The GNU Lesser General Public License (LGPL)
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 *
 */
#pragma once

#include <iosfwd>

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/state/framework/MeanElementsInterface.hpp>
#include <astro/state/mean_elements/MeanKeplerian.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {

/**
 * @brief The MeanDelaunay class represents mean Delaunay canonical elements.
 *
 * The set (L, G, H, l, g, h), where L = sqrt(mu a), G = L sqrt(1 - e^2), H = G cos(i) are the action variables (specific
 * angular momenta), and l = M, g = ω, h = Ω are their conjugate angles. Zonal-harmonic mean element theories, including
 * Brouwer's, are derived in these variables. The set is singular for circular and equatorial orbits.
 *
 * Conversion to and from MeanKeplerian of the same theory is purely algebraic, but needs the gravitational parameter.
 *
 * @tparam _frame_ The reference frame of the mean elements.
 * @tparam _theory_ The mean element theory the elements were created with.
 */
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanDelaunay
    : public MeanElementsInterface<MeanDelaunay<_frame_, _theory_>, _frame_, _theory_, SpecificAngularMomentum, SpecificAngularMomentum, SpecificAngularMomentum, Angle, Angle, Angle> {

    using BaseType = MeanElementsInterface<
        MeanDelaunay<_frame_, _theory_>,
        _frame_,
        _theory_,
        SpecificAngularMomentum,
        SpecificAngularMomentum,
        SpecificAngularMomentum,
        Angle,
        Angle,
        Angle>;

    template <IsFrame auto frame, MeanElementTheory theory>
    friend std::ostream& operator<<(std::ostream&, MeanDelaunay<frame, theory> const&);

  public:
    using BaseType::BaseType; // Inherit constructors from the base class

    /**
     * @brief Default constructor for MeanDelaunay.
     */
    MeanDelaunay() = default;

    /**
     * @brief Constructs a MeanDelaunay object from another MeanDelaunay object.
     *
     * @param other The mean elements to copy.
     * @param mu Unused. Present for uniformity with the other element set conversions.
     */
    MeanDelaunay(const MeanDelaunay& other, const GravParam& mu) :
        MeanDelaunay(other)
    {
    }

    /**
     * @brief Constructs MeanDelaunay elements from MeanKeplerian elements of the same theory.
     *
     * @param elements The mean Keplerian elements to convert.
     * @param mu The gravitational parameter of the central body.
     */
    MeanDelaunay(const MeanKeplerian<_frame_, _theory_>& elements, const GravParam& mu);

    /**
     * @brief Default destructor for MeanDelaunay.
     */
    ~MeanDelaunay() = default;

    /**
     * @brief Get L (sqrt(mu a)).
     */
    SpecificAngularMomentum& get_L() { return this->template get<0>(); }

    /**
     * @brief Get G (L sqrt(1 - e^2)), the specific angular momentum.
     */
    SpecificAngularMomentum& get_G() { return this->template get<1>(); }

    /**
     * @brief Get H (G cos(i)), the polar component of the specific angular momentum.
     */
    SpecificAngularMomentum& get_H() { return this->template get<2>(); }

    /**
     * @brief Get l, the mean anomaly.
     */
    Angle& get_mean_anomaly() { return this->template get<3>(); }

    /**
     * @brief Get g, the argument of perigee.
     */
    Angle& get_argument_of_perigee() { return this->template get<4>(); }

    /**
     * @brief Get h, the right ascension of the ascending node.
     */
    Angle& get_right_ascension() { return this->template get<5>(); }

    /**
     * @brief Get L (sqrt(mu a)).
     */
    const SpecificAngularMomentum& get_L() const { return this->template get<0>(); }

    /**
     * @brief Get G (L sqrt(1 - e^2)), the specific angular momentum.
     */
    const SpecificAngularMomentum& get_G() const { return this->template get<1>(); }

    /**
     * @brief Get H (G cos(i)), the polar component of the specific angular momentum.
     */
    const SpecificAngularMomentum& get_H() const { return this->template get<2>(); }

    /**
     * @brief Get l, the mean anomaly.
     */
    const Angle& get_mean_anomaly() const { return this->template get<3>(); }

    /**
     * @brief Get g, the argument of perigee.
     */
    const Angle& get_argument_of_perigee() const { return this->template get<4>(); }

    /**
     * @brief Get h, the right ascension of the ascending node.
     */
    const Angle& get_right_ascension() const { return this->template get<5>(); }
};

} // namespace astro
} // namespace astrea

#include <astro/state/mean_elements/MeanDelaunay.ipp>
