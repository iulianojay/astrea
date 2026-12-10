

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
#include <utility>

#include <mp-units/framework.h>

#include <trace/risesets/AccessArray.hpp>

using mp_units::one;

namespace astrea {
namespace trace {

namespace {

Stats<double> time_weighted_stats(const std::vector<Time>& timeAtFolds, const Time& total)
{
    Stats<double> stats;
    if (total <= Time::zero()) { return stats; }

    std::size_t minFolds = timeAtFolds.size();
    std::size_t maxFolds = 0;
    Time weightedSum     = Time::zero();
    for (std::size_t folds = 0; folds < timeAtFolds.size(); ++folds) {
        if (timeAtFolds[folds] <= Time::zero()) { continue; }
        minFolds = std::min(minFolds, folds);
        maxFolds = folds;
        weightedSum += static_cast<double>(folds) * timeAtFolds[folds];
    }
    stats.min = static_cast<double>(minFolds);
    stats.max = static_cast<double>(maxFolds);
    stats.avg = (weightedSum / total).numerical_value_in(one);

    // Nearest rank weighted by time: the fewest folds held for at least the given fraction of the time
    for (const auto& pct : DEFAULT_PERCENTILES) {
        const Time rank   = pct.numerical_value_in(one) / 100.0 * total;
        Time cumulative   = Time::zero();
        std::size_t folds = minFolds;
        for (; folds < maxFolds; ++folds) {
            cumulative += timeAtFolds[folds];
            if (cumulative >= rank) { break; }
        }
        stats.percentiles.push_back(static_cast<double>(folds));
    }
    return stats;
}

} // namespace

FoldsOfCoverage::FoldsOfCoverage(const AccessArray& access, const Time& end)
{
    // Every rise adds a fold and every set removes one, so sweeping the events in time order gives the folds exactly.
    // Events are grouped by receiver in one pass over the access array.
    gtl::flat_hash_map<std::size_t, std::vector<std::pair<Time, int>>> events;
    for (const auto& [idPair, risesets] : access) {
        if (risesets.size() == 0) { continue; }
        auto& receiverEvents = events[idPair.receiver];
        for (std::size_t ii = 0; ii + 1 < risesets.size(); ii += 2) {
            const Time rise = std::clamp(risesets[ii], Time::zero(), end);
            const Time set  = std::clamp(risesets[ii + 1], Time::zero(), end);
            if (rise >= set) { continue; }
            receiverEvents.emplace_back(rise, 1);
            receiverEvents.emplace_back(set, -1);
        }
    }

    for (auto& [id, receiverEvents] : events) {
        std::sort(receiverEvents.begin(), receiverEvents.end());

        auto& timeAtFolds = _timeAtFolds[id];
        timeAtFolds.assign(1, Time::zero());
        std::size_t folds = 0;
        Time previous     = Time::zero();
        for (const auto& [time, change] : receiverEvents) {
            timeAtFolds[folds] += time - previous;
            previous = time;
            folds    = change > 0 ? folds + 1 : folds - 1;
            if (folds >= timeAtFolds.size()) { timeAtFolds.resize(folds + 1, Time::zero()); }
        }
        timeAtFolds[folds] += end - previous;

        _stats[id] = time_weighted_stats(timeAtFolds, end);
    }
}

} // namespace trace
} // namespace astrea
```


