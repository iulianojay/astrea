

# File MeanElementHistory.cpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**MeanElementHistory.cpp**](MeanElementHistory_8cpp.md)

[Go to the documentation of this file](MeanElementHistory_8cpp.md)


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

#include <astro/state/MeanElementHistory.hpp>

#include <algorithm>
#include <stdexcept>

namespace astrea {
namespace astro {

const MeanElementSet& MeanElementHistory::get_first() const
{
    if (_sets.empty()) { throw std::out_of_range("The mean element history is empty."); }
    return _sets.front();
}

const MeanElementSet& MeanElementHistory::get_last() const
{
    if (_sets.empty()) { throw std::out_of_range("The mean element history is empty."); }
    return _sets.back();
}

MeanElementSet MeanElementHistory::get_set_at(const Date& epoch) const
{
    if (_sets.empty() || epoch < _sets.front().get_epoch() || epoch > _sets.back().get_epoch()) {
        throw std::out_of_range("The epoch is outside the mean element history.");
    }
    const auto upper = std::lower_bound(_sets.begin(), _sets.end(), epoch, [](const MeanElementSet& set, const Date& date) {
        return set.get_epoch() < date;
    });
    if (upper == _sets.begin() || upper->get_epoch() == epoch) { return MeanElementSet(upper->get_elements(), epoch); }

    const MeanElementSet& lower = *(upper - 1);
    const Unitless fraction     = (epoch - lower.get_epoch()) / (upper->get_epoch() - lower.get_epoch());
    return MeanElementSet(lower.get_elements() + (upper->get_elements() - lower.get_elements()) * fraction, epoch);
}

} // namespace astro
} // namespace astrea
```


