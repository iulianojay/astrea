/**
 * @file MeanEquinoctial.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief This file defines the MeanEquinoctial class and its associated methods.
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
#include <astro/state/mean_elements/MeanKeplerian.hpp>
#include <astro/types/enums.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {

/**
 * @brief The MeanEquinoctial class represents mean equinoctial orbital elements.
 *
 * The mean counterpart of Equinoctial: the semilatus rectum, the components of the eccentricity vector (f, g) and
 * inclination vector (h, k), and the mean longitude (Ω + ω + M) in place of the true longitude. Like all mean element
 * sets, it carries the mean element theory it was created with, so sets from different theories, or mean and osculating
 * sets, cannot be mixed in arithmetic.
 *
 * Conversion to and from MeanKeplerian of the same theory is purely algebraic. Conversion to and from osculating
 * Equinoctial elements goes through MeanKeplerian and is available for theories where
 * `has_osculating_conversion(theory)` is true.
 *
 * @tparam _frame_ The reference frame of the mean elements.
 * @tparam _theory_ The mean element theory the elements were created with.
 */
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanEquinoctial
    : public MeanElementsInterface<MeanEquinoctial<_frame_, _theory_>, _frame_, _theory_, Distance, Unitless, Unitless, Unitless, Unitless, Angle> {

    using BaseType =
        MeanElementsInterface<MeanEquinoctial<_frame_, _theory_>, _frame_, _theory_, Distance, Unitless, Unitless, Unitless, Unitless, Angle>;

    template <IsFrame auto frame, MeanElementTheory theory>
    friend std::ostream& operator<<(std::ostream&, MeanEquinoctial<frame, theory> const&);

  public:
    using BaseType::BaseType; // Inherit constructors from the base class

    /**
     * @brief Default constructor for MeanEquinoctial.
     */
    MeanEquinoctial() = default;

    /**
     * @brief Constructs a MeanEquinoctial object from another MeanEquinoctial object.
     *
     * @param other The mean elements to copy.
     * @param mu Unused. Present for uniformity with the other element set conversions.
     */
    MeanEquinoctial(const MeanEquinoctial& other, const GravParam& mu) :
        MeanEquinoctial(other)
    {
    }

    /**
     * @brief Constructs MeanEquinoctial elements from MeanKeplerian elements of the same theory.
     *
     * @param elements The mean Keplerian elements to convert.
     * @param mu Unused. Present for uniformity with the other element set conversions.
     */
    MeanEquinoctial(const MeanKeplerian<_frame_, _theory_>& elements, const GravParam& mu);

    /**
     * @brief Constructs mean elements from osculating Equinoctial elements.
     *
     * @param osculating The osculating elements to convert.
     * @param mu The gravitational parameter of the central body.
     * @throws std::domain_error If the elements are outside the validity of the theory (e.g. critical inclination).
     */
    MeanEquinoctial(const Equinoctial<_frame_>& osculating, const GravParam& mu)
        requires(has_osculating_conversion(_theory_));

    /**
     * @brief Default destructor for MeanEquinoctial.
     */
    ~MeanEquinoctial() = default;

    /**
     * @brief Get the mean semilatus rectum.
     */
    Distance& get_semilatus() { return this->template get<0>(); }

    /**
     * @brief Get the mean f value (e cos(Ω + ω)).
     */
    Unitless& get_f() { return this->template get<1>(); }

    /**
     * @brief Get the mean g value (e sin(Ω + ω)).
     */
    Unitless& get_g() { return this->template get<2>(); }

    /**
     * @brief Get the mean h value (tan(i/2) cos(Ω)).
     */
    Unitless& get_h() { return this->template get<3>(); }

    /**
     * @brief Get the mean k value (tan(i/2) sin(Ω)).
     */
    Unitless& get_k() { return this->template get<4>(); }

    /**
     * @brief Get the mean longitude (Ω + ω + M).
     */
    Angle& get_mean_longitude() { return this->template get<5>(); }

    /**
     * @brief Get the mean semilatus rectum.
     */
    const Distance& get_semilatus() const { return this->template get<0>(); }

    /**
     * @brief Get the mean f value (e cos(Ω + ω)).
     */
    const Unitless& get_f() const { return this->template get<1>(); }

    /**
     * @brief Get the mean g value (e sin(Ω + ω)).
     */
    const Unitless& get_g() const { return this->template get<2>(); }

    /**
     * @brief Get the mean h value (tan(i/2) cos(Ω)).
     */
    const Unitless& get_h() const { return this->template get<3>(); }

    /**
     * @brief Get the mean k value (tan(i/2) sin(Ω)).
     */
    const Unitless& get_k() const { return this->template get<4>(); }

    /**
     * @brief Get the mean longitude (Ω + ω + M).
     */
    const Angle& get_mean_longitude() const { return this->template get<5>(); }

    /**
     * @brief Get the secular rates of the mean elements.
     *
     * The mean Keplerian secular rates, expressed in the equinoctial elements. Available for theories where
     * `has_secular_rates(theory)` is true.
     *
     * @param mu The gravitational parameter of the central body.
     * @return The secular rates of the mean elements.
     */
    MeanEquinoctialPartial<_frame_, _theory_> get_secular_rates(const GravParam& mu) const
        requires(has_secular_rates(_theory_));
};

/**
 * @brief Class representing the rates of a MeanEquinoctial element set.
 *
 * Multiplying by a time gives the change in the mean elements over that time, so the mean elements at a later time are
 * `elements + rates * dt`.
 *
 * @tparam _frame_ The reference frame of the mean elements.
 * @tparam _theory_ The mean element theory the rates were created with.
 */
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanEquinoctialPartial
    : public MeanElementsInterface<MeanEquinoctialPartial<_frame_, _theory_>, _frame_, _theory_, Velocity, UnitlessPerTime, UnitlessPerTime, UnitlessPerTime, UnitlessPerTime, AngularVelocity> {

    using BaseType = MeanElementsInterface<
        MeanEquinoctialPartial<_frame_, _theory_>,
        _frame_,
        _theory_,
        Velocity,
        UnitlessPerTime,
        UnitlessPerTime,
        UnitlessPerTime,
        UnitlessPerTime,
        AngularVelocity>;

  public:
    using BaseType::BaseType; // Inherit constructors from the base class

    /**
     * @brief Default constructor for MeanEquinoctialPartial. Initializes the rates to zero.
     */
    MeanEquinoctialPartial() = default;

    /**
     * @brief Get the rate of the mean semilatus rectum.
     */
    const Velocity& get_semilatus_rate() const { return this->template get<0>(); }

    /**
     * @brief Get the rate of the mean f value.
     */
    const UnitlessPerTime& get_f_rate() const { return this->template get<1>(); }

    /**
     * @brief Get the rate of the mean g value.
     */
    const UnitlessPerTime& get_g_rate() const { return this->template get<2>(); }

    /**
     * @brief Get the rate of the mean h value.
     */
    const UnitlessPerTime& get_h_rate() const { return this->template get<3>(); }

    /**
     * @brief Get the rate of the mean k value.
     */
    const UnitlessPerTime& get_k_rate() const { return this->template get<4>(); }

    /**
     * @brief Get the rate of the mean longitude.
     */
    const AngularVelocity& get_mean_longitude_rate() const { return this->template get<5>(); }

    /**
     * @brief Integrates the rates over a time.
     *
     * @param time The time to integrate over.
     * @return The change in the mean elements over the time.
     */
    MeanEquinoctial<_frame_, _theory_> operator*(const Time& time) const
    {
        return MeanEquinoctial<_frame_, _theory_>{ get_semilatus_rate() * time,
                                                   get_f_rate() * time,
                                                   get_g_rate() * time,
                                                   get_h_rate() * time,
                                                   get_k_rate() * time,
                                                   get_mean_longitude_rate() * time };
    }
};

} // namespace astro
} // namespace astrea

#include <astro/state/mean_elements/MeanEquinoctial.ipp>
