/**
 * @file element_models.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Element sets the Q-Law controller can be built on
 * @date 2026-12-29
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

#include <array>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include <astro/astro.hpp>
#include <units/units.hpp>

namespace astrea {
namespace hermes {
namespace qlaw {

/**
 * @brief The Q-Law Lyapunov function value, which has units of time squared
 */
using LyapunovValue = mp_units::quantity<mp_units::si::second * mp_units::si::second>;

/**
 * @brief The change in a quantity per unit velocity increment
 */
template <class QuantityType>
using PerVelocity = decltype(std::declval<QuantityType>() / std::declval<Velocity>());

/**
 * @brief Radial, in-track and cross-track components, in the order of the RIC frame
 */
template <class ValueType>
using RicComponents = std::array<ValueType, 3>;

/**
 * @brief Classical-element changes per unit velocity increment (the Gauss equations divided by the acceleration)
 */
struct ClassicalSensitivity {
    PerVelocity<Distance> semimajorAxis;  //!< Semimajor axis change per unit delta-v
    PerVelocity<Unitless> eccentricity;   //!< Eccentricity change per unit delta-v
    PerVelocity<Angle> inclination;       //!< Inclination change per unit delta-v
    PerVelocity<Angle> rightAscension;    //!< Right ascension change per unit delta-v
    PerVelocity<Angle> argumentOfPerigee; //!< Argument of perigee change per unit delta-v
};

/**
 * @brief Classical-element targets. Unset elements are not targeted.
 *
 * Right ascension is singular for equatorial orbits and argument of perigee for circular ones; leave them untargeted
 * there, or use the equinoctial model.
 */
struct ClassicalQLawTarget {
    std::optional<Distance> semimajorAxis;  //!< Target semimajor axis
    std::optional<Unitless> eccentricity;   //!< Target eccentricity
    std::optional<Angle> inclination;       //!< Target inclination
    std::optional<Angle> rightAscension;    //!< Target right ascension of the ascending node
    std::optional<Angle> argumentOfPerigee; //!< Target argument of perigee

    Unitless semimajorAxisWeight     = 1.0 * mp_units::one; //!< Relative weight of the semimajor axis term in Q
    Unitless eccentricityWeight      = 1.0 * mp_units::one; //!< Relative weight of the eccentricity term in Q
    Unitless inclinationWeight       = 1.0 * mp_units::one; //!< Relative weight of the inclination term in Q
    Unitless rightAscensionWeight    = 1.0 * mp_units::one; //!< Relative weight of the right ascension term in Q
    Unitless argumentOfPerigeeWeight = 1.0 * mp_units::one; //!< Relative weight of the argument of perigee term in Q

    Distance semimajorAxisTolerance  = 10.0 * mp_units::si::unit_symbols::km;  //!< Converged when within this
    Unitless eccentricityTolerance   = 1.0e-3 * mp_units::one;                 //!< Converged when within this
    Angle inclinationTolerance       = 0.05 * mp_units::si::unit_symbols::deg; //!< Converged when within this
    Angle rightAscensionTolerance    = 0.05 * mp_units::si::unit_symbols::deg; //!< Converged when within this
    Angle argumentOfPerigeeTolerance = 0.05 * mp_units::si::unit_symbols::deg; //!< Converged when within this
};

/**
 * @brief Modified-equinoctial-element changes per unit velocity increment
 */
struct EquinoctialSensitivity {
    PerVelocity<Distance> semilatusRectum; //!< Semi-latus rectum change per unit delta-v
    PerVelocity<Unitless> f;               //!< f change per unit delta-v
    PerVelocity<Unitless> g;               //!< g change per unit delta-v
    PerVelocity<Unitless> h;               //!< h change per unit delta-v
    PerVelocity<Unitless> k;               //!< k change per unit delta-v
};

/**
 * @brief Modified-equinoctial targets. Every element with a non-zero weight is targeted.
 */
struct EquinoctialQLawTarget {
    Distance semilatusRectum; //!< Target semi-latus rectum p
    Unitless f;               //!< Target f = e cos(argument of perigee + right ascension)
    Unitless g;               //!< Target g = e sin(argument of perigee + right ascension)
    Unitless h;               //!< Target h = tan(i / 2) cos(right ascension)
    Unitless k;               //!< Target k = tan(i / 2) sin(right ascension)

    Unitless semilatusRectumWeight = 1.0 * mp_units::one; //!< Relative weight of the semi-latus rectum term in Q
    Unitless fWeight               = 1.0 * mp_units::one; //!< Relative weight of the f term in Q
    Unitless gWeight               = 1.0 * mp_units::one; //!< Relative weight of the g term in Q
    Unitless hWeight               = 1.0 * mp_units::one; //!< Relative weight of the h term in Q
    Unitless kWeight               = 1.0 * mp_units::one; //!< Relative weight of the k term in Q

    Distance semilatusRectumTolerance = 10.0 * mp_units::si::unit_symbols::km; //!< Converged when within this
    Unitless fTolerance               = 1.0e-3 * mp_units::one;                //!< Converged when within this
    Unitless gTolerance               = 1.0e-3 * mp_units::one;                //!< Converged when within this
    Unitless hTolerance               = 1.0e-3 * mp_units::one;                //!< Converged when within this
    Unitless kTolerance               = 1.0e-3 * mp_units::one;                //!< Converged when within this

    /**
     * @brief Target every equinoctial element of a Keplerian orbit, with default weights and tolerances
     *
     * @param elements The target orbit as Keplerian elements in the primary frame
     * @param mu The gravitational parameter of the central body
     * @return EquinoctialQLawTarget A target with p, f, g, h and k taken from the orbit
     */
    static EquinoctialQLawTarget build_from_keplerian(const astro::Keplerian<astro::frames::primary>& elements, const GravParam& mu);
};

/**
 * @brief Q-Law on classical elements: semimajor axis, eccentricity, inclination, right ascension, argument of perigee
 *
 * The fast angle is the true anomaly. Rates of right ascension and argument of perigee are singular for equatorial and
 * circular orbits respectively; prefer the equinoctial model when targeting near those.
 */
class ClassicalElementModel {
  public:
    /**
     * @brief The element set the model works in
     */
    using Elements = astro::Keplerian<astro::frames::primary>;

    /**
     * @brief The per-unit-delta-v element changes the model produces
     */
    using Sensitivity = ClassicalSensitivity;

    /**
     * @brief The targets the model is built from
     */
    using Target = ClassicalQLawTarget;

    /**
     * @brief Construct a new ClassicalElementModel
     *
     * Elements without a target value are given zero weight, so the rest of the model only needs to check weights.
     *
     * @param target The targeted elements, weights and tolerances
     * @param mu The gravitational parameter of the central body
     * @throws std::invalid_argument If no element is targeted with a non-zero weight
     */
    ClassicalElementModel(const ClassicalQLawTarget& target, const GravParam& mu);

    /**
     * @brief Compute the osculating classical elements of a Cartesian state
     *
     * @param state The Cartesian state in the primary frame
     * @return Elements The osculating Keplerian elements of the state
     */
    Elements compute_elements(const astro::Cartesian<astro::frames::primary>& state) const;

    /**
     * @brief Move the same orbit to a different true anomaly
     *
     * @param elements The orbit to move along
     * @param fastAngle The new true anomaly
     * @return Elements A copy of the elements with the true anomaly replaced
     */
    Elements move_to_fast_angle(const Elements& elements, const Angle& fastAngle) const;

    /**
     * @brief Compute the element changes per unit delta-v in each RIC direction, at the elements' true anomaly
     *
     * These are the Gauss variational equations divided by the thrust acceleration. Eccentricity and sin(inclination)
     * are floored so the rates stay finite exactly at circular or equatorial orbits.
     *
     * @param elements The osculating elements, including the true anomaly the sensitivities are evaluated at
     * @return RicComponents<Sensitivity> The radial, in-track and cross-track sensitivities, in that order
     */
    RicComponents<Sensitivity> compute_sensitivities(const Elements& elements) const;

    /**
     * @brief Compute the largest change of each element per unit delta-v, over every thrust direction and the given
     * true anomalies
     *
     * @param elements The osculating elements; their true anomaly is replaced by each sample in turn
     * @param fastAngles The true anomalies sampled around the orbit
     * @return Sensitivity The largest sensitivity magnitude of each element over the samples
     */
    Sensitivity compute_max_sensitivity(const Elements& elements, const std::vector<Angle>& fastAngles) const;

    /**
     * @brief Compute the sum over targeted elements of weight * scaling * (distance to target / maximum rate)^2
     *
     * This is Q without the periapsis penalty. The scaling term applies to the semimajor axis only. Right ascension and
     * argument of perigee differences are wrapped into [-pi, pi) with astro::wrap_to_pm_pi.
     *
     * @param elements The osculating elements
     * @param maxSensitivity The largest sensitivity of each element, from compute_max_sensitivity
     * @param thrustAcceleration The thrust acceleration, which turns sensitivities into maximum rates
     * @return LyapunovValue The weighted sum of squared times-to-go
     */
    LyapunovValue compute_weighted_time_to_go(const Elements& elements, const Sensitivity& maxSensitivity, const Acceleration& thrustAcceleration) const;

    /**
     * @brief Apply a delta-v's element changes to the targeted elements only
     *
     * Untargeted elements are left unchanged so that finite differences of Q see only the targeted terms.
     *
     * @param elements The elements to change
     * @param sensitivity The element changes per unit delta-v in the thrust direction
     * @param deltaV The (signed) delta-v applied
     * @return Elements A copy of the elements with the targeted elements changed
     */
    Elements apply_targeted_change(const Elements& elements, const Sensitivity& sensitivity, const Velocity& deltaV) const;

    /**
     * @brief Check whether every targeted element is within its tolerance
     *
     * @param elements The osculating elements
     * @return bool True if every targeted element is within its tolerance of the target
     */
    bool is_converged(const Elements& elements) const;

    /**
     * @brief Compute the periapsis radius of the osculating orbit
     *
     * @param elements The osculating elements
     * @return Distance The periapsis radius, a (1 - e)
     */
    Distance compute_periapsis_radius(const Elements& elements) const;

    /**
     * @brief Compute the period of the osculating orbit
     *
     * @param elements The osculating elements
     * @return Time The orbital period, 2 pi sqrt(a^3 / mu)
     */
    Time compute_period(const Elements& elements) const;

    /**
     * @brief Describe the targeted elements
     *
     * @return std::string A description listing the element set and the targeted elements
     */
    std::string describe_targets() const;

  private:
    ClassicalQLawTarget _target; //!< The targeted elements; untargeted elements carry zero weight
    GravParam _mu;               //!< The gravitational parameter of the central body
};

/**
 * @brief Q-Law on modified equinoctial elements: semi-latus rectum, f, g, h, k
 *
 * The fast angle is the true longitude. Singularity-free for circular and equatorial orbits.
 */
class EquinoctialElementModel {
  public:
    /**
     * @brief The element set the model works in
     */
    using Elements = astro::Equinoctial<astro::frames::primary>;

    /**
     * @brief The per-unit-delta-v element changes the model produces
     */
    using Sensitivity = EquinoctialSensitivity;

    /**
     * @brief The targets the model is built from
     */
    using Target = EquinoctialQLawTarget;

    /**
     * @brief Construct a new EquinoctialElementModel
     *
     * @param target The targeted elements, weights and tolerances
     * @param mu The gravitational parameter of the central body
     * @throws std::invalid_argument If every weight is zero
     */
    EquinoctialElementModel(const EquinoctialQLawTarget& target, const GravParam& mu);

    /**
     * @brief Compute the osculating modified equinoctial elements of a Cartesian state
     *
     * @param state The Cartesian state in the primary frame
     * @return Elements The osculating modified equinoctial elements of the state
     */
    Elements compute_elements(const astro::Cartesian<astro::frames::primary>& state) const;

    /**
     * @brief Move the same orbit to a different true longitude
     *
     * @param elements The orbit to move along
     * @param fastAngle The new true longitude
     * @return Elements A copy of the elements with the true longitude replaced
     */
    Elements move_to_fast_angle(const Elements& elements, const Angle& fastAngle) const;

    /**
     * @brief Compute the changes of p, f, g, h and k per unit delta-v in each RIC direction, at the elements' true
     * longitude
     *
     * These are the Gauss variational equations for modified equinoctial elements divided by the thrust acceleration.
     *
     * @param elements The osculating elements, including the true longitude the sensitivities are evaluated at
     * @return RicComponents<Sensitivity> The radial, in-track and cross-track sensitivities, in that order
     */
    RicComponents<Sensitivity> compute_sensitivities(const Elements& elements) const;

    /**
     * @brief Compute the largest change of each of p, f, g, h and k per unit delta-v, over every thrust direction and
     * the given true longitudes
     *
     * @param elements The osculating elements; their true longitude is replaced by each sample in turn
     * @param fastAngles The true longitudes sampled around the orbit
     * @return Sensitivity The largest sensitivity magnitude of each element over the samples
     */
    Sensitivity compute_max_sensitivity(const Elements& elements, const std::vector<Angle>& fastAngles) const;

    /**
     * @brief Compute the sum over weighted elements of weight * scaling * (distance to target / maximum rate)^2
     *
     * This is Q without the periapsis penalty. The scaling term applies to the semi-latus rectum only.
     *
     * @param elements The osculating elements
     * @param maxSensitivity The largest sensitivity of each element, from compute_max_sensitivity
     * @param thrustAcceleration The thrust acceleration, which turns sensitivities into maximum rates
     * @return LyapunovValue The weighted sum of squared times-to-go
     */
    LyapunovValue compute_weighted_time_to_go(const Elements& elements, const Sensitivity& maxSensitivity, const Acceleration& thrustAcceleration) const;

    /**
     * @brief Apply a delta-v's element changes to the weighted (targeted) elements only
     *
     * Zero-weight elements are left unchanged so that finite differences of Q see only the targeted terms.
     *
     * @param elements The elements to change
     * @param sensitivity The element changes per unit delta-v in the thrust direction
     * @param deltaV The (signed) delta-v applied
     * @return Elements A copy of the elements with the targeted elements changed
     */
    Elements apply_targeted_change(const Elements& elements, const Sensitivity& sensitivity, const Velocity& deltaV) const;

    /**
     * @brief Check whether every weighted element is within its tolerance
     *
     * @param elements The osculating elements
     * @return bool True if every element with a non-zero weight is within its tolerance of the target
     */
    bool is_converged(const Elements& elements) const;

    /**
     * @brief Compute the periapsis radius of the osculating orbit
     *
     * @param elements The osculating elements
     * @return Distance The periapsis radius, p / (1 + e) with e = sqrt(f^2 + g^2)
     */
    Distance compute_periapsis_radius(const Elements& elements) const;

    /**
     * @brief Compute the period of the osculating orbit
     *
     * @param elements The osculating elements
     * @return Time The orbital period, from the semimajor axis a = p / (1 - f^2 - g^2)
     */
    Time compute_period(const Elements& elements) const;

    /**
     * @brief Describe the targeted elements
     *
     * @return std::string A description listing the element set and the weighted elements
     */
    std::string describe_targets() const;

  private:
    EquinoctialQLawTarget _target; //!< The targeted elements; zero-weight elements are untargeted
    GravParam _mu;                 //!< The gravitational parameter of the central body
};

} // namespace qlaw
} // namespace hermes
} // namespace astrea
