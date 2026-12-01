/**
 * @file MeanNonsingular.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief This file defines the MeanNonsingular class and its associated methods.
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
 * @brief The MeanNonsingular class represents mean nonsingular orbital elements.
 *
 * The set (a, θ, i, q1, q2, Ω) of Alfriend, Vadali, Gurfil, How and Breger, where θ = ω + M is the mean argument of
 * latitude and (q1, q2) = e (cos ω, sin ω). It is regular for circular orbits, and is the set most commonly used for
 * the differential mean elements of relative motion and formation flying. It is still singular for equatorial orbits.
 *
 * Conversion to and from MeanKeplerian of the same theory is purely algebraic.
 *
 * @tparam _frame_ The reference frame of the mean elements.
 * @tparam _theory_ The mean element theory the elements were created with.
 */
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanNonsingular
    : public MeanElementsInterface<MeanNonsingular<_frame_, _theory_>, _frame_, _theory_, Distance, Angle, Angle, Unitless, Unitless, Angle> {

    using BaseType =
        MeanElementsInterface<MeanNonsingular<_frame_, _theory_>, _frame_, _theory_, Distance, Angle, Angle, Unitless, Unitless, Angle>;

    template <IsFrame auto frame, MeanElementTheory theory>
    friend std::ostream& operator<<(std::ostream&, MeanNonsingular<frame, theory> const&);

  public:
    using BaseType::BaseType; // Inherit constructors from the base class

    /**
     * @brief Default constructor for MeanNonsingular.
     */
    MeanNonsingular() = default;

    /**
     * @brief Constructs a MeanNonsingular object from another MeanNonsingular object.
     *
     * @param other The mean elements to copy.
     * @param mu Unused. Present for uniformity with the other element set conversions.
     */
    MeanNonsingular(const MeanNonsingular& other, const GravParam& mu) :
        MeanNonsingular(other)
    {
    }

    /**
     * @brief Constructs MeanNonsingular elements from MeanKeplerian elements of the same theory.
     *
     * @param elements The mean Keplerian elements to convert.
     * @param mu Unused. Present for uniformity with the other element set conversions.
     */
    MeanNonsingular(const MeanKeplerian<_frame_, _theory_>& elements, const GravParam& mu);

    /**
     * @brief Default destructor for MeanNonsingular.
     */
    ~MeanNonsingular() = default;

    /**
     * @brief Get the mean semimajor axis.
     */
    Distance& get_semimajor() { return this->template get<0>(); }

    /**
     * @brief Get the mean argument of latitude (ω + M).
     */
    Angle& get_argument_of_latitude() { return this->template get<1>(); }

    /**
     * @brief Get the mean inclination.
     */
    Angle& get_inclination() { return this->template get<2>(); }

    /**
     * @brief Get q1 (e cos(ω)).
     */
    Unitless& get_q1() { return this->template get<3>(); }

    /**
     * @brief Get q2 (e sin(ω)).
     */
    Unitless& get_q2() { return this->template get<4>(); }

    /**
     * @brief Get the mean right ascension of the ascending node.
     */
    Angle& get_right_ascension() { return this->template get<5>(); }

    /**
     * @brief Get the mean semimajor axis.
     */
    const Distance& get_semimajor() const { return this->template get<0>(); }

    /**
     * @brief Get the mean argument of latitude (ω + M).
     */
    const Angle& get_argument_of_latitude() const { return this->template get<1>(); }

    /**
     * @brief Get the mean inclination.
     */
    const Angle& get_inclination() const { return this->template get<2>(); }

    /**
     * @brief Get q1 (e cos(ω)).
     */
    const Unitless& get_q1() const { return this->template get<3>(); }

    /**
     * @brief Get q2 (e sin(ω)).
     */
    const Unitless& get_q2() const { return this->template get<4>(); }

    /**
     * @brief Get the mean right ascension of the ascending node.
     */
    const Angle& get_right_ascension() const { return this->template get<5>(); }
};

} // namespace astro
} // namespace astrea

#include <astro/state/mean_elements/MeanNonsingular.ipp>
