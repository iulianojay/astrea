/*
 * The GNU Lesser General Public License (LGPL)
 *
 * Copyright (c) 2025-2026 Jay Iuliano
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 */

#include <trace/platforms/sensors/fov/RectangularFieldOfView.hpp>

#include <numbers>
#include <stdexcept>

#include <mp-units/math.h>
#include <mp-units/systems/si/math.h>

#include <astro/frames/definitions.hpp>
#include <astro/frames/framework/CartesianVector.hpp>

namespace astrea {
namespace trace {

using namespace mp_units;
using namespace mp_units::si;

RectangularFieldOfView::RectangularFieldOfView(const Angle& halfCrossTrack, const Angle& halfAlongTrack) :
    _halfCrossTrack(halfCrossTrack),
    _halfAlongTrack(halfAlongTrack)
{
    static const Angle RIGHT_ANGLE = std::numbers::pi / 2.0 * astrea::detail::angle_unit;
    if (halfCrossTrack <= Angle::zero() || halfAlongTrack <= Angle::zero() || halfCrossTrack >= RIGHT_ANGLE ||
        halfAlongTrack >= RIGHT_ANGLE) {
        throw std::invalid_argument("Rectangular field of view half-angles must be between 0 and 90 degrees.");
    }
    const Unitless tanHalfCrossTrack = tan(halfCrossTrack);
    const Unitless tanHalfAlongTrack = tan(halfAlongTrack);
    _maxHalfAngle = atan(sqrt(tanHalfCrossTrack * tanHalfCrossTrack + tanHalfAlongTrack * tanHalfAlongTrack));
}

Angle RectangularFieldOfView::sensor_frame_margin(const SensorFrameDirection& direction, const bool isOriented) const
{
    if (!isOriented) {
        throw std::logic_error("RectangularFieldOfView requires an along-track axis that is not parallel to the boresight to check containment.");
    }

    // atan2 keeps the angles continuous behind the sensor, where they exceed 90 degrees and so any half-angle
    const Angle alongAngle = atan2(direction.alongTrack, direction.boresight);
    const Angle crossAngle = atan2(direction.crossTrack, direction.boresight);
    return std::min(_halfAlongTrack - abs(alongAngle), _halfCrossTrack - abs(crossAngle));
}

} // namespace trace
} // namespace astrea
