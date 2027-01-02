

# File MeanElementSet.cpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**MeanElementSet.cpp**](MeanElementSet_8cpp.md)

[Go to the documentation of this file](MeanElementSet_8cpp.md)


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

#include <astro/state/MeanElementSet.hpp>

#include <ostream>

namespace astrea {
namespace astro {

MeanElementSet::MeanElementSet(const AveragedElements& elements, const Date& epoch) :
    _elements(elements),
    _epoch(epoch)
{
}

MeanElementSet MeanElementSet::operator+(const MeanElementSet& other) const
{
    return MeanElementSet(_elements + other._elements, _epoch);
}

MeanElementSet& MeanElementSet::operator+=(const MeanElementSet& other)
{
    _elements += other._elements;
    return *this;
}

MeanElementSet MeanElementSet::operator*(const Unitless& scalar) const
{
    return MeanElementSet(_elements * scalar, _epoch);
}

MeanElementSetPartial MeanElementSet::operator/(const Time& time) const
{
    return MeanElementSetPartial(
        _elements.get_semimajor() / time,
        _elements.get_h() / time,
        _elements.get_k() / time,
        _elements.get_p() / time,
        _elements.get_q() / time,
        _elements.get_mean_longitude() / time
    );
}

MeanElementSetPartial::MeanElementSetPartial(
    const Velocity& semimajorRate,
    const UnitlessPerTime& hRate,
    const UnitlessPerTime& kRate,
    const UnitlessPerTime& pRate,
    const UnitlessPerTime& qRate,
    const AngularVelocity& meanLongitudeRate
) :
    _semimajorRate(semimajorRate),
    _hRate(hRate),
    _kRate(kRate),
    _pRate(pRate),
    _qRate(qRate),
    _meanLongitudeRate(meanLongitudeRate)
{
}

MeanElementSetPartial MeanElementSetPartial::operator+(const MeanElementSetPartial& other) const
{
    return MeanElementSetPartial(
        _semimajorRate + other._semimajorRate,
        _hRate + other._hRate,
        _kRate + other._kRate,
        _pRate + other._pRate,
        _qRate + other._qRate,
        _meanLongitudeRate + other._meanLongitudeRate
    );
}

MeanElementSetPartial MeanElementSetPartial::operator*(const Unitless& scalar) const
{
    return MeanElementSetPartial(_semimajorRate * scalar, _hRate * scalar, _kRate * scalar, _pRate * scalar, _qRate * scalar, _meanLongitudeRate * scalar);
}

MeanElementSet MeanElementSetPartial::operator*(const Time& time) const
{
    return MeanElementSet(
        AveragedElements(_semimajorRate * time, _hRate * time, _kRate * time, _pRate * time, _qRate * time, _meanLongitudeRate * time),
        Date()
    );
}

std::ostream& operator<<(std::ostream& os, const MeanElementSet& set)
{
    os << set._epoch << ": " << set._elements;
    return os;
}

} // namespace astro
} // namespace astrea
```


