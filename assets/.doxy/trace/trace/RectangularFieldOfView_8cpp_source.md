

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

using EciRadiusVec = astro::RadiusVector<astro::frames::earth::icrf>;

RectangularFieldOfView::RectangularFieldOfView(const Angle& halfCrossTrack, const Angle& halfAlongTrack)
{
    static const Angle RIGHT_ANGLE = std::numbers::pi / 2.0 * astrea::detail::angle_unit;
    if (halfCrossTrack <= Angle::zero() || halfAlongTrack <= Angle::zero() || halfCrossTrack >= RIGHT_ANGLE ||
        halfAlongTrack >= RIGHT_ANGLE) {
        throw std::invalid_argument("Rectangular field of view half-angles must be between 0 and 90 degrees.");
    }
    _tanHalfCrossTrack = tan(halfCrossTrack);
    _tanHalfAlongTrack = tan(halfAlongTrack);
    _maxHalfAngle      = atan(sqrt(_tanHalfCrossTrack * _tanHalfCrossTrack + _tanHalfAlongTrack * _tanHalfAlongTrack));
}

bool RectangularFieldOfView::contains(const EciRadiusVec&, const EciRadiusVec&) const
{
    throw std::logic_error("RectangularFieldOfView requires the sensor's along-track axis to check containment.");
}

bool RectangularFieldOfView::contains(const EciRadiusVec& boresight, const EciRadiusVec& target, const EciRadiusVec& alongTrack) const
{
    // Orthonormal sensor axes: the along-track axis is the along-track input made perpendicular to the boresight
    const auto boresightDir = boresight.direction();
    const auto crossDir     = boresightDir.cross(alongTrack).direction();
    const auto alongDir     = crossDir.cross(boresightDir).direction();

    const Distance depth = target.dot(boresightDir);
    if (depth <= Distance::zero()) { return false; }

    return abs(target.dot(alongDir)) <= _tanHalfAlongTrack * depth && abs(target.dot(crossDir)) <= _tanHalfCrossTrack * depth;
}

} // namespace trace
} // namespace astrea
```


