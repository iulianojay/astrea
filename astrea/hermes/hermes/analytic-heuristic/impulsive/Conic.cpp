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

#include <hermes/analytic-heuristic/impulsive/Conic.hpp>

#include <cmath>
#include <numbers>
#include <stdexcept>

#include <mp-units/math.h>
#include <mp-units/systems/si/math.h>

#include <astro/utilities/conversions.hpp>

namespace astrea {
namespace hermes {
namespace impulsive {

using mp_units::one;
using mp_units::si::unit_symbols::rad;

namespace {

const Angle TWO_PI = 2.0 * std::numbers::pi * rad; //!< One full revolution

//! Below this the orbit is treated as circular and the periapsis direction becomes a reference direction
const Unitless CIRCULAR_ECCENTRICITY = 1.0e-12 * one;

//! Mean-anomaly separation below which two points on an orbit are treated as the same point
const Angle SAME_POINT = 1.0e-9 * rad;

} // namespace

astro::Direction<astro::frames::primary>
    rotate_about_axis(const astro::Direction<astro::frames::primary>& vector, const astro::Direction<astro::frames::primary>& axis, const Angle& angle)
{
    const Unitless c     = mp_units::si::cos(angle);
    const Unitless s     = mp_units::si::sin(angle);
    const Unitless along = axis.dot(vector);

    // Rodrigues' rotation formula
    return vector * c + axis.cross(vector) * s + axis * (along * (1.0 * one - c));
}

Conic Conic::build_from_state(const astro::Cartesian<astro::frames::primary>& state, const GravParam& mu)
{
    const astro::RadiusVector<astro::frames::primary> r   = state.get_position();
    const astro::VelocityVector<astro::frames::primary> v = state.get_velocity();
    const Distance rMag                                   = r.norm();
    const Velocity vMag                                   = v.norm();
    const astro::Direction<astro::frames::primary> rHat   = r.direction();
    const astro::Direction<astro::frames::primary> vHat   = v.direction();
    const auto h                                          = r.cross(v);

    Conic conic;
    conic.mu   = mu;
    conic.wHat = h.direction();
    conic.p    = h.norm() * h.norm() / mu;

    // e = ((v^2 - mu/r) r - (r.v) v) / mu, split into unitless coefficients on unit vectors
    const Unitless radialCoefficient   = (vMag * vMag - mu / rMag) * rMag / mu;
    const Unitless velocityCoefficient = r.dot(v) * vMag / mu;
    const astro::Direction<astro::frames::primary> eccentricity(rHat * radialCoefficient - vHat * velocityCoefficient);

    conic.e = eccentricity.norm();
    if (conic.e >= 1.0 * one) {
        throw std::invalid_argument("Impulsive transfers require closed (elliptical) orbits.");
    }

    // A circular orbit has no periapsis, so the current radial direction serves as the in-plane reference
    conic.pHat = (conic.e > CIRCULAR_ECCENTRICITY) ? eccentricity.direction() : rHat;
    conic.qHat = conic.wHat.cross(conic.pHat);
    return conic;
}

Conic Conic::build_from_apsides(
    const Distance& r1,
    const astro::Direction<astro::frames::primary>& direction,
    const Distance& r2,
    const astro::Direction<astro::frames::primary>& normal,
    const GravParam& mu
)
{
    const bool firstIsPeriapsis = r1 <= r2;
    const Distance rp           = firstIsPeriapsis ? r1 : r2;
    const Distance ra           = firstIsPeriapsis ? r2 : r1;

    Conic conic;
    conic.mu   = mu;
    conic.e    = (ra - rp) / (ra + rp);
    conic.p    = 2.0 * ra * rp / (ra + rp);
    conic.wHat = normal;
    conic.pHat = firstIsPeriapsis ? direction : -direction;
    conic.qHat = conic.wHat.cross(conic.pHat);
    return conic;
}

Distance Conic::get_semimajor() const { return p / (1.0 * one - e * e); }

Distance Conic::get_periapsis_radius() const { return p / (1.0 * one + e); }

Distance Conic::get_apoapsis_radius() const { return p / (1.0 * one - e); }

Time Conic::get_period() const
{
    const Distance a = get_semimajor();
    return 2.0 * std::numbers::pi * mp_units::sqrt(a * a * a / mu);
}

Angle Conic::compute_true_anomaly_of_direction(const astro::Direction<astro::frames::primary>& direction) const
{
    // std::atan2 needs raw values; both arguments are dimensionless projections
    return std::atan2(direction.dot(qHat).numerical_value_in(one), direction.dot(pHat).numerical_value_in(one)) * rad;
}

Distance Conic::compute_radius_at_true_anomaly(const Angle& trueAnomaly) const
{
    return p / (1.0 * one + e * mp_units::si::cos(trueAnomaly));
}

astro::RadiusVector<astro::frames::primary> Conic::compute_position_at_true_anomaly(const Angle& trueAnomaly) const
{
    const Distance r = compute_radius_at_true_anomaly(trueAnomaly);
    return astro::RadiusVector<astro::frames::primary>(
        pHat * (r * mp_units::si::cos(trueAnomaly)) + qHat * (r * mp_units::si::sin(trueAnomaly))
    );
}

astro::VelocityVector<astro::frames::primary> Conic::compute_velocity_at_true_anomaly(const Angle& trueAnomaly) const
{
    const Velocity scale = mp_units::sqrt(mu / p);
    return astro::VelocityVector<astro::frames::primary>(
        pHat * (-scale * mp_units::si::sin(trueAnomaly)) + qHat * (scale * (e + mp_units::si::cos(trueAnomaly)))
    );
}

astro::Cartesian<astro::frames::primary> Conic::compute_state_at_true_anomaly(const Angle& trueAnomaly) const
{
    return astro::Cartesian<astro::frames::primary>(compute_position_at_true_anomaly(trueAnomaly), compute_velocity_at_true_anomaly(trueAnomaly));
}

Distance Conic::compute_radius_along_direction(const astro::Direction<astro::frames::primary>& direction) const
{
    return compute_radius_at_true_anomaly(compute_true_anomaly_of_direction(direction));
}

astro::VelocityVector<astro::frames::primary>
    Conic::compute_velocity_along_direction(const astro::Direction<astro::frames::primary>& direction) const
{
    return compute_velocity_at_true_anomaly(compute_true_anomaly_of_direction(direction));
}

Time Conic::compute_time_between_true_anomalies(const Angle& from, const Angle& to) const
{
    // Time is proportional to the forward sweep in mean anomaly
    const Angle meanFrom = astro::convert_true_anomaly_to_mean_anomaly(astro::wrap_angle(from), e);
    const Angle meanTo   = astro::convert_true_anomaly_to_mean_anomaly(astro::wrap_angle(to), e);
    const Angle sweep    = astro::wrap_angle(meanTo - meanFrom);

    // Coincident points are zero time apart, not a full revolution because of round-off
    if (TWO_PI - sweep < SAME_POINT) { return Time::zero(); }
    return get_period() * (sweep / TWO_PI);
}

Angle Conic::compute_true_anomaly_after_time(const Angle& from, const Time& dt) const
{
    const Angle meanFrom = astro::convert_true_anomaly_to_mean_anomaly(astro::wrap_angle(from), e);
    // Mean anomaly advances uniformly in time
    const Angle meanTo = meanFrom + TWO_PI * (dt / get_period());
    return astro::convert_mean_anomaly_to_true_anomaly(astro::wrap_angle(meanTo), e);
}

Conic Conic::build_rotated_about_axis(const astro::Direction<astro::frames::primary>& axis, const Angle& angle) const
{
    Conic result = *this;
    result.pHat  = rotate_about_axis(pHat, axis, angle);
    result.qHat  = rotate_about_axis(qHat, axis, angle);
    result.wHat  = rotate_about_axis(wHat, axis, angle);
    return result;
}

} // namespace impulsive
} // namespace hermes
} // namespace astrea
