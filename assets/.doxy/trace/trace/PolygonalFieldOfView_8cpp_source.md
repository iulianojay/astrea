

# File PolygonalFieldOfView.cpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**trace**](dir_e30098dbada9bbfb44888190c04e2af0.md) **>** [**trace**](dir_f04035ba8afac2675c737f654641e7b5.md) **>** [**platforms**](dir_4dbda61db413396ce1d3b920f98dbf93.md) **>** [**sensors**](dir_4c34a36d272c54a3547c6d2c18e9dea2.md) **>** [**fov**](dir_303a66b90134ad3dff734d202c421315.md) **>** [**PolygonalFieldOfView.cpp**](PolygonalFieldOfView_8cpp.md)

[Go to the documentation of this file](PolygonalFieldOfView_8cpp.md)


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

#include <trace/platforms/sensors/fov/PolygonalFieldOfView.hpp>

#include <algorithm>
#include <cmath>
#include <iterator>
#include <stdexcept>

#include <mp-units/math.h>
#include <mp-units/systems/si/math.h>

#include <astro/frames/definitions.hpp>
#include <astro/frames/framework/CartesianVector.hpp>

namespace astrea {
namespace trace {

using namespace mp_units;
using namespace mp_units::si;

using mp_units::si::unit_symbols::rad;

PolygonalFieldOfView::PolygonalFieldOfView(const Angle& halfConeAngle, const int& nPoints)
{
    static const Angle TWO_PI = 2.0 * std::numbers::pi * rad;
    for (Angle theta = 0.0 * astrea::detail::angle_unit; theta < TWO_PI; theta += (TWO_PI / nPoints)) {
        _points[theta] = halfConeAngle;
    }
    find_min_and_max_angles();
    sort_vertices();
}

PolygonalFieldOfView::PolygonalFieldOfView(const Angle& halfConeWidth, const Angle& halfConeHeight, const int& nPoints)
{

    throw std::logic_error("This function has not been properly updated and is not currently functional.");

    /*
    const Angle sinw = sin(halfConeWidth);
    const Angle sinh = sin(halfConeHeight);

    for (Angle theta = 0.0; theta < TWO_PI; theta += (TWO_PI/nPoints)) {
        points[theta] = 0.0;
    }
    find_min_and_max_angles();
    */
}

void PolygonalFieldOfView::find_min_and_max_angles()
{
    static const auto comparitor = [](const auto& a, const auto& b) { return a.second < b.second; };

    // Just use off-boresight angle as min/max. This assume the boresight is the centroid of the polygon
    const auto [minIt, maxIt] = std::minmax_element(_points.begin(), _points.end(), comparitor);

    _minHalfAngle = minIt->second;
    _maxHalfAngle = maxIt->second;
}


void PolygonalFieldOfView::sort_vertices()
{
    static const Angle TWO_PI = 2.0 * std::numbers::pi * rad;
    _vertices.clear();
    _vertices.reserve(_points.size());
    for (const auto& [azimuth, halfAngle] : _points) {
        Angle wrapped = azimuth;
        while (wrapped < Angle::zero()) {
            wrapped += TWO_PI;
        }
        while (wrapped >= TWO_PI) {
            wrapped -= TWO_PI;
        }
        _vertices.emplace_back(wrapped, halfAngle);
    }
    std::sort(_vertices.begin(), _vertices.end());
}

Angle PolygonalFieldOfView::boundary_angle(const Angle& azimuth) const
{
    static const Angle TWO_PI = 2.0 * std::numbers::pi * rad;
    if (_vertices.size() == 1) { return _vertices.front().second; }

    // Neighbouring vertices either side of the azimuth, wrapping around 2 pi
    const auto upper = std::upper_bound(_vertices.begin(), _vertices.end(), azimuth, [](const Angle& az, const auto& vertex) {
        return az < vertex.first;
    });
    const auto& next     = upper == _vertices.end() ? _vertices.front() : *upper;
    const auto& previous = upper == _vertices.begin() ? _vertices.back() : *std::prev(upper);

    Angle span = next.first - previous.first;
    if (span <= Angle::zero()) { span += TWO_PI; }
    Angle offset = azimuth - previous.first;
    if (offset < Angle::zero()) { offset += TWO_PI; }
    return previous.second + (offset / span) * (next.second - previous.second);
}

Angle PolygonalFieldOfView::sensor_frame_margin(const SensorFrameDirection& direction, const bool) const
{
    static const Angle TWO_PI = 2.0 * std::numbers::pi * rad;
    const Unitless lateral = sqrt(direction.alongTrack * direction.alongTrack + direction.crossTrack * direction.crossTrack);
    const Angle offBoresight = atan2(lateral, direction.boresight);

    Angle azimuth = atan2(direction.crossTrack, direction.alongTrack);
    if (azimuth < Angle::zero()) { azimuth += TWO_PI; }
    return boundary_angle(azimuth) - offBoresight;
}

} // namespace trace
} // namespace astrea
```


