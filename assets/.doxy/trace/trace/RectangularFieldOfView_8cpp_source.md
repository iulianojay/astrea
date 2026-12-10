

# File RectangularFieldOfView.cpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**trace**](dir_e30098dbada9bbfb44888190c04e2af0.md) **>** [**trace**](dir_f04035ba8afac2675c737f654641e7b5.md) **>** [**platforms**](dir_4dbda61db413396ce1d3b920f98dbf93.md) **>** [**sensors**](dir_4c34a36d272c54a3547c6d2c18e9dea2.md) **>** [**fov**](dir_303a66b90134ad3dff734d202c421315.md) **>** [**RectangularFieldOfView.cpp**](RectangularFieldOfView_8cpp.md)

[Go to the documentation of this file](RectangularFieldOfView_8cpp.md)


```C++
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
```


