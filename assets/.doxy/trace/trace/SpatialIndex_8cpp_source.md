

# File SpatialIndex.cpp

[**File List**](files.md) **>** [**analysis**](dir_46c4498db40ce3dbd9ced60b5dc27dd1.md) **>** [**SpatialIndex.cpp**](SpatialIndex_8cpp.md)

[Go to the documentation of this file](SpatialIndex_8cpp.md)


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
#include <trace/analysis/SpatialIndex.hpp>

#include <algorithm>
#include <mp-units/math.h>
#include <mp-units/systems/si/math.h>

#include <astro/frames/framework/CartesianVector.hpp>
#include <astro/state/angular_elements.hpp>

#include <trace/platforms/ground/GroundPoint.hpp>


using namespace mp_units;
using namespace mp_units::si;
using mp_units::si::unit_symbols::deg;

namespace astrea {
namespace trace {

SpatialIndex::SpatialIndex(const Angle& binSize) :
    _binSize(binSize)
{
    // Calculate nber of bins
    _nLatBins = static_cast<std::size_t>(ceil<one>(Angle(180.0 * deg) / binSize));
    _nLonBins = static_cast<std::size_t>(ceil<one>(Angle(360.0 * deg) / binSize));

    // Create bins
    _bins.resize(_nLatBins * _nLonBins);

    for (std::size_t iLat = 0; iLat < _nLatBins; ++iLat) {
        for (std::size_t iLon = 0; iLon < _nLonBins; ++iLon) {
            const std::size_t binIdx = iLat * _nLonBins + iLon;

            _bins[binIdx].latMin = -90.0 * deg + iLat * binSize;
            _bins[binIdx].latMax = _bins[binIdx].latMin + binSize;
            _bins[binIdx].lonMin = -180.0 * deg + iLon * binSize;
            _bins[binIdx].lonMax = _bins[binIdx].lonMin + binSize;
        }
    }
}

SpatialIndex::SpatialIndex(const GroundPointRefVec& groundPoints, const Angle& binSize) :
    SpatialIndex(binSize)
{
    for (std::size_t i = 0; i < groundPoints.size(); ++i) {
        const auto position = groundPoints[i]->get_position();
        const Angle latitude = asin(position.get_z() / position.norm());
        const Angle longitude = atan2(position.get_y(), position.get_x());
        add_ground_point(i, latitude, longitude);
    }
}

void SpatialIndex::add_ground_point(std::size_t groundPointIdx, const Angle& lat, const Angle& lon)
{
    const std::size_t binIdx = get_bin_index(lat, lon);
    _bins[binIdx].groundPointIndices.push_back(groundPointIdx);
}

std::unordered_set<std::size_t> SpatialIndex::get_nearby_ground_points(const Angle& lat, const Angle& lon, const Angle& radius) const
{
    std::vector<std::size_t> nearby;
    get_nearby_ground_points(lat, lon, radius, nearby);
    return std::unordered_set<std::size_t>(nearby.begin(), nearby.end());
}

void SpatialIndex::get_nearby_ground_points(const Angle& lat, const Angle& lon, const Angle& radius, std::vector<std::size_t>& out) const
{
    // Determine which bins to check based on radius
    const std::size_t centerLatBin = get_lat_bin_index(lat);
    const std::size_t centerLonBin = get_lon_bin_index(lon);

    const Angle rightAngle = 90.0 * deg;
    const std::size_t latBinRadius = static_cast<std::size_t>(ceil<one>(radius / _binSize)) + 1;
    // A spherical cap spans more longitude at high latitudes; if it reaches a pole,
    // every longitude is potentially nearby.
    const Angle lonRadius = radius >= rightAngle || abs(lat) + radius >= rightAngle ?
                                Angle(180.0 * deg) :
                                asin(sin(radius) / cos(lat));
    const std::size_t lonBinRadius = static_cast<std::size_t>(ceil<one>(lonRadius / _binSize)) + 1;

    const auto append_bin = [&](const std::size_t iLat, const std::size_t iLon) {
        const auto& indices = _bins[iLat * _nLonBins + iLon].groundPointIndices;
        out.insert(out.end(), indices.begin(), indices.end());
    };

    const std::size_t firstLat = centerLatBin > latBinRadius ? centerLatBin - latBinRadius : 0;
    const std::size_t lastLat  = std::min(centerLatBin + latBinRadius, _nLatBins - 1);
    // Walk only the longitude bins within lonBinRadius of the centre (wrapping), instead of testing every bin.
    const bool allLongitudes = 2 * lonBinRadius + 1 >= _nLonBins;
    for (std::size_t iLat = firstLat; iLat <= lastLat; ++iLat) {
        if (allLongitudes) {
            for (std::size_t iLon = 0; iLon < _nLonBins; ++iLon) { append_bin(iLat, iLon); }
        }
        else {
            for (std::size_t offset = 0; offset <= 2 * lonBinRadius; ++offset) {
                append_bin(iLat, (centerLonBin + _nLonBins - lonBinRadius + offset) % _nLonBins);
            }
        }
    }
}

std::vector<std::size_t> SpatialIndex::get_all_ground_points() const
{
    std::unordered_set<std::size_t> uniquePoints;
    for (const auto& bin : _bins) {
        for (const auto& idx : bin.groundPointIndices) {
            uniquePoints.insert(idx);
        }
    }
    return std::vector<std::size_t>(uniquePoints.begin(), uniquePoints.end());
}

void SpatialIndex::clear()
{
    for (auto& bin : _bins) {
        bin.groundPointIndices.clear();
    }
}

std::size_t SpatialIndex::get_lat_bin_index(const Angle& lat) const
{
    std::size_t idx = static_cast<std::size_t>((Angle(lat + 90.0 * deg) / _binSize).numerical_value_in(one));
    return std::min(idx, _nLatBins - 1);
}

std::size_t SpatialIndex::get_lon_bin_index(const Angle& lon) const
{
    std::size_t idx = static_cast<std::size_t>((Angle(lon + 180.0 * deg) / _binSize).numerical_value_in(one));
    return std::min(idx, _nLonBins - 1);
}

std::size_t SpatialIndex::get_bin_index(const Angle& lat, const Angle& lon) const
{
    return get_lat_bin_index(lat) * _nLonBins + get_lon_bin_index(lon);
}

} // namespace trace
} // namespace astrea
```


