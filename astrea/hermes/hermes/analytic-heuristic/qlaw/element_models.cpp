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

#include <hermes/analytic-heuristic/qlaw/element_models.hpp>

#include <algorithm>
#include <numbers>
#include <stdexcept>

#include <mp-units/math.h>
#include <mp-units/systems/si/math.h>

#include <astro/utilities/conversions.hpp>

namespace astrea {
namespace hermes {
namespace qlaw {

using mp_units::one;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;

namespace {

/**
 * @brief Compute Petropoulos's scaling of the size element, S = sqrt(1 + (|oe - oe_T| / (3 oe_T))^4)
 *
 * Far from the target this keeps Q from favouring large size changes too strongly over the other elements.
 *
 * @param difference The current size element minus its target
 * @param target The target size element
 * @return Unitless The scaling factor S, at least 1
 */
Unitless compute_size_scaling(const Distance& difference, const Distance& target)
{
    return mp_units::sqrt(1.0 * one + mp_units::pow<4>(mp_units::abs(difference) / (3.0 * target)));
}

/**
 * @brief Compute one element's term of Q: weight * scaling * (difference / maximum rate)^2
 *
 * @tparam QuantityType The quantity type of the element
 * @param difference The current element minus its target
 * @param maxSensitivity The largest change of the element per unit delta-v
 * @param thrustAcceleration The thrust acceleration, which turns the sensitivity into a maximum rate
 * @param weight The relative weight of the element
 * @param scaling An additional scaling of the term (1 for all but the size element)
 * @return LyapunovValue The element's weighted squared time-to-go
 */
template <class QuantityType>
LyapunovValue compute_time_to_go_term(
    const QuantityType& difference,
    const PerVelocity<QuantityType>& maxSensitivity,
    const Acceleration& thrustAcceleration,
    const Unitless& weight,
    const Unitless& scaling = 1.0 * one
)
{
    const Time timeToGo = difference / (thrustAcceleration * maxSensitivity);
    return weight * scaling * timeToGo * timeToGo;
}

/**
 * @brief Compute the magnitude over the RIC directions of one element's change per unit delta-v
 *
 * This is the element's sensitivity when thrusting in the best direction for that element alone.
 *
 * @tparam QuantityType The quantity type of the element
 * @param radial The element's change per unit delta-v in the radial direction
 * @param inTrack The element's change per unit delta-v in the in-track direction
 * @param crossTrack The element's change per unit delta-v in the cross-track direction
 * @return PerVelocity<QuantityType> The Euclidean norm of the three components
 */
template <class QuantityType>
PerVelocity<QuantityType>
    compute_magnitude(const PerVelocity<QuantityType>& radial, const PerVelocity<QuantityType>& inTrack, const PerVelocity<QuantityType>& crossTrack)
{
    return mp_units::hypot(radial, inTrack, crossTrack);
}

/**
 * @brief Compute the period of an elliptic orbit from its semimajor axis
 *
 * @param semimajor The semimajor axis
 * @param mu The gravitational parameter of the central body
 * @return Time The orbital period, 2 pi sqrt(a^3 / mu)
 */
Time compute_period_from_semimajor(const Distance& semimajor, const GravParam& mu)
{
    return 2.0 * std::numbers::pi * mp_units::sqrt(semimajor * semimajor * semimajor / mu);
}

/**
 * @brief Append an element name to a comma-separated description if the element is targeted
 *
 * @param description The description to append to
 * @param isTargeted Whether the element is targeted; nothing is appended if not
 * @param name The element name
 */
void add_target_name(std::string& description, bool isTargeted, const std::string& name)
{
    if (!isTargeted) { return; }
    description += (description.empty() ? "" : ", ") + name;
}

// Floors that keep the classical rates finite exactly at circular or equatorial orbits
const Unitless MIN_ECCENTRICITY    = 1.0e-8 * one; //!< Smallest eccentricity used in the classical sensitivities
const Unitless MIN_SIN_INCLINATION = 1.0e-8 * one; //!< Smallest |sin(inclination)| used in the classical sensitivities

} // namespace

// ---------------------------------------------------------------------------------------------------------------------
// Classical elements, fast angle = true anomaly
// ---------------------------------------------------------------------------------------------------------------------

ClassicalElementModel::ClassicalElementModel(const ClassicalQLawTarget& target, const GravParam& mu) :
    _target(target),
    _mu(mu)
{
    // Untargeted elements carry zero weight so the rest of the model only has to check weights
    if (!_target.semimajorAxis) { _target.semimajorAxisWeight = 0.0 * one; }
    if (!_target.eccentricity) { _target.eccentricityWeight = 0.0 * one; }
    if (!_target.inclination) { _target.inclinationWeight = 0.0 * one; }
    if (!_target.rightAscension) { _target.rightAscensionWeight = 0.0 * one; }
    if (!_target.argumentOfPerigee) { _target.argumentOfPerigeeWeight = 0.0 * one; }

    const Unitless zero = 0.0 * one;
    if (_target.semimajorAxisWeight == zero && _target.eccentricityWeight == zero && _target.inclinationWeight == zero &&
        _target.rightAscensionWeight == zero && _target.argumentOfPerigeeWeight == zero) {
        throw std::invalid_argument("Q-Law needs at least one targeted element with a non-zero weight.");
    }
}

ClassicalElementModel::Elements ClassicalElementModel::compute_elements(const astro::Cartesian<astro::frames::primary>& state) const
{
    return Elements(state, _mu);
}

ClassicalElementModel::Elements ClassicalElementModel::move_to_fast_angle(const Elements& elements, const Angle& fastAngle) const
{
    Elements moved = elements;
    moved.set_true_anomaly(fastAngle);
    return moved;
}

RicComponents<ClassicalSensitivity> ClassicalElementModel::compute_sensitivities(const Elements& elements) const
{
    using mp_units::si::cos;
    using mp_units::si::sin;

    const Distance& a = elements.get_semimajor();
    const Unitless e  = std::max(elements.get_eccentricity(), MIN_ECCENTRICITY);
    const Angle& i    = elements.get_inclination();
    const Angle& nu   = elements.get_true_anomaly();
    const Angle u     = elements.get_argument_of_perigee() + nu; // Argument of latitude

    const Distance p                = a * (1.0 * one - e * e);
    const SpecificAngularMomentum h = mp_units::sqrt(_mu * p);
    const Distance r                = p / (1.0 * one + e * cos(nu));
    const Unitless sinI             = sin(i);

    // Keep the sign of sin(i) but bound its magnitude away from zero, where the node is undefined
    const Unitless flooredSinI =
        mp_units::abs(sinI) >= MIN_SIN_INCLINATION ? sinI : (sinI >= 0.0 * one ? MIN_SIN_INCLINATION : -MIN_SIN_INCLINATION);

    // Typed zeros for the components that thrust in a given direction does not change
    const PerVelocity<Distance> noSize = 0.0 * s;
    const PerVelocity<Angle> noAngle   = 0.0 * rad * s / mp_units::si::unit_symbols::km;

    // Gauss variational equations for classical elements, per unit acceleration
    const ClassicalSensitivity radial{ .semimajorAxis     = 2.0 * a * a * e * sin(nu) / h,
                                       .eccentricity      = p * sin(nu) / h,
                                       .inclination       = noAngle,
                                       .rightAscension    = noAngle,
                                       .argumentOfPerigee = -p * cos(nu) / (e * h) * rad };
    const ClassicalSensitivity inTrack{ .semimajorAxis     = 2.0 * a * a * p / (h * r),
                                        .eccentricity      = ((p + r) * cos(nu) + r * e) / h,
                                        .inclination       = noAngle,
                                        .rightAscension    = noAngle,
                                        .argumentOfPerigee = (p + r) * sin(nu) / (e * h) * rad };
    const ClassicalSensitivity crossTrack{ .semimajorAxis     = noSize,
                                           .eccentricity      = noSize / mp_units::si::unit_symbols::km,
                                           .inclination       = r * cos(u) / h * rad,
                                           .rightAscension    = r * sin(u) / (h * flooredSinI) * rad,
                                           .argumentOfPerigee = -r * sin(u) * cos(i) / (h * flooredSinI) * rad };
    return { radial, inTrack, crossTrack };
}

ClassicalSensitivity ClassicalElementModel::compute_max_sensitivity(const Elements& elements, const std::vector<Angle>& fastAngles) const
{
    // Each element's best-case rate over the orbit, each possibly at a different fast angle and thrust direction
    ClassicalSensitivity maxSensitivity{};
    for (const Angle& fastAngle : fastAngles) {
        const auto [radial, inTrack, crossTrack] = compute_sensitivities(move_to_fast_angle(elements, fastAngle));
        maxSensitivity.semimajorAxis             = std::max(
            maxSensitivity.semimajorAxis,
            compute_magnitude<Distance>(radial.semimajorAxis, inTrack.semimajorAxis, crossTrack.semimajorAxis)
        );
        maxSensitivity.eccentricity = std::max(
            maxSensitivity.eccentricity,
            compute_magnitude<Unitless>(radial.eccentricity, inTrack.eccentricity, crossTrack.eccentricity)
        );
        maxSensitivity.inclination = std::max(
            maxSensitivity.inclination, compute_magnitude<Angle>(radial.inclination, inTrack.inclination, crossTrack.inclination)
        );
        maxSensitivity.rightAscension = std::max(
            maxSensitivity.rightAscension,
            compute_magnitude<Angle>(radial.rightAscension, inTrack.rightAscension, crossTrack.rightAscension)
        );
        maxSensitivity.argumentOfPerigee = std::max(
            maxSensitivity.argumentOfPerigee,
            compute_magnitude<Angle>(radial.argumentOfPerigee, inTrack.argumentOfPerigee, crossTrack.argumentOfPerigee)
        );
    }
    return maxSensitivity;
}

LyapunovValue
    ClassicalElementModel::compute_weighted_time_to_go(const Elements& elements, const ClassicalSensitivity& maxSensitivity, const Acceleration& thrustAcceleration) const
{
    const Unitless zero = 0.0 * one;
    LyapunovValue sum   = LyapunovValue::zero();
    if (_target.semimajorAxisWeight != zero) {
        const Distance difference = elements.get_semimajor() - *_target.semimajorAxis;
        sum += compute_time_to_go_term<Distance>(
            difference,
            maxSensitivity.semimajorAxis,
            thrustAcceleration,
            _target.semimajorAxisWeight,
            compute_size_scaling(difference, *_target.semimajorAxis)
        );
    }

    if (_target.eccentricityWeight != zero) {
        sum += compute_time_to_go_term<Unitless>(
            elements.get_eccentricity() - *_target.eccentricity,
            maxSensitivity.eccentricity,
            thrustAcceleration,
            _target.eccentricityWeight
        );
    }

    if (_target.inclinationWeight != zero) {
        sum += compute_time_to_go_term<Angle>(
            elements.get_inclination() - *_target.inclination, maxSensitivity.inclination, thrustAcceleration, _target.inclinationWeight
        );
    }

    if (_target.rightAscensionWeight != zero) {
        sum += compute_time_to_go_term<Angle>(
            astro::wrap_to_pm_pi(elements.get_right_ascension() - *_target.rightAscension),
            maxSensitivity.rightAscension,
            thrustAcceleration,
            _target.rightAscensionWeight
        );
    }

    if (_target.argumentOfPerigeeWeight != zero) {
        sum += compute_time_to_go_term<Angle>(
            astro::wrap_to_pm_pi(elements.get_argument_of_perigee() - *_target.argumentOfPerigee),
            maxSensitivity.argumentOfPerigee,
            thrustAcceleration,
            _target.argumentOfPerigeeWeight
        );
    }
    return sum;
}

ClassicalElementModel::Elements
    ClassicalElementModel::apply_targeted_change(const Elements& elements, const ClassicalSensitivity& sensitivity, const Velocity& deltaV) const
{
    const Unitless zero = 0.0 * one;
    Elements changed    = elements;
    if (_target.semimajorAxisWeight != zero) { changed.get_semimajor() += sensitivity.semimajorAxis * deltaV; }
    if (_target.eccentricityWeight != zero) { changed.get_eccentricity() += sensitivity.eccentricity * deltaV; }
    if (_target.inclinationWeight != zero) { changed.get_inclination() += sensitivity.inclination * deltaV; }
    if (_target.rightAscensionWeight != zero) { changed.get_right_ascension() += sensitivity.rightAscension * deltaV; }
    if (_target.argumentOfPerigeeWeight != zero) {
        changed.get_argument_of_perigee() += sensitivity.argumentOfPerigee * deltaV;
    }
    return changed;
}

bool ClassicalElementModel::is_converged(const Elements& elements) const
{
    const Unitless zero = 0.0 * one;
    if (_target.semimajorAxisWeight != zero &&
        mp_units::abs(elements.get_semimajor() - *_target.semimajorAxis) > _target.semimajorAxisTolerance) {
        return false;
    }

    if (_target.eccentricityWeight != zero &&
        mp_units::abs(elements.get_eccentricity() - *_target.eccentricity) > _target.eccentricityTolerance) {
        return false;
    }

    if (_target.inclinationWeight != zero &&
        mp_units::abs(elements.get_inclination() - *_target.inclination) > _target.inclinationTolerance) {
        return false;
    }

    if (_target.rightAscensionWeight != zero &&
        mp_units::abs(astro::wrap_to_pm_pi(elements.get_right_ascension() - *_target.rightAscension)) > _target.rightAscensionTolerance) {
        return false;
    }

    if (_target.argumentOfPerigeeWeight != zero &&
        mp_units::abs(astro::wrap_to_pm_pi(elements.get_argument_of_perigee() - *_target.argumentOfPerigee)) >
            _target.argumentOfPerigeeTolerance) {
        return false;
    }
    return true;
}

Distance ClassicalElementModel::compute_periapsis_radius(const Elements& elements) const
{
    return elements.get_semimajor() * (1.0 * one - elements.get_eccentricity());
}

Time ClassicalElementModel::compute_period(const Elements& elements) const
{
    return compute_period_from_semimajor(elements.get_semimajor(), _mu);
}

std::string ClassicalElementModel::describe_targets() const
{
    const Unitless zero = 0.0 * one;
    std::string targeted;
    add_target_name(targeted, _target.semimajorAxisWeight != zero, "semimajor axis");
    add_target_name(targeted, _target.eccentricityWeight != zero, "eccentricity");
    add_target_name(targeted, _target.inclinationWeight != zero, "inclination");
    add_target_name(targeted, _target.rightAscensionWeight != zero, "right ascension");
    add_target_name(targeted, _target.argumentOfPerigeeWeight != zero, "argument of perigee");
    return "Classical Q-Law targeting " + targeted;
}

// ---------------------------------------------------------------------------------------------------------------------
// Modified equinoctial elements, fast angle = true longitude
// ---------------------------------------------------------------------------------------------------------------------

EquinoctialQLawTarget
    EquinoctialQLawTarget::build_from_keplerian(const astro::Keplerian<astro::frames::primary>& elements, const GravParam& mu)
{
    const astro::Equinoctial<astro::frames::primary> equinoctial(elements, mu);
    return EquinoctialQLawTarget{ .semilatusRectum = equinoctial.get_semilatus(),
                                  .f               = equinoctial.get_f(),
                                  .g               = equinoctial.get_g(),
                                  .h               = equinoctial.get_h(),
                                  .k               = equinoctial.get_k() };
}

EquinoctialElementModel::EquinoctialElementModel(const EquinoctialQLawTarget& target, const GravParam& mu) :
    _target(target),
    _mu(mu)
{
    const Unitless zero = 0.0 * one;
    if (_target.semilatusRectumWeight == zero && _target.fWeight == zero && _target.gWeight == zero &&
        _target.hWeight == zero && _target.kWeight == zero) {
        throw std::invalid_argument("Q-Law needs at least one targeted element with a non-zero weight.");
    }
}

EquinoctialElementModel::Elements EquinoctialElementModel::compute_elements(const astro::Cartesian<astro::frames::primary>& state) const
{
    return Elements(state, _mu);
}

EquinoctialElementModel::Elements EquinoctialElementModel::move_to_fast_angle(const Elements& elements, const Angle& fastAngle) const
{
    Elements moved             = elements;
    moved.get_true_longitude() = fastAngle;
    return moved;
}

RicComponents<EquinoctialSensitivity> EquinoctialElementModel::compute_sensitivities(const Elements& elements) const
{
    using mp_units::si::cos;
    using mp_units::si::sin;

    const Distance& p   = elements.get_semilatus();
    const Unitless& f   = elements.get_f();
    const Unitless& g   = elements.get_g();
    const Unitless& h   = elements.get_h();
    const Unitless& k   = elements.get_k();
    const Unitless cosL = cos(elements.get_true_longitude());
    const Unitless sinL = sin(elements.get_true_longitude());

    const Unitless w                 = 1.0 * one + f * cosL + g * sinL;
    const Unitless sSquared          = 1.0 * one + h * h + k * k;
    const PerVelocity<Unitless> root = mp_units::sqrt(p / _mu);
    const Unitless nodeTerm          = h * sinL - k * cosL;

    // Typed zeros for the components that thrust in a given direction does not change
    const PerVelocity<Distance> noSize   = 0.0 * s;
    const PerVelocity<Unitless> noChange = 0.0 * root;

    // Gauss variational equations for modified equinoctial elements, per unit acceleration
    const EquinoctialSensitivity radial{ .semilatusRectum = noSize, .f = root * sinL, .g = -root * cosL, .h = noChange, .k = noChange };
    const EquinoctialSensitivity inTrack{ .semilatusRectum = 2.0 * p * root / w,
                                          .f               = root * ((w + 1.0 * one) * cosL + f) / w,
                                          .g               = root * ((w + 1.0 * one) * sinL + g) / w,
                                          .h               = noChange,
                                          .k               = noChange };
    const EquinoctialSensitivity crossTrack{ .semilatusRectum = noSize,
                                             .f               = -root * nodeTerm * g / w,
                                             .g               = root * nodeTerm * f / w,
                                             .h               = root * sSquared * cosL / (2.0 * w),
                                             .k               = root * sSquared * sinL / (2.0 * w) };
    return { radial, inTrack, crossTrack };
}

EquinoctialSensitivity EquinoctialElementModel::compute_max_sensitivity(const Elements& elements, const std::vector<Angle>& fastAngles) const
{
    // Each element's best-case rate over the orbit, each possibly at a different fast angle and thrust direction
    EquinoctialSensitivity maxSensitivity{};
    for (const Angle& fastAngle : fastAngles) {
        const auto [radial, inTrack, crossTrack] = compute_sensitivities(move_to_fast_angle(elements, fastAngle));
        maxSensitivity.semilatusRectum           = std::max(
            maxSensitivity.semilatusRectum,
            compute_magnitude<Distance>(radial.semilatusRectum, inTrack.semilatusRectum, crossTrack.semilatusRectum)
        );
        maxSensitivity.f = std::max(maxSensitivity.f, compute_magnitude<Unitless>(radial.f, inTrack.f, crossTrack.f));
        maxSensitivity.g = std::max(maxSensitivity.g, compute_magnitude<Unitless>(radial.g, inTrack.g, crossTrack.g));
        maxSensitivity.h = std::max(maxSensitivity.h, compute_magnitude<Unitless>(radial.h, inTrack.h, crossTrack.h));
        maxSensitivity.k = std::max(maxSensitivity.k, compute_magnitude<Unitless>(radial.k, inTrack.k, crossTrack.k));
    }
    return maxSensitivity;
}

LyapunovValue
    EquinoctialElementModel::compute_weighted_time_to_go(const Elements& elements, const EquinoctialSensitivity& maxSensitivity, const Acceleration& thrustAcceleration) const
{
    const Unitless zero = 0.0 * one;
    LyapunovValue sum   = LyapunovValue::zero();
    if (_target.semilatusRectumWeight != zero) {
        const Distance difference = elements.get_semilatus() - _target.semilatusRectum;
        sum += compute_time_to_go_term<Distance>(
            difference,
            maxSensitivity.semilatusRectum,
            thrustAcceleration,
            _target.semilatusRectumWeight,
            compute_size_scaling(difference, _target.semilatusRectum)
        );
    }

    if (_target.fWeight != zero) {
        sum += compute_time_to_go_term<Unitless>(
            elements.get_f() - _target.f, maxSensitivity.f, thrustAcceleration, _target.fWeight
        );
    }

    if (_target.gWeight != zero) {
        sum += compute_time_to_go_term<Unitless>(
            elements.get_g() - _target.g, maxSensitivity.g, thrustAcceleration, _target.gWeight
        );
    }

    if (_target.hWeight != zero) {
        sum += compute_time_to_go_term<Unitless>(
            elements.get_h() - _target.h, maxSensitivity.h, thrustAcceleration, _target.hWeight
        );
    }

    if (_target.kWeight != zero) {
        sum += compute_time_to_go_term<Unitless>(
            elements.get_k() - _target.k, maxSensitivity.k, thrustAcceleration, _target.kWeight
        );
    }
    return sum;
}

EquinoctialElementModel::Elements
    EquinoctialElementModel::apply_targeted_change(const Elements& elements, const EquinoctialSensitivity& sensitivity, const Velocity& deltaV) const
{
    const Unitless zero = 0.0 * one;
    Elements changed    = elements;
    if (_target.semilatusRectumWeight != zero) { changed.get_semilatus() += sensitivity.semilatusRectum * deltaV; }
    if (_target.fWeight != zero) { changed.get_f() += sensitivity.f * deltaV; }
    if (_target.gWeight != zero) { changed.get_g() += sensitivity.g * deltaV; }
    if (_target.hWeight != zero) { changed.get_h() += sensitivity.h * deltaV; }
    if (_target.kWeight != zero) { changed.get_k() += sensitivity.k * deltaV; }
    return changed;
}

bool EquinoctialElementModel::is_converged(const Elements& elements) const
{
    const Unitless zero = 0.0 * one;
    return (_target.semilatusRectumWeight == zero ||
            mp_units::abs(elements.get_semilatus() - _target.semilatusRectum) <= _target.semilatusRectumTolerance) &&
           (_target.fWeight == zero || mp_units::abs(elements.get_f() - _target.f) <= _target.fTolerance) &&
           (_target.gWeight == zero || mp_units::abs(elements.get_g() - _target.g) <= _target.gTolerance) &&
           (_target.hWeight == zero || mp_units::abs(elements.get_h() - _target.h) <= _target.hTolerance) &&
           (_target.kWeight == zero || mp_units::abs(elements.get_k() - _target.k) <= _target.kTolerance);
}

Distance EquinoctialElementModel::compute_periapsis_radius(const Elements& elements) const
{
    return elements.get_semilatus() / (1.0 * one + mp_units::hypot(elements.get_f(), elements.get_g()));
}

Time EquinoctialElementModel::compute_period(const Elements& elements) const
{
    const Unitless eccentricitySquared = elements.get_f() * elements.get_f() + elements.get_g() * elements.get_g();
    return compute_period_from_semimajor(elements.get_semilatus() / (1.0 * one - eccentricitySquared), _mu);
}

std::string EquinoctialElementModel::describe_targets() const
{
    const Unitless zero = 0.0 * one;
    std::string targeted;
    add_target_name(targeted, _target.semilatusRectumWeight != zero, "p");
    add_target_name(targeted, _target.fWeight != zero, "f");
    add_target_name(targeted, _target.gWeight != zero, "g");
    add_target_name(targeted, _target.hWeight != zero, "h");
    add_target_name(targeted, _target.kWeight != zero, "k");
    return "Equinoctial Q-Law targeting " + targeted;
}

} // namespace qlaw
} // namespace hermes
} // namespace astrea
