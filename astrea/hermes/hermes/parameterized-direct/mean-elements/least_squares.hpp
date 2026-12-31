/**
 * @file least_squares.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief A small dense, bounded, regularised least-squares step for the targeter's correction iterations
 * @date 2026-12-31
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

#include <units/units.hpp>

namespace astrea {
namespace hermes {
namespace mean_elements {

/**
 * @brief One linearised correction step: tolerance-scaled goal residuals linearised in unitless decisions
 *
 * Every quantity is dimensionless: the decisions are channel duties and each residual is a goal's error divided by its
 * tolerance, which is what lets residuals of different physical units be combined.
 */
struct LinearisedStep {
    std::vector<std::vector<Unitless>> jacobian; //!< d(residual) / d(decision), one row per residual
    std::vector<Unitless> residuals;             //!< The residuals at the current decisions
    std::vector<Unitless> current;               //!< The current decisions
    std::vector<Unitless> lower;                 //!< Lower bound of each decision
    std::vector<Unitless> upper;                 //!< Upper bound of each decision
    std::vector<Unitless> costWeights;           //!< Weight of each decision's squared size (the fuel proxy)
    Unitless damping = Unitless::zero();         //!< Levenberg-Marquardt damping on the change of the decisions
};

/**
 * @brief Solve one bounded, regularised Gauss-Newton step
 *
 * Minimises 1/2 sum(w_j d_j^2) + 1/2 |r + J (d - d0)|^2 + 1/2 damping |d - d0|^2 subject to lower <= d <= upper. The
 * normal equations are solved by Gaussian elimination with partial pivoting; decisions that leave their bounds are
 * fixed there and the remaining ones re-solved until none do (an active set without release, which is enough for the
 * small, well-scaled problems of the targeter).
 *
 * @param step The linearised step
 * @return std::vector<Unitless> The new decisions
 * @throws std::invalid_argument If the sizes are inconsistent
 * @throws std::runtime_error If the normal equations are singular
 */
std::vector<Unitless> solve_bounded_step(const LinearisedStep& step);

} // namespace mean_elements
} // namespace hermes
} // namespace astrea
