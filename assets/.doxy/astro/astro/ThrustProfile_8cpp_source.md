

# File ThrustProfile.cpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**platforms**](dir_2552b27872b33d254ad75ac21654b66a.md) **>** [**vehicles**](dir_6209fec1d31cfd277683fcd634983a45.md) **>** [**ThrustProfile.cpp**](ThrustProfile_8cpp.md)

[Go to the documentation of this file](ThrustProfile_8cpp.md)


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

#include <astro/platforms/vehicles/ThrustProfile.hpp>

#include <algorithm>
#include <stdexcept>
#include <utility>

#include <mp-units/math.h>
#include <mp-units/systems/si.h>

namespace astrea {
namespace astro {

using mp_units::one;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::s;

namespace {

// Directions whose length differs from one by more than this are rejected
const Unitless UNIT_DIRECTION_TOLERANCE = 1.0e-9 * one;

} // namespace

ThrustProfile::ThrustProfile(std::vector<ThrustInterval> intervals) :
    _intervals(std::move(intervals))
{
    // Sort first so the overlap check only needs to compare each interval with its predecessor
    std::sort(_intervals.begin(), _intervals.end(), [](const ThrustInterval& lhs, const ThrustInterval& rhs) {
        return lhs.start - rhs.start < Time::zero();
    });

    for (std::size_t ii = 0; ii < _intervals.size(); ++ii) {
        const ThrustInterval& interval = _intervals[ii];
        if (interval.end - interval.start < Time::zero()) {
            throw std::invalid_argument("Thrust interval ends before it starts.");
        }
        if (interval.acceleration < Acceleration::zero()) {
            throw std::invalid_argument("Thrust acceleration must not be negative.");
        }
        if (mp_units::abs(interval.direction.norm() - 1.0 * one) > UNIT_DIRECTION_TOLERANCE) {
            throw std::invalid_argument("Thrust direction must be a unit vector.");
        }
        // Touching intervals (start == previous end) are allowed
        if (ii > 0 && interval.start - _intervals[ii - 1].end < Time::zero()) {
            throw std::invalid_argument("Thrust intervals overlap.");
        }
    }
}

std::optional<ThrustInterval> ThrustProfile::find_interval_at_epoch(const Date& epoch) const
{
    // Intervals are sorted, so the first match is the earliest one at a shared edge
    for (const auto& interval : _intervals) {
        if (epoch - interval.start >= Time::zero() && interval.end - epoch >= Time::zero()) { return interval; }
    }
    return std::nullopt;
}

AccelerationVector<frames::dynamic::ric> ThrustProfile::get_acceleration_at_epoch(const Date& epoch) const
{
    const auto interval = find_interval_at_epoch(epoch);
    if (!interval) { return {}; }
    return interval->direction * interval->acceleration;
}

Velocity ThrustProfile::get_total_delta_v() const
{
    Velocity total = 0.0 * km / s;
    for (const auto& interval : _intervals) {
        total += interval.acceleration * (interval.end - interval.start);
    }
    return total;
}

} // namespace astro
} // namespace astrea
```


