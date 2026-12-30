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

#include <hermes/analytic-heuristic/repeat-ground-track/RepeatGroundTrackModel.hpp>

#include <algorithm>
#include <cmath>
#include <numbers>
#include <stdexcept>

#include <mp-units/math.h>
#include <mp-units/systems/si/math.h>

namespace astrea {
namespace hermes {
namespace repeat_ground_track {

using mp_units::one;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::m;
using mp_units::si::unit_symbols::rad;

namespace {

constexpr std::size_t SIMPSON_INTERVALS   = 8;  //!< Composite Simpson intervals across a semimajor-axis ramp (even)
constexpr std::size_t MAX_ROOT_ITERATIONS = 50; //!< Secant iterations before a root search gives up
const Distance ROOT_TOLERANCE             = 1.0e-3 * m;   //!< Semimajor-axis step at which a root search stops
const Distance ROOT_PROBE                 = 1.0 * km;     //!< Initial secant step of a root search
const Angle INCLINATION_DIFFERENCE_STEP   = 1.0e-6 * rad; //!< Central-difference step of dg/di

/**
 * @brief Find a root of a function of the semimajor axis with the secant method
 *
 * @tparam Function A callable taking a Distance and returning a quantity
 * @param function The function to zero
 * @param guess The starting semimajor axis
 * @param description What is being solved for, for the error message
 * @return Distance The root
 * @throws std::runtime_error If the search does not converge
 */
template <class Function>
Distance find_semimajor_axis_root(const Function& function, const Distance& guess, const char* description)
{
    Distance previous     = guess;
    auto previousResidual = function(previous);
    Distance current      = guess + ROOT_PROBE;
    for (std::size_t iteration = 0; iteration < MAX_ROOT_ITERATIONS; ++iteration) {
        const auto residual = function(current);
        if (residual == previousResidual) { break; }
        const Distance step = residual * (current - previous) / (residual - previousResidual);
        previous            = current;
        previousResidual    = residual;
        current -= step;
        if (mp_units::abs(step) < ROOT_TOLERANCE) { return current; }
    }
    throw std::runtime_error(std::string("The search for the ") + description + " did not converge.");
}

} // namespace

RepeatGroundTrackPolynomial::RepeatGroundTrackPolynomial(const Velocity& linearRate, const Acceleration& quadraticAcceleration) :
    _linearRate(linearRate),
    _quadraticAcceleration(quadraticAcceleration)
{
}

Distance RepeatGroundTrackPolynomial::compute_displacement(const Time& duration) const
{
    return duration * (_linearRate + _quadraticAcceleration * duration);
}

Velocity RepeatGroundTrackPolynomial::compute_gradient(const Time& duration) const
{
    return _linearRate + 2.0 * _quadraticAcceleration * duration;
}

std::pair<Distance, Distance> RepeatGroundTrackPolynomial::compute_displacement_bounds(const Time& firstTime, const Time& lastTime) const
{
    const Distance first = compute_displacement(firstTime);
    const Distance last  = compute_displacement(lastTime);
    Distance lower       = std::min(first, last);
    Distance upper       = std::max(first, last);
    if (_quadraticAcceleration != Acceleration::zero()) {
        // The parabola's turning point, when it falls inside the interval
        const Time stationaryTime = -_linearRate / (2.0 * _quadraticAcceleration);
        if (stationaryTime >= firstTime && stationaryTime <= lastTime) {
            const Distance stationary = compute_displacement(stationaryTime);
            lower                     = std::min(lower, stationary);
            upper                     = std::max(upper, stationary);
        }
    }
    return { lower, upper };
}

std::optional<Time> RepeatGroundTrackPolynomial::find_nonnegative_root(const Distance& constant, const std::optional<Time>& maximum) const
{
    const auto isAdmissible = [&maximum](const Time& root) {
        return mp_units::isfinite(root) && root >= Time::zero() && (!maximum || root <= *maximum);
    };
    if (constant == Distance::zero()) {
        return isAdmissible(Time::zero()) ? std::optional{ Time::zero() } : std::nullopt;
    }
    if (_quadraticAcceleration == Acceleration::zero()) {
        if (_linearRate == Velocity::zero()) { return std::nullopt; }
        const Time root = -constant / _linearRate;
        return isAdmissible(root) ? std::optional{ root } : std::nullopt;
    }

    // Numerically stable quadratic roots: q = -(b + sign(b) sqrt(b^2 - 4 a c)) / 2, roots q / a and c / q
    const auto discriminant = _linearRate * _linearRate - 4.0 * _quadraticAcceleration * constant;
    if (discriminant < decltype(discriminant)::zero()) { return std::nullopt; }
    const Velocity radical   = mp_units::sqrt(discriminant);
    const Velocity numerator = -0.5 * (_linearRate + (_linearRate >= Velocity::zero() ? radical : -radical));
    std::optional<Time> result;
    for (const Time root : { Time{ numerator / _quadraticAcceleration }, Time{ constant / numerator } }) {
        if (isAdmissible(root) && (!result || root < *result)) { result = root; }
    }
    return result;
}

bool RepeatSlotFamily::contains(long slot) const
{
    const auto signedModulus = static_cast<long>(modulus);
    const long remainder     = (slot - static_cast<long>(residue)) % signedModulus;
    return remainder == 0;
}

RepeatGroundTrackModel::RepeatGroundTrackModel(std::shared_ptr<const secular::SecularDriftModel> drift, const ReferenceOrbit& reference) :
    _drift(std::move(drift)),
    _reference(reference),
    _equatorialRadius(astro::get_equatorial_radius<astro::frames::primary.origin>()),
    _rotationRate(astro::get_rotation_rate<astro::frames::primary.origin>())
{
    if (!_drift) { throw std::invalid_argument("A repeat-ground-track model needs a secular drift model."); }
    if (_reference.semimajorAxis <= _equatorialRadius) {
        throw std::invalid_argument("The repeat-ground-track reference orbit must be above the primary's surface.");
    }
    if (_reference.revolutions == 0) {
        throw std::invalid_argument("A repeat ground track needs at least one revolution.");
    }
    _referenceRates = _drift->compute_rates(_reference.semimajorAxis, _reference.inclination);
}

Distance
    RepeatGroundTrackModel::find_repeat_semimajor_axis(const secular::SecularDriftModel& drift, const Angle& inclination, std::size_t revolutions, std::size_t days)
{
    if (revolutions == 0 || days == 0) {
        throw std::invalid_argument("A repeat ground track needs at least one revolution and one day.");
    }
    const GravParam mu                 = astro::get_mu<astro::frames::primary.origin>();
    const AngularVelocity rotationRate = astro::get_rotation_rate<astro::frames::primary.origin>();
    const double revolutionsPerDay     = static_cast<double>(revolutions) / static_cast<double>(days);

    // N nodal periods span D nodal days: N T (wE - dOmega/dt) = 2 pi D
    const auto computeResidual = [&](const Distance& semimajorAxis) {
        const secular::SecularRates rates = drift.compute_rates(semimajorAxis, inclination);
        return revolutionsPerDay * rates.nodalPeriod * (rotationRate - rates.rightAscensionRate) - 2.0 * std::numbers::pi * rad;
    };

    // Keplerian guess, ignoring precession: T = 2 pi D / (N wE)
    const Time period             = 2.0 * std::numbers::pi * rad / (revolutionsPerDay * rotationRate);
    const auto meanMotion         = 2.0 * std::numbers::pi / period;
    const Distance keplerianGuess = mp_units::cbrt(mu / (meanMotion * meanMotion));
    return find_semimajor_axis_root(computeResidual, keplerianGuess, "repeat-ground-track semimajor axis");
}

Distance RepeatGroundTrackModel::get_repeat_spacing() const
{
    return 2.0 * std::numbers::pi * _equatorialRadius / static_cast<double>(_reference.revolutions);
}

Distance RepeatGroundTrackModel::compute_ground_track_error(const Angle& nodeLongitude, const Angle& targetLongitude) const
{
    return _equatorialRadius * astro::wrap_to_pm_pi(nodeLongitude - targetLongitude) / rad;
}

Distance RepeatGroundTrackModel::compute_slot_residual(const Distance& groundTrackError) const
{
    const Distance spacing = get_repeat_spacing();
    const double slot      = std::floor((groundTrackError / spacing).numerical_value_in(one) + 0.5);
    return groundTrackError - slot * spacing;
}

Velocity RepeatGroundTrackModel::compute_drift_rate(const Distance& semimajorAxis, const Angle& inclination) const
{
    const secular::SecularRates rates = _drift->compute_rates(semimajorAxis, inclination);
    const AngularVelocity nodeDrift   = rates.rightAscensionRate - _rotationRate;
    const AngularVelocity referenceDrift =
        (_referenceRates.rightAscensionRate - _rotationRate) * (_referenceRates.nodalPeriod / rates.nodalPeriod);
    return _equatorialRadius * (nodeDrift - referenceDrift) / rad;
}

RepeatGroundTrackPolynomial
    RepeatGroundTrackModel::build_segment_polynomial(const Distance& initialSemimajorAxis, const Distance& finalSemimajorAxis, const Angle& inclination) const
{
    // Ramp-averaged drift rate by composite Simpson's rule
    Velocity weightedSum = Velocity::zero();
    for (std::size_t index = 0; index <= SIMPSON_INTERVALS; ++index) {
        const double fraction        = static_cast<double>(index) / static_cast<double>(SIMPSON_INTERVALS);
        const double weight          = (index == 0 || index == SIMPSON_INTERVALS) ? 1.0 : (index % 2 == 1 ? 4.0 : 2.0);
        const Distance semimajorAxis = initialSemimajorAxis + fraction * (finalSemimajorAxis - initialSemimajorAxis);
        weightedSum += weight * compute_drift_rate(semimajorAxis, inclination);
    }
    const Velocity linearRate = weightedSum / (3.0 * static_cast<double>(SIMPSON_INTERVALS));

    // Natural inclination drift bends the GTE quadratically: 1/2 dg/di di/dt t^2
    const Distance middle                 = 0.5 * (initialSemimajorAxis + finalSemimajorAxis);
    const AngularVelocity inclinationRate = _drift->compute_rates(middle, inclination).inclinationRate;
    const Velocity rateDifference         = compute_drift_rate(middle, inclination + INCLINATION_DIFFERENCE_STEP) -
                                    compute_drift_rate(middle, inclination - INCLINATION_DIFFERENCE_STEP);
    const Acceleration quadraticAcceleration = 0.5 * rateDifference * inclinationRate / (2.0 * INCLINATION_DIFFERENCE_STEP);

    return RepeatGroundTrackPolynomial(linearRate, quadraticAcceleration);
}

Distance RepeatGroundTrackModel::find_stable_semimajor_axis(const Angle& inclination) const
{
    return find_semimajor_axis_root(
        [&](const Distance& semimajorAxis) { return compute_drift_rate(semimajorAxis, inclination); }, _reference.semimajorAxis, "stable semimajor axis"
    );
}

Distance RepeatGroundTrackModel::find_semimajor_axis_for_nodal_period(const Time& nodalPeriod, const Angle& inclination) const
{
    return find_semimajor_axis_root(
        [&](const Distance& semimajorAxis) {
            return _drift->compute_rates(semimajorAxis, inclination).nodalPeriod - nodalPeriod;
        },
        _reference.semimajorAxis,
        "semimajor axis of the measured nodal period"
    );
}

} // namespace repeat_ground_track
} // namespace hermes
} // namespace astrea
