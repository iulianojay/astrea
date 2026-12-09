/**
 * @file FoldsOfCoverage.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Contains the FoldsOfCoverage class.
 * @date 2025-08-03
 *
 * @copyright Copyright (c) 2025-2026 Jay Iuliano
 *
 * The GNU Lesser General Public License (LGPL)
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 *
 */
#pragma once

#include <vector>

#include <gtl/phmap.hpp>

#include <units/units.hpp>

#include <trace/analysis/stats/Stats.hpp>
#include <trace/trace.fwd.hpp>

namespace astrea {
namespace trace {

/**
 * @brief The FoldsOfCoverage class represents the folds of coverage (simultaneous accesses) for each receiver ID over time.
 *
 * The number of senders with access to a receiver changes only at the rises and sets of its access windows, so the folds
 * are computed exactly from those events rather than sampled. For each receiver, the class keeps the total time spent at
 * each number of folds, and statistics over time: the minimum and maximum number of folds held for any length of time,
 * the time-averaged number of folds, and nearest-rank percentiles weighted by time.
 */
class FoldsOfCoverage {
  public:
    /**
     * @brief Default constructor for FoldsOfCoverage.
     */
    FoldsOfCoverage() = default;

    /**
     * @brief Constructs a FoldsOfCoverage object from an AccessArray.
     *
     * @param access The AccessArray containing the rise sets for each sender-receiver pair.
     * @param end The end of the analysis window, which starts at 0. Windows are clipped to it.
     */
    FoldsOfCoverage(const AccessArray& access, const Time& end);

    /**
     * @brief Iterator type for the FoldsOfCoverage. Each element maps a receiver ID to the time it spends at each
     * number of folds, indexed by the number of folds.
     */
    using iterator = gtl::flat_hash_map<std::size_t, std::vector<Time>>::iterator;

    /**
     * @brief Constant iterator type for the FoldsOfCoverage.
     */
    using const_iterator = gtl::flat_hash_map<std::size_t, std::vector<Time>>::const_iterator;

    /**
     * @brief Returns an iterator to the beginning of the FoldsOfCoverage.
     *
     * @return iterator An iterator to the beginning of the FoldsOfCoverage.
     */
    iterator begin() { return _timeAtFolds.begin(); }

    /**
     * @brief Returns an iterator to the end of the FoldsOfCoverage.
     *
     * @return iterator An iterator to the end of the FoldsOfCoverage.
     */
    iterator end() { return _timeAtFolds.end(); }

    /**
     * @brief Returns a constant iterator to the beginning of the FoldsOfCoverage.
     *
     * @return const_iterator A constant iterator to the beginning of the FoldsOfCoverage.
     */
    const_iterator begin() const { return _timeAtFolds.begin(); }

    /**
     * @brief Returns a constant iterator to the end of the FoldsOfCoverage.
     *
     * @return const_iterator A constant iterator to the end of the FoldsOfCoverage.
     */
    const_iterator end() const { return _timeAtFolds.end(); }

    /**
     * @brief Returns a constant iterator to the beginning of the FoldsOfCoverage.
     *
     * @return const_iterator A constant iterator to the beginning of the FoldsOfCoverage.
     */
    const_iterator cbegin() const { return _timeAtFolds.cbegin(); }

    /**
     * @brief Returns a constant iterator to the end of the FoldsOfCoverage.
     *
     * @return const_iterator A constant iterator to the end of the FoldsOfCoverage.
     */
    const_iterator cend() const { return _timeAtFolds.cend(); }

    /**
     * @brief Returns the statistics for a given ID.
     *
     * @param id The ID to get the statistics for.
     * @return Stats<std::size_t> The statistics for the given ID.
     */
    const Stats<double>& get_stats(const std::size_t& id) const { return _stats.at(id); }

  private:
    gtl::flat_hash_map<std::size_t, std::vector<Time>> _timeAtFolds; //!< Map of receiver ID to the time spent at each number of folds.
    gtl::flat_hash_map<std::size_t, Stats<double>> _stats; //!< Map of receiver ID to statistics for the folds of coverage.
};

} // namespace trace
} // namespace astrea