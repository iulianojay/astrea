/**
 * @file MeanPoincare.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief This file defines the MeanPoincare class and its associated methods.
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
#include <utility>

#include <mp-units/math.h>

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/state/framework/MeanElementsInterface.hpp>
#include <astro/state/mean_elements/MeanKeplerian.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {

/**
 * @brief The units of the Poincaré momenta ξ, η, p and q, i.e. the square root of a specific angular momentum.
 */
using PoincareMomentum = decltype(mp_units::sqrt(std::declval<SpecificAngularMomentum>()));

/**
 * @brief The MeanPoincare class represents mean Poincaré canonical elements.
 *
 * The set (Λ, λ, ξ, η, p, q), where Λ = sqrt(mu a), λ = Ω + ω + M is the mean longitude, and
 *
 *   ξ =  sqrt(2 (L - G)) cos(ω + Ω),    η = -sqrt(2 (L - G)) sin(ω + Ω),
 *   p =  sqrt(2 (G - H)) cos(Ω),        q = -sqrt(2 (G - H)) sin(Ω),
 *
 * with L, G, H the Delaunay action variables. Unlike the Delaunay set it is regular for circular and equatorial orbits,
 * while remaining canonical. The momenta ξ, η, p and q have units of the square root of a specific angular momentum.
 *
 * Conversion to and from MeanKeplerian of the same theory is purely algebraic, but needs the gravitational parameter.
 *
 * @tparam _frame_ The reference frame of the mean elements.
 * @tparam _theory_ The mean element theory the elements were created with.
 */
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanPoincare
    : public MeanElementsInterface<MeanPoincare<_frame_, _theory_>, _frame_, _theory_, SpecificAngularMomentum, Angle, PoincareMomentum, PoincareMomentum, PoincareMomentum, PoincareMomentum> {

    using BaseType = MeanElementsInterface<
        MeanPoincare<_frame_, _theory_>,
        _frame_,
        _theory_,
        SpecificAngularMomentum,
        Angle,
        PoincareMomentum,
        PoincareMomentum,
        PoincareMomentum,
        PoincareMomentum>;

    template <IsFrame auto frame, MeanElementTheory theory>
    friend std::ostream& operator<<(std::ostream&, MeanPoincare<frame, theory> const&);

  public:
    using BaseType::BaseType; // Inherit constructors from the base class

    /**
     * @brief Default constructor for MeanPoincare.
     */
    MeanPoincare() = default;

    /**
     * @brief Constructs a MeanPoincare object from another MeanPoincare object.
     *
     * @param other The mean elements to copy.
     * @param mu Unused. Present for uniformity with the other element set conversions.
     */
    MeanPoincare(const MeanPoincare& other, const GravParam& mu) :
        MeanPoincare(other)
    {
    }

    /**
     * @brief Constructs MeanPoincare elements from MeanKeplerian elements of the same theory.
     *
     * @param elements The mean Keplerian elements to convert.
     * @param mu The gravitational parameter of the central body.
     */
    MeanPoincare(const MeanKeplerian<_frame_, _theory_>& elements, const GravParam& mu);

    /**
     * @brief Default destructor for MeanPoincare.
     */
    ~MeanPoincare() = default;

    /**
     * @brief Get Λ (sqrt(mu a)).
     */
    SpecificAngularMomentum& get_lambda_momentum() { return this->template get<0>(); }

    /**
     * @brief Get the mean longitude λ (Ω + ω + M).
     */
    Angle& get_mean_longitude() { return this->template get<1>(); }

    /**
     * @brief Get ξ.
     */
    PoincareMomentum& get_xi() { return this->template get<2>(); }

    /**
     * @brief Get η.
     */
    PoincareMomentum& get_eta() { return this->template get<3>(); }

    /**
     * @brief Get p.
     */
    PoincareMomentum& get_p() { return this->template get<4>(); }

    /**
     * @brief Get q.
     */
    PoincareMomentum& get_q() { return this->template get<5>(); }

    /**
     * @brief Get Λ (sqrt(mu a)).
     */
    const SpecificAngularMomentum& get_lambda_momentum() const { return this->template get<0>(); }

    /**
     * @brief Get the mean longitude λ (Ω + ω + M).
     */
    const Angle& get_mean_longitude() const { return this->template get<1>(); }

    /**
     * @brief Get ξ.
     */
    const PoincareMomentum& get_xi() const { return this->template get<2>(); }

    /**
     * @brief Get η.
     */
    const PoincareMomentum& get_eta() const { return this->template get<3>(); }

    /**
     * @brief Get p.
     */
    const PoincareMomentum& get_p() const { return this->template get<4>(); }

    /**
     * @brief Get q.
     */
    const PoincareMomentum& get_q() const { return this->template get<5>(); }
};

} // namespace astro
} // namespace astrea

#include <astro/state/mean_elements/MeanPoincare.ipp>
