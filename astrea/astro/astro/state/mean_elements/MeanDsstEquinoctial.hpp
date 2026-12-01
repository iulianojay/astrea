/**
 * @file MeanDsstEquinoctial.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief This file defines the MeanDsstEquinoctial class and its associated methods.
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
 * @brief The MeanDsstEquinoctial class represents mean equinoctial elements in the convention of the Draper
 * Semianalytical Satellite Theory (Broucke and Cefola).
 *
 * The set (a, h, k, p, q, λ) with h = e sin(ω + Ω), k = e cos(ω + Ω), p = tan(i/2) sin(Ω), q = tan(i/2) cos(Ω) and
 * mean longitude λ = Ω + ω + M. This differs from MeanEquinoctial, which follows astrea's Equinoctial convention: it
 * uses the semimajor axis rather than the semilatus rectum, and its (h, k) and (p, q) are named and ordered differently
 * from the (f, g) and (h, k) of Equinoctial. The direct (prograde) form is used, so the set is singular at i = π.
 *
 * Conversion to and from MeanKeplerian of the same theory is purely algebraic.
 *
 * @tparam _frame_ The reference frame of the mean elements.
 * @tparam _theory_ The mean element theory the elements were created with.
 */
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanDsstEquinoctial
    : public MeanElementsInterface<MeanDsstEquinoctial<_frame_, _theory_>, _frame_, _theory_, Distance, Unitless, Unitless, Unitless, Unitless, Angle> {

    using BaseType =
        MeanElementsInterface<MeanDsstEquinoctial<_frame_, _theory_>, _frame_, _theory_, Distance, Unitless, Unitless, Unitless, Unitless, Angle>;

    template <IsFrame auto frame, MeanElementTheory theory>
    friend std::ostream& operator<<(std::ostream&, MeanDsstEquinoctial<frame, theory> const&);

  public:
    using BaseType::BaseType; // Inherit constructors from the base class

    /**
     * @brief Default constructor for MeanDsstEquinoctial.
     */
    MeanDsstEquinoctial() = default;

    /**
     * @brief Constructs a MeanDsstEquinoctial object from another MeanDsstEquinoctial object.
     *
     * @param other The mean elements to copy.
     * @param mu Unused. Present for uniformity with the other element set conversions.
     */
    MeanDsstEquinoctial(const MeanDsstEquinoctial& other, const GravParam& mu) :
        MeanDsstEquinoctial(other)
    {
    }

    /**
     * @brief Constructs MeanDsstEquinoctial elements from MeanKeplerian elements of the same theory.
     *
     * @param elements The mean Keplerian elements to convert.
     * @param mu Unused. Present for uniformity with the other element set conversions.
     */
    MeanDsstEquinoctial(const MeanKeplerian<_frame_, _theory_>& elements, const GravParam& mu);

    /**
     * @brief Default destructor for MeanDsstEquinoctial.
     */
    ~MeanDsstEquinoctial() = default;

    /**
     * @brief Get the mean semimajor axis.
     */
    Distance& get_semimajor() { return this->template get<0>(); }

    /**
     * @brief Get h (e sin(ω + Ω)).
     */
    Unitless& get_h() { return this->template get<1>(); }

    /**
     * @brief Get k (e cos(ω + Ω)).
     */
    Unitless& get_k() { return this->template get<2>(); }

    /**
     * @brief Get p (tan(i/2) sin(Ω)).
     */
    Unitless& get_p() { return this->template get<3>(); }

    /**
     * @brief Get q (tan(i/2) cos(Ω)).
     */
    Unitless& get_q() { return this->template get<4>(); }

    /**
     * @brief Get the mean longitude (Ω + ω + M).
     */
    Angle& get_mean_longitude() { return this->template get<5>(); }

    /**
     * @brief Get the mean semimajor axis.
     */
    const Distance& get_semimajor() const { return this->template get<0>(); }

    /**
     * @brief Get h (e sin(ω + Ω)).
     */
    const Unitless& get_h() const { return this->template get<1>(); }

    /**
     * @brief Get k (e cos(ω + Ω)).
     */
    const Unitless& get_k() const { return this->template get<2>(); }

    /**
     * @brief Get p (tan(i/2) sin(Ω)).
     */
    const Unitless& get_p() const { return this->template get<3>(); }

    /**
     * @brief Get q (tan(i/2) cos(Ω)).
     */
    const Unitless& get_q() const { return this->template get<4>(); }

    /**
     * @brief Get the mean longitude (Ω + ω + M).
     */
    const Angle& get_mean_longitude() const { return this->template get<5>(); }
};

} // namespace astro
} // namespace astrea

#include <astro/state/mean_elements/MeanDsstEquinoctial.ipp>
