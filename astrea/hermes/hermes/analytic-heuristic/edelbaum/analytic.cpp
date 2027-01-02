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

#include <hermes/analytic-heuristic/edelbaum/analytic.hpp>

#include <numbers>
#include <stdexcept>

#include <mp-units/math.h>
#include <mp-units/systems/si/math.h>

namespace astrea {
namespace hermes {
namespace edelbaum {

using mp_units::si::unit_symbols::rad;

EdelbaumSolution::EdelbaumSolution(
    const Distance& initialRadius,
    const Distance& finalRadius,
    const Angle& planeChange,
    const Acceleration& thrustAcceleration,
    const GravParam& mu
) :
    _planeChange(planeChange),
    _thrustAcceleration(thrustAcceleration)
{
    if (initialRadius <= Distance::zero() || finalRadius <= Distance::zero()) {
        throw std::invalid_argument("Edelbaum transfers need positive initial and final radii.");
    }
    if (thrustAcceleration <= Acceleration::zero()) {
        throw std::invalid_argument("Edelbaum transfers need a positive thrust acceleration.");
    }
    if (planeChange < Angle::zero()) {
        throw std::invalid_argument("The Edelbaum plane change is a magnitude and cannot be negative.");
    }

    _initialSpeed = mp_units::sqrt(mu / initialRadius);
    _finalSpeed   = mp_units::sqrt(mu / finalRadius);

    // Edelbaum's averaged plane-change rate brings in the pi/2 factor on the plane change
    const Angle averagedPlaneChange = std::numbers::pi / 2.0 * planeChange;
    _initialYaw =
        mp_units::si::atan2(mp_units::si::sin(averagedPlaneChange) * _finalSpeed, _initialSpeed - _finalSpeed * mp_units::si::cos(averagedPlaneChange));
    _deltaV = mp_units::sqrt(
        _initialSpeed * _initialSpeed - 2.0 * _initialSpeed * _finalSpeed * mp_units::si::cos(averagedPlaneChange) + _finalSpeed * _finalSpeed
    );
}

Time EdelbaumSolution::get_duration() const { return _deltaV / _thrustAcceleration; }

Angle EdelbaumSolution::compute_yaw(const Time& elapsed) const
{
    const Velocity spent = _thrustAcceleration * elapsed;
    return mp_units::si::atan2(_initialSpeed * mp_units::si::sin(_initialYaw), _initialSpeed * mp_units::si::cos(_initialYaw) - spent);
}

Velocity EdelbaumSolution::compute_speed(const Time& elapsed) const
{
    const Velocity spent = _thrustAcceleration * elapsed;
    return mp_units::sqrt(_initialSpeed * _initialSpeed - 2.0 * _initialSpeed * spent * mp_units::si::cos(_initialYaw) + spent * spent);
}

Angle EdelbaumSolution::compute_plane_change(const Time& elapsed) const
{
    // atan2 with a non-negative second argument is atan of the ratio, and stays finite for coplanar transfers
    const Velocity spent = _thrustAcceleration * elapsed;
    const Angle turned =
        mp_units::si::atan2(spent - _initialSpeed * mp_units::si::cos(_initialYaw), _initialSpeed * mp_units::si::sin(_initialYaw));
    return 2.0 / std::numbers::pi * (turned + std::numbers::pi / 2.0 * rad - _initialYaw);
}

} // namespace edelbaum
} // namespace hermes
} // namespace astrea
