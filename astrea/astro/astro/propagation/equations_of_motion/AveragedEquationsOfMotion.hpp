/**
 * @file AveragedEquationsOfMotion.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Orbit-averaged (secular and long-period) equations of motion for mean elements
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

#include <memory>

#include <astro/astro.fwd.hpp>
#include <astro/state/MeanElementSet.hpp>

namespace astrea {
namespace astro {

/**
 * @brief The rates of a mean element set: the motion averaged over one orbit
 *
 * Short-periodic motion within an orbit is averaged out, so the rates vary slowly and the elements can be integrated
 * with steps of hours to days (MeanElementIntegrator).
 */
class AveragedEquationsOfMotion {
  public:
    /**
     * @brief Destroy the AveragedEquationsOfMotion
     */
    virtual ~AveragedEquationsOfMotion() = default;

    /**
     * @brief Compute the averaged rates of a mean element set
     *
     * @param set The mean elements and their epoch
     * @param vehicle The vehicle (its mass, drag and radiation properties, and any thrust it commands)
     * @return MeanElementSetPartial The averaged rates
     */
    virtual MeanElementSetPartial compute_rates(const MeanElementSet& set, const Vehicle& vehicle) const = 0;

    /**
     * @brief Create a deep copy
     *
     * @return std::unique_ptr<AveragedEquationsOfMotion> The copy
     */
    virtual std::unique_ptr<AveragedEquationsOfMotion> clone() const = 0;
};

} // namespace astro
} // namespace astrea
