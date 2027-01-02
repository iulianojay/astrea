

# File OsculatingDsstCoordinates.ipp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**orbital\_elements**](dir_6eb62f1e639545772a8b9a71f7b1d0b7.md) **>** [**OsculatingDsstCoordinates.ipp**](OsculatingDsstCoordinates_8ipp.md)

[Go to the documentation of this file](OsculatingDsstCoordinates_8ipp.md)


```C++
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

#include <stdexcept>

#include <mp-units/math.h>
#include <mp-units/systems/si/math.h>

#include <astro/utilities/conversions.hpp>

namespace astrea {
namespace astro {

namespace detail {

template <IsFrame auto frame>
struct EquinoctialPlane {
    CartesianVector<Unitless, frame> f; 
    CartesianVector<Unitless, frame> g; 
};

template <IsFrame auto frame>
EquinoctialPlane<frame> build_equinoctial_plane(const Unitless& p, const Unitless& q)
{
    using mp_units::one;
    const Unitless scale = 1.0 * one / (1.0 * one + p * p + q * q);
    return { .f = CartesianVector<Unitless, frame>{ (1.0 * one - p * p + q * q) * scale, 2.0 * p * q * scale, -2.0 * p * scale },
             .g = CartesianVector<Unitless, frame>{ 2.0 * p * q * scale, (1.0 * one + p * p - q * q) * scale, 2.0 * q * scale } };
}

} // namespace detail

template <IsFrame auto _frame_>
OsculatingDsstCoordinates<_frame_>::OsculatingDsstCoordinates(const Cartesian<_frame_>& cartesian, const GravParam& mu)
{
    using mp_units::one;
    using mp_units::si::unit_symbols::rad;

    const RadiusVector<_frame_> position   = cartesian.get_position();
    const VelocityVector<_frame_> velocity = cartesian.get_velocity();
    const Distance radius                  = position.norm();
    const Velocity speed                   = velocity.norm();

    // Orbit normal w = (sin i sin Omega, -sin i cos Omega, cos i): p = w_x / (1 + w_z), q = -w_y / (1 + w_z)
    const auto angularMomentum = position.cross(velocity);
    const auto momentumNorm    = angularMomentum.norm();
    const Unitless wx          = angularMomentum.get_x() / momentumNorm;
    const Unitless wy          = angularMomentum.get_y() / momentumNorm;
    const Unitless wz          = angularMomentum.get_z() / momentumNorm;
    if (wz <= -1.0 * one + 1.0e-12 * one) {
        throw std::invalid_argument("Direct equinoctial coordinates are singular for retrograde equatorial orbits.");
    }
    _p         = wx / (1.0 * one + wz);
    _q         = -wy / (1.0 * one + wz);
    _semimajor = 1.0 / (2.0 / radius - speed * speed / mu);

    // Eccentricity vector, projected on the equinoctial frame: k = e . f, h = e . g
    const detail::EquinoctialPlane<_frame_> plane = detail::build_equinoctial_plane<_frame_>(_p, _q);
    const auto vCrossH                            = velocity.cross(angularMomentum);
    const Unitless ex                             = vCrossH.get_x() / mu - position.get_x() / radius;
    const Unitless ey                             = vCrossH.get_y() / mu - position.get_y() / radius;
    const Unitless ez                             = vCrossH.get_z() / mu - position.get_z() / radius;
    _k                                            = ex * plane.f.get_x() + ey * plane.f.get_y() + ez * plane.f.get_z();
    _h                                            = ex * plane.g.get_x() + ey * plane.g.get_y() + ez * plane.g.get_z();

    // Eccentric longitude from the in-plane position, then the mean longitude
    const Distance x =
        position.get_x() * plane.f.get_x() + position.get_y() * plane.f.get_y() + position.get_z() * plane.f.get_z();
    const Distance y =
        position.get_x() * plane.g.get_x() + position.get_y() * plane.g.get_y() + position.get_z() * plane.g.get_z();
    const Unitless root            = mp_units::sqrt(1.0 * one - _h * _h - _k * _k);
    const Unitless beta            = 1.0 * one / (1.0 * one + root);
    const Unitless cosF            = _k + ((1.0 * one - _k * _k * beta) * x - _h * _k * beta * y) / (_semimajor * root);
    const Unitless sinF            = _h + ((1.0 * one - _h * _h * beta) * y - _h * _k * beta * x) / (_semimajor * root);
    const Angle eccentricLongitude = mp_units::si::atan2(sinF, cosF);
    _meanLongitude                 = wrap_angle(eccentricLongitude + (_h * cosF - _k * sinF) * rad);
}

template <IsFrame auto _frame_>
Cartesian<_frame_>::Cartesian(const OsculatingDsstCoordinates<_frame_>& coordinates, const GravParam& mu)
{
    using mp_units::one;
    using mp_units::si::cos;
    using mp_units::si::sin;
    using mp_units::si::unit_symbols::rad;
    static constexpr int maxKeplerIterations = 50;

    const Distance& semimajor = coordinates.get_semimajor();
    const Unitless& h         = coordinates.get_h();
    const Unitless& k         = coordinates.get_k();
    const Angle& lambda       = coordinates.get_mean_longitude();

    // Kepler's equation in the eccentric longitude: lambda = F + h cos F - k sin F
    Angle eccentricLongitude = lambda;
    for (int iteration = 0; iteration < maxKeplerIterations; ++iteration) {
        const Angle residual = eccentricLongitude + (h * cos(eccentricLongitude) - k * sin(eccentricLongitude)) * rad - lambda;
        const Angle step = residual / (1.0 * one - h * sin(eccentricLongitude) - k * cos(eccentricLongitude));
        eccentricLongitude -= step;
        if (mp_units::abs(step) < 1.0e-15 * rad) { break; }
    }

    const Unitless cosF   = cos(eccentricLongitude);
    const Unitless sinF   = sin(eccentricLongitude);
    const Unitless root   = mp_units::sqrt(1.0 * one - h * h - k * k);
    const Unitless beta   = 1.0 * one / (1.0 * one + root);
    const Distance x      = semimajor * ((1.0 * one - h * h * beta) * cosF + h * k * beta * sinF - k);
    const Distance y      = semimajor * ((1.0 * one - k * k * beta) * sinF + h * k * beta * cosF - h);
    const Distance r      = semimajor * (1.0 * one - k * cosF - h * sinF);
    const auto meanMotion = mp_units::sqrt(mu / (semimajor * semimajor * semimajor));
    const Velocity xDot = meanMotion * semimajor * semimajor / r * (h * k * beta * cosF - (1.0 * one - h * h * beta) * sinF);
    const Velocity yDot = meanMotion * semimajor * semimajor / r * ((1.0 * one - k * k * beta) * cosF - h * k * beta * sinF);

    const detail::EquinoctialPlane<_frame_> plane =
        detail::build_equinoctial_plane<_frame_>(coordinates.get_p(), coordinates.get_q());
    *this = Cartesian<_frame_>(
        RadiusVector<_frame_>{ x * plane.f.get_x() + y * plane.g.get_x(),
                               x * plane.f.get_y() + y * plane.g.get_y(),
                               x * plane.f.get_z() + y * plane.g.get_z() },
        VelocityVector<_frame_>{ xDot * plane.f.get_x() + yDot * plane.g.get_x(),
                                 xDot * plane.f.get_y() + yDot * plane.g.get_y(),
                                 xDot * plane.f.get_z() + yDot * plane.g.get_z() }
    );
}

} // namespace astro
} // namespace astrea
```


