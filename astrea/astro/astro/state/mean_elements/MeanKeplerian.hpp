/**
 * @file MeanKeplerian.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief This file defines the MeanKeplerian class and its associated methods.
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
#include <astro/state/mean_elements/mean_element_utilities.hpp>
#include <astro/types/enums.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {

/**
 * @brief The MeanKeplerian class represents mean Keplerian orbital elements.
 *
 * Mean elements are the osculating elements with the short-period (and optionally long-period) perturbations
 * averaged out by an analytical theory. They are only meaningful relative to that theory, so the theory is part of
 * the type: mean elements from different theories, or mean and osculating elements, cannot be mixed in arithmetic.
 *
 * The elements are the semimajor axis, eccentricity, inclination, right ascension of the ascending node, argument of
 * perigee, and mean anomaly. Convert from osculating elements with `MeanKeplerian<frame, theory>(keplerian, mu)` and
 * back with `Keplerian<frame>(mean, mu)`. Conversions are available for theories where
 * `has_osculating_conversion(theory)` is true; the central body's J2 and equatorial radius are taken from the origin of
 * the frame, so the frame must be inertial and body-centered with the body's equator as its reference plane.
 *
 * @tparam _frame_ The reference frame of the mean elements.
 * @tparam _theory_ The mean element theory the elements were created with.
 */
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanKeplerian
    : public MeanElementsInterface<MeanKeplerian<_frame_, _theory_>, _frame_, _theory_, Distance, Unitless, Angle, Angle, Angle, Angle> {

    using BaseType =
        MeanElementsInterface<MeanKeplerian<_frame_, _theory_>, _frame_, _theory_, Distance, Unitless, Angle, Angle, Angle, Angle>;

    template <IsFrame auto frame, MeanElementTheory theory>
    friend std::ostream& operator<<(std::ostream&, MeanKeplerian<frame, theory> const&);

  public:
    using BaseType::BaseType; // Inherit constructors from the base class

    /**
     * @brief Default constructor for MeanKeplerian.
     */
    MeanKeplerian() = default;

    /**
     * @brief Constructs a MeanKeplerian object from another MeanKeplerian object.
     *
     * @param other The mean elements to copy.
     * @param mu Unused. Present for uniformity with the other element set conversions.
     */
    MeanKeplerian(const MeanKeplerian& other, const GravParam& mu) :
        MeanKeplerian(other)
    {
    }

    /**
     * @brief Constructs MeanKeplerian elements from MeanEquinoctial elements of the same theory.
     *
     * This is a purely algebraic change of element set; no osculating conversion is involved. Include
     * MeanEquinoctial.hpp to use.
     *
     * @param elements The mean equinoctial elements to convert.
     * @param mu Unused. Present for uniformity with the other element set conversions.
     */
    MeanKeplerian(const MeanEquinoctial<_frame_, _theory_>& elements, const GravParam& mu);

    /**
     * @brief Constructs MeanKeplerian elements from MeanMotionKeplerian elements of the same theory.
     *
     * Available for theories where `has_mean_motion_convention(theory)` is true. Include MeanMotionKeplerian.hpp to use.
     *
     * @param elements The mean elements to convert.
     * @param mu The gravitational parameter of the central body.
     */
    MeanKeplerian(const MeanMotionKeplerian<_frame_, _theory_>& elements, const GravParam& mu)
        requires(has_mean_motion_convention(_theory_));

    /**
     * @brief Constructs MeanKeplerian elements from MeanNonsingular elements of the same theory.
     *
     * Include MeanNonsingular.hpp to use.
     *
     * @param elements The mean elements to convert.
     * @param mu Unused. Present for uniformity with the other element set conversions.
     */
    MeanKeplerian(const MeanNonsingular<_frame_, _theory_>& elements, const GravParam& mu);

    /**
     * @brief Constructs MeanKeplerian elements from MeanDsstEquinoctial elements of the same theory.
     *
     * Include MeanDsstEquinoctial.hpp to use.
     *
     * @param elements The mean elements to convert.
     * @param mu Unused. Present for uniformity with the other element set conversions.
     */
    MeanKeplerian(const MeanDsstEquinoctial<_frame_, _theory_>& elements, const GravParam& mu);

    /**
     * @brief Constructs MeanKeplerian elements from MeanDelaunay elements of the same theory.
     *
     * Include MeanDelaunay.hpp to use.
     *
     * @param elements The mean elements to convert.
     * @param mu The gravitational parameter of the central body.
     */
    MeanKeplerian(const MeanDelaunay<_frame_, _theory_>& elements, const GravParam& mu);

    /**
     * @brief Constructs MeanKeplerian elements from MeanPoincare elements of the same theory.
     *
     * Include MeanPoincare.hpp to use.
     *
     * @param elements The mean elements to convert.
     * @param mu The gravitational parameter of the central body.
     */
    MeanKeplerian(const MeanPoincare<_frame_, _theory_>& elements, const GravParam& mu);

    /**
     * @brief Constructs mean elements from osculating Keplerian elements.
     *
     * @param osculating The osculating elements to convert.
     * @param mu Unused by the current theories. Present for uniformity with the other element set conversions.
     * @throws std::domain_error If the elements are outside the validity of the theory (e.g. critical inclination).
     */
    MeanKeplerian(const Keplerian<_frame_>& osculating, const GravParam& mu)
        requires(has_osculating_conversion(_theory_));

    /**
     * @brief Default destructor for MeanKeplerian.
     */
    ~MeanKeplerian() = default;

    /**
     * @brief Get the mean semimajor axis.
     */
    Distance& get_semimajor() { return this->template get<0>(); }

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
     * @brief Get the mean semimajor axis.
     */
    const Distance& get_semimajor() const { return this->template get<0>(); }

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

    /**
     * @brief Get the secular rates of the mean elements.
     *
     * First order in J2: the semimajor axis, eccentricity and inclination are constant on average, while the right
     * ascension, argument of perigee and mean anomaly drift at the classical J2 nodal, apsidal and mean motion rates.
     * Available for theories where `has_secular_rates(theory)` is true.
     *
     * @param mu The gravitational parameter of the central body.
     * @return The secular rates of the mean elements.
     */
    MeanKeplerianPartial<_frame_, _theory_> get_secular_rates(const GravParam& mu) const
        requires(has_secular_rates(_theory_));
};

/**
 * @brief Class representing the rates of a MeanKeplerian element set.
 *
 * Multiplying by a time gives the change in the mean elements over that time, so the mean elements at a later time are
 * `elements + rates * dt`.
 *
 * @tparam _frame_ The reference frame of the mean elements.
 * @tparam _theory_ The mean element theory the rates were created with.
 */
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanKeplerianPartial
    : public MeanElementsInterface<MeanKeplerianPartial<_frame_, _theory_>, _frame_, _theory_, Velocity, UnitlessPerTime, AngularVelocity, AngularVelocity, AngularVelocity, AngularVelocity> {

    using BaseType = MeanElementsInterface<
        MeanKeplerianPartial<_frame_, _theory_>,
        _frame_,
        _theory_,
        Velocity,
        UnitlessPerTime,
        AngularVelocity,
        AngularVelocity,
        AngularVelocity,
        AngularVelocity>;

  public:
    using BaseType::BaseType; // Inherit constructors from the base class

    /**
     * @brief Default constructor for MeanKeplerianPartial. Initializes the rates to zero.
     */
    MeanKeplerianPartial() = default;

    /**
     * @brief Get the rate of the mean semimajor axis.
     */
    const Velocity& get_semimajor_rate() const { return this->template get<0>(); }

    /**
     * @brief Get the rate of the mean eccentricity.
     */
    const UnitlessPerTime& get_eccentricity_rate() const { return this->template get<1>(); }

    /**
     * @brief Get the rate of the mean inclination.
     */
    const AngularVelocity& get_inclination_rate() const { return this->template get<2>(); }

    /**
     * @brief Get the rate of the mean right ascension of the ascending node.
     */
    const AngularVelocity& get_right_ascension_rate() const { return this->template get<3>(); }

    /**
     * @brief Get the rate of the mean argument of perigee.
     */
    const AngularVelocity& get_argument_of_perigee_rate() const { return this->template get<4>(); }

    /**
     * @brief Get the rate of the mean anomaly.
     */
    const AngularVelocity& get_mean_anomaly_rate() const { return this->template get<5>(); }

    /**
     * @brief Integrates the rates over a time.
     *
     * @param time The time to integrate over.
     * @return The change in the mean elements over the time.
     */
    MeanKeplerian<_frame_, _theory_> operator*(const Time& time) const
    {
        return MeanKeplerian<_frame_, _theory_>{ get_semimajor_rate() * time,
                                                 get_eccentricity_rate() * time,
                                                 get_inclination_rate() * time,
                                                 get_right_ascension_rate() * time,
                                                 get_argument_of_perigee_rate() * time,
                                                 get_mean_anomaly_rate() * time };
    }
};

} // namespace astro
} // namespace astrea

#include <astro/state/mean_elements/MeanKeplerian.ipp>
