/**
 * @file MeanElementHistory.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief A time-ordered history of mean element sets
 * @date 2026-12-30
 *
 * @copyright Copyright (c) 2026 Jay Iuliano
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

#include <astro/state/MeanElementSet.hpp>
#include <astro/time/Date.hpp>

namespace astrea {
namespace astro {

/**
 * @brief Mean element sets in increasing epoch order, from a MeanElementIntegrator
 */
class MeanElementHistory {
  public:
    /**
     * @brief Get every recorded set
     *
     * @return const std::vector<MeanElementSet>& The sets, in increasing epoch order
     */
    const std::vector<MeanElementSet>& get_sets() const { return _sets; }

    /**
     * @brief Get the first recorded set
     *
     * @return const MeanElementSet& The earliest set
     * @throws std::out_of_range If the history is empty
     */
    const MeanElementSet& get_first() const;

    /**
     * @brief Get the last recorded set
     *
     * @return const MeanElementSet& The latest set
     * @throws std::out_of_range If the history is empty
     */
    const MeanElementSet& get_last() const;

    /**
     * @brief Interpolate the mean elements at an epoch (linearly between neighbouring sets)
     *
     * The mean longitude is unwrapped by integration, so linear interpolation is continuous across orbits.
     *
     * @param epoch The epoch
     * @return MeanElementSet The interpolated set
     * @throws std::out_of_range If the epoch is outside the history
     */
    MeanElementSet get_set_at(const Date& epoch) const;

    /**
     * @brief Add a set after the last one
     *
     * @param set The set
     */
    void append(const MeanElementSet& set) { _sets.push_back(set); }

    /**
     * @brief Add a set before the first one
     *
     * @param set The set
     */
    void prepend(const MeanElementSet& set) { _sets.insert(_sets.begin(), set); }

  private:
    std::vector<MeanElementSet> _sets; //!< The sets, in increasing epoch order
};

} // namespace astro
} // namespace astrea
