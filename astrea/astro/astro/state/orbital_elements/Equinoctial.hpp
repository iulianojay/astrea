/**
 * @file Equinoctial.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief This file defines the Equinoctial class and its associated methods.
 * @date 2025-08-02
 *
 * @copyright Copyright (c) 2025-2026 Jay Iuliano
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
#include <astro/state/framework/OrbitalElementsInterface.hpp>
#include <astro/state/mean_elements/mean_element_utilities.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {

/**
 * @brief The Equinoctial class represents the equinoctial orbital elements.
 *
 * The equinoctial elements are a set of orbital elements that are particularly useful for
 * describing orbits in a way that avoids singularities, especially for near-circular orbits.
 * They are defined in terms of the semilatus rectum and the components of the eccentricity vector.
 */
template <IsFrame auto _frame_>
class Equinoctial
    : public OrbitalElementsInterface<Equinoctial<_frame_>, Distance, Unitless, Unitless, Unitless, Unitless, Angle> {

    using BaseType = OrbitalElementsInterface<Equinoctial<_frame_>, Distance, Unitless, Unitless, Unitless, Unitless, Angle>;

    template <IsFrame auto frame>
    friend std::ostream& operator<<(std::ostream&, Equinoctial<frame> const&);

  public:
    static constexpr auto frame = _frame_; //!< The reference frame of the Equinoctial state vector.
    template <IsFrame auto F>
    using Self = Equinoctial<F>; // For introspection
    using BaseType::BaseType;    // Inherit constructors from the base class
    using BaseType::operator=;   // Inherit assignment operator from the base class

    /**
     * @brief Default constructor for Equinoctial.
     */
    Equinoctial() = default;

    /**
     * @brief Constructs an Equinoctial object from another Equinoctial object.
     *
     * @param elements The Equinoctial object to copy.
     * @param sys The astrodynamics system context for conversion.
     */
    Equinoctial(const Equinoctial<_frame_>& elements, const GravParam& mu) :
        Equinoctial(elements)
    {
    }

    /**
     * @brief Constructs an Equinoctial object from Keplerian elements.
     *
     * @param elements The Keplerian elements to convert.
     * @param sys The astrodynamics system context for conversion.
     */
    Equinoctial(const Keplerian<_frame_>& elements, const GravParam& mu);

    /**
     * @brief Constructs osculating Equinoctial elements from mean equinoctial elements.
     *
     * Available for mean element theories with an osculating conversion. Include MeanEquinoctial.hpp to use.
     *
     * @tparam theory The mean element theory of the mean elements.
     * @param elements The mean elements to convert.
     * @param mu The gravitational parameter of the central body.
     */
    template <MeanElementTheory theory>
        requires(has_osculating_conversion(theory))
    Equinoctial(const MeanEquinoctial<_frame_, theory>& elements, const GravParam& mu);

    /**
     * @brief Constructs an Equinoctial object from Cartesian elements.
     *
     * @param elements The Cartesian elements to convert.
     * @param sys The astrodynamics system context for conversion.
     */
    Equinoctial(const Cartesian<_frame_>& elements, const GravParam& mu) :
        Equinoctial(Keplerian<_frame_>(elements, mu), mu)
    {
    }

    /**
     * @brief Default destructor for Equinoctial.
     */
    ~Equinoctial() = default;

    /**
     * @brief Get the semilatus value of the Equinoctial state vector.
     *
     * @return const Distance& Reference to the semilatus component of the Equinoctial state vector.
     */
    Distance& get_semilatus() { return this->template get<0>(); }

    /**
     * @brief Get the f value of the Equinoctial state vector.
     *
     * @return const Unitless& Reference to the f component of the Equinoctial state vector.
     */
    Unitless& get_f() { return this->template get<1>(); }

    /**
     * @brief Get the g value of the Equinoctial state vector.
     *
     * @return const Unitless& Reference to the g component of the Equinoctial state vector.
     */
    Unitless& get_g() { return this->template get<2>(); }

    /**
     * @brief Get the h value of the Equinoctial state vector.
     *
     * @return const Unitless& Reference to the h component of the Equinoctial state vector.
     */
    Unitless& get_h() { return this->template get<3>(); }

    /**
     * @brief Get the k value of the Equinoctial state vector.
     *
     * @return const Unitless& Reference to the k component of the Equinoctial state vector.
     */
    Unitless& get_k() { return this->template get<4>(); }

    /**
     * @brief Get the true longitude value of the Equinoctial state vector.
     *
     * @return const Angle& Reference to the true longitude component of the Equinoctial state vector.
     */
    Angle& get_true_longitude() { return this->template get<5>(); }

    /**
     * @brief Get the semilatus value of the Equinoctial state vector.
     *
     * @return const Distance& Reference to the semilatus component of the Equinoctial state vector.
     */
    const Distance& get_semilatus() const { return this->template get<0>(); }

    /**
     * @brief Get the f value of the Equinoctial state vector.
     *
     * @return const Unitless& Reference to the f component of the Equinoctial state vector.
     */
    const Unitless& get_f() const { return this->template get<1>(); }

    /**
     * @brief Get the g value of the Equinoctial state vector.
     *
     * @return const Unitless& Reference to the g component of the Equinoctial state vector.
     */
    const Unitless& get_g() const { return this->template get<2>(); }

    /**
     * @brief Get the h value of the Equinoctial state vector.
     *
     * @return const Unitless& Reference to the h component of the Equinoctial state vector.
     */
    const Unitless& get_h() const { return this->template get<3>(); }

    /**
     * @brief Get the k value of the Equinoctial state vector.
     *
     * @return const Unitless& Reference to the k component of the Equinoctial state vector.
     */
    const Unitless& get_k() const { return this->template get<4>(); }

    /**
     * @brief Get the true longitude value of the Equinoctial state vector.
     *
     * @return const Angle& Reference to the true longitude component of the Equinoctial state vector.
     */
    const Angle& get_true_longitude() const { return this->template get<5>(); }

    /**
     * @brief Converts this Equinoctial state to an equivalent Equinoctial state in a different frame.
     *
     * Translates first to Cartesian elements in the current frame, then transforms to Cartesian elements in the target
     * frame, and finally converts to Equinoctial elements in the target frame.
     *
     * @tparam target_frame The target frame.
     * @param epoch The epoch at which to evaluate the frame transformation.
     * @param mu The gravitational parameter of the central body.
     * @return Equinoctial<target_frame> This state expressed in the target frame.
     */
    template <IsFrame auto target_frame>
    Equinoctial<target_frame> in_frame(const Date& epoch, const GravParam& mu) const
    {
        if constexpr (equivalent(frame, target_frame)) { return *this; }

        const Cartesian<frame> cartInThisFrame(*this, mu);
        const Cartesian<target_frame> cartInTargetFrame = cartInThisFrame.template in_frame<target_frame>(epoch);
        return Equinoctial<target_frame>(cartInTargetFrame, mu);
    }
};

/**
 * @brief Class representing a partial derivative of an Equinoctial state vector.
 *
 */
template <IsFrame auto _frame_>
class EquinoctialPartial
    : public OrbitalElementsInterface<EquinoctialPartial<_frame_>, Velocity, UnitlessPerTime, UnitlessPerTime, UnitlessPerTime, UnitlessPerTime, AngularVelocity> {

    using BaseType =
        OrbitalElementsInterface<EquinoctialPartial<_frame_>, Velocity, UnitlessPerTime, UnitlessPerTime, UnitlessPerTime, UnitlessPerTime, AngularVelocity>;

    template <IsFrame auto frame>
    friend std::ostream& operator<<(std::ostream&, EquinoctialPartial<frame> const&);

  public:
    static constexpr auto frame = _frame_; //!< The reference frame of the EquinoctialPartial state vector.
    using BaseType::BaseType;

    /**
     * @brief Default constructor for EquinoctialPartial.
     *
     * Initializes the EquinoctialPartial with zero values.
     */
    EquinoctialPartial() = default;
};

} // namespace astro
} // namespace astrea

#include <astro/state/orbital_elements/Equinoctial.ipp>