/**
 * @file MeanMotionKeplerian.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief This file defines the MeanMotionKeplerian class and its associated methods.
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
#include <astro/state/mean_elements/mean_element_utilities.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {

/**
 * @brief The MeanMotionKeplerian class represents mean Keplerian elements with the mean motion in place of the
 * semimajor axis.
 *
 * This is the form in which two-line elements and general perturbations (OMM) data are published. The mean motion is the
 * secular rate of the mean anomaly, in radians per unit time, so unlike a revolutions-per-day figure it can't be
 * confused with the two-body `sqrt(mu / a^3)`: the two differ by the J2 contribution, which is why the conversion to
 * MeanKeplerian is theory dependent. The conversion is available for theories where `has_mean_motion_convention(theory)`
 * is true and uses the first-order J2 relation, taking J2 and the equatorial radius from the origin of the frame.
 *
 * @tparam _frame_ The reference frame of the mean elements.
 * @tparam _theory_ The mean element theory the elements were created with.
 */
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanMotionKeplerian
    : public MeanElementsInterface<MeanMotionKeplerian<_frame_, _theory_>, _frame_, _theory_, AngularVelocity, Unitless, Angle, Angle, Angle, Angle> {

    using BaseType =
        MeanElementsInterface<MeanMotionKeplerian<_frame_, _theory_>, _frame_, _theory_, AngularVelocity, Unitless, Angle, Angle, Angle, Angle>;

    template <IsFrame auto frame, MeanElementTheory theory>
    friend std::ostream& operator<<(std::ostream&, MeanMotionKeplerian<frame, theory> const&);

  public:
    using BaseType::BaseType; // Inherit constructors from the base class

    /**
     * @brief Default constructor for MeanMotionKeplerian.
     */
    MeanMotionKeplerian() = default;

    /**
     * @brief Constructs a MeanMotionKeplerian object from another MeanMotionKeplerian object.
     *
     * @param other The mean elements to copy.
     * @param mu Unused. Present for uniformity with the other element set conversions.
     */
    MeanMotionKeplerian(const MeanMotionKeplerian& other, const GravParam& mu) :
        MeanMotionKeplerian(other)
    {
    }

    /**
     * @brief Constructs MeanMotionKeplerian elements from MeanKeplerian elements of the same theory.
     *
     * @param elements The mean Keplerian elements to convert.
     * @param mu The gravitational parameter of the central body.
     */
    MeanMotionKeplerian(const MeanKeplerian<_frame_, _theory_>& elements, const GravParam& mu)
        requires(has_mean_motion_convention(_theory_));

    /**
     * @brief Default destructor for MeanMotionKeplerian.
     */
    ~MeanMotionKeplerian() = default;

    /**
     * @brief Get the mean motion.
     */
    AngularVelocity& get_mean_motion() { return this->template get<0>(); }

    /**
     * @brief Get the mean eccentricity.
     */
    Unitless& get_eccentricity() { return this->template get<1>(); }

    /**
     * @brief Get the mean inclination.
     */
    Angle& get_inclination() { return this->template get<2>(); }

    /**
     * @brief Get the mean right ascension of the ascending node.
     */
    Angle& get_right_ascension() { return this->template get<3>(); }

    /**
     * @brief Get the mean argument of perigee.
     */
    Angle& get_argument_of_perigee() { return this->template get<4>(); }

    /**
     * @brief Get the mean anomaly.
     */
    Angle& get_mean_anomaly() { return this->template get<5>(); }

    /**
     * @brief Get the mean motion.
     */
    const AngularVelocity& get_mean_motion() const { return this->template get<0>(); }

    /**
     * @brief Get the mean eccentricity.
     */
    const Unitless& get_eccentricity() const { return this->template get<1>(); }

    /**
     * @brief Get the mean inclination.
     */
    const Angle& get_inclination() const { return this->template get<2>(); }

    /**
     * @brief Get the mean right ascension of the ascending node.
     */
    const Angle& get_right_ascension() const { return this->template get<3>(); }

    /**
     * @brief Get the mean argument of perigee.
     */
    const Angle& get_argument_of_perigee() const { return this->template get<4>(); }

    /**
     * @brief Get the mean anomaly.
     */
    const Angle& get_mean_anomaly() const { return this->template get<5>(); }
};

} // namespace astro
} // namespace astrea

#include <astro/state/mean_elements/MeanMotionKeplerian.ipp>
