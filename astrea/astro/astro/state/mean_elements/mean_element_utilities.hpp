/**
 * @file mean_element_utilities.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Utilities for working with mean element theories
 * @date 2026-12-01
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

#include <astro/types/enums.hpp>

namespace astrea {
namespace astro {

/**
 * @brief Whether astrea implements osculating <-> mean element conversions for a mean element theory.
 *
 * @param theory The mean element theory.
 * @return True if osculating <-> mean conversions are available for the theory.
 */
inline constexpr bool has_osculating_conversion(const MeanElementTheory theory)
{
    return theory == MeanElementTheory::BROUWER;
}

/**
 * @brief Whether the mean motion of a mean element theory is defined, i.e. a relation between the mean semimajor axis and
 * the secular rate of the mean anomaly is available.
 *
 * The relation is the first-order J2 relation shared by the Brouwer and Kozai theories, and used by SGP4 for its
 * "Kozai" mean motion.
 *
 * @param theory The mean element theory.
 * @return True if the mean motion is defined for the theory.
 */
inline constexpr bool has_mean_motion_convention(const MeanElementTheory theory)
{
    return theory == MeanElementTheory::BROUWER || theory == MeanElementTheory::KOZAI || theory == MeanElementTheory::SGP4;
}

/**
 * @brief Whether astrea implements the secular rates of the mean elements for a mean element theory.
 *
 * @param theory The mean element theory.
 * @return True if secular rates are available for the theory.
 */
inline constexpr bool has_secular_rates(const MeanElementTheory theory)
{
    return theory == MeanElementTheory::BROUWER || theory == MeanElementTheory::KOZAI;
}

/**
 * @brief Human-readable name of a mean element theory.
 *
 * @param theory The mean element theory.
 * @return The name of the theory.
 */
inline constexpr const char* mean_theory_to_string(const MeanElementTheory theory)
{
    switch (theory) {
        case MeanElementTheory::BROUWER: return "Brouwer";
        case MeanElementTheory::KOZAI: return "Kozai";
        case MeanElementTheory::SGP4: return "SGP4";
        case MeanElementTheory::DSST: return "DSST";
    }
    return "Unknown";
}

} // namespace astro
} // namespace astrea
