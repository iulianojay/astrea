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

#include <hermes/secular/SecularDrift.hpp>

#include <numbers>

#include <mp-units/math.h>
#include <mp-units/systems/si/math.h>

namespace astrea {
namespace hermes {
namespace secular {

using mp_units::one;
using mp_units::si::unit_symbols::rad;

J2SecularDrift::J2SecularDrift(const Velocity& semimajorAxisRate, const AngularVelocity& inclinationRate) :
    _semimajorAxisRate(semimajorAxisRate),
    _inclinationRate(inclinationRate),
    _mu(astro::get_mu<astro::frames::primary.origin>()),
    _equatorialRadius(astro::get_equatorial_radius<astro::frames::primary.origin>()),
    _j2(astro::get_j2<astro::frames::primary.origin>())
{
}

SecularRates J2SecularDrift::compute_rates(const Distance& semimajorAxis, const Angle& inclination) const
{
    const Unitless radiusRatioSquared = (_equatorialRadius / semimajorAxis) * (_equatorialRadius / semimajorAxis);
    const auto meanMotion             = mp_units::sqrt(_mu / (semimajorAxis * semimajorAxis * semimajorAxis));
    const Time keplerianPeriod        = 2.0 * std::numbers::pi / meanMotion;
    const Unitless sinInclination     = mp_units::si::sin(inclination);

    return SecularRates{ .semimajorAxisRate = _semimajorAxisRate,
                         .inclinationRate   = _inclinationRate,
                         .rightAscensionRate = -1.5 * _j2 * radiusRatioSquared * meanMotion * mp_units::si::cos(inclination) * rad,
                         .nodalPeriod = keplerianPeriod * (1.0 * one - 0.75 * radiusRatioSquared * _j2 *
                                                                           (6.0 * one - 8.0 * sinInclination * sinInclination)) };
}

} // namespace secular
} // namespace hermes
} // namespace astrea
