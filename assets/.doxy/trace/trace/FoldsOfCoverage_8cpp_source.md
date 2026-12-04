

# File FoldsOfCoverage.cpp

[**File List**](files.md) **>** [**analysis**](dir_46c4498db40ce3dbd9ced60b5dc27dd1.md) **>** [**stats**](dir_d68b2e53ed12ccd9980273f79a385518.md) **>** [**FoldsOfCoverage.cpp**](FoldsOfCoverage_8cpp.md)

[Go to the documentation of this file](FoldsOfCoverage_8cpp.md)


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

#include <trace/analysis/stats/FoldsOfCoverage.hpp>

#include <algorithm>
#include <cmath>

#include <trace/risesets/AccessArray.hpp>

using mp_units::one;

namespace astrea {
namespace trace {

FoldsOfCoverage::FoldsOfCoverage(const AccessArray& access, const Time& resolution, const Time& end)
{
    // get all receiver ids
    gtl::flat_hash_set<std::size_t> ids;
    for (const auto& [idPair, risesets] : access) {
        if (risesets.size() == 0) { continue; }
        ids.insert(idPair.receiver);
    }

    // Count folds at the midpoint of each time step rather than at its edges. Access windows start and end on the
    // analysis time grid, and rise/set times are open at the rise, so a window lasting one step contains no edge sample
    // once rounding nudges the grids apart, and short accesses would be lost. A midpoint sits half a step inside any
    // window that spans its step, so each window contributes exactly one sample per step it covers.
    const double steps        = std::max((end / resolution).numerical_value_in(one), 0.0);
    const double wholeSteps   = std::round(steps);
    const std::size_t nSteps  = std::max<std::size_t>(
        1, static_cast<std::size_t>(std::abs(steps - wholeSteps) < 1.0e-9 ? wholeSteps : std::ceil(steps))
    );
    std::vector<Time> sampleTimes(nSteps);
    for (std::size_t iStep = 0; iStep < nSteps; ++iStep) {
        const Time stepStart = static_cast<double>(iStep) * resolution;
        const Time stepEnd   = std::min(stepStart + resolution, std::max(end, stepStart));
        sampleTimes[iStep]   = 0.5 * (stepStart + stepEnd);
    }

    for (const auto& id : ids) {
        // collect all risesets for this receiver
        std::vector<RiseSetArray> allRisesets;
        for (const auto& [idPair, risesets] : access) {
            if (risesets.size() == 0) { continue; }
            if (idPair.receiver == id) { allRisesets.push_back(risesets); }
        }

        // loop over time
        _folds[id] = std::vector<double>(nSteps, 0);
        for (std::size_t iStep = 0; iStep < nSteps; ++iStep) {
            // check every riseset if it has access at this time
            for (const auto& riseset : allRisesets) {
                if (riseset.has_access(sampleTimes[iStep])) { ++_folds[id][iStep]; }
            }
        }
    }

    // Get stats
    for (const auto& [id, foldsVector] : _folds) {
        _stats[id] = Stats<double>(foldsVector);
    }
}

} // namespace trace
} // namespace astrea
```


