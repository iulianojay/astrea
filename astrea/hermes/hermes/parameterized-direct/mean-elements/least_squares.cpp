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

#include <hermes/parameterized-direct/mean-elements/least_squares.hpp>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <utility>

#include <mp-units/math.h>

namespace astrea {
namespace hermes {
namespace mean_elements {

using mp_units::one;

namespace {

/**
 * @brief Solve a dense linear system by Gaussian elimination with partial pivoting
 *
 * @param matrix The square matrix (overwritten)
 * @param rhs The right-hand side (overwritten)
 * @return std::vector<Unitless> The solution
 * @throws std::runtime_error If the matrix is singular
 */
std::vector<Unitless> solve_linear_system(std::vector<std::vector<Unitless>> matrix, std::vector<Unitless> rhs)
{
    const std::size_t size = rhs.size();
    for (std::size_t column = 0; column < size; ++column) {
        std::size_t pivot = column;
        for (std::size_t row = column + 1; row < size; ++row) {
            if (mp_units::abs(matrix[row][column]) > mp_units::abs(matrix[pivot][column])) { pivot = row; }
        }
        if (mp_units::abs(matrix[pivot][column]) < 1.0e-300 * one) {
            throw std::runtime_error("The correction step's normal equations are singular.");
        }
        std::swap(matrix[column], matrix[pivot]);
        std::swap(rhs[column], rhs[pivot]);
        for (std::size_t row = column + 1; row < size; ++row) {
            const Unitless factor = matrix[row][column] / matrix[column][column];
            for (std::size_t entry = column; entry < size; ++entry) {
                matrix[row][entry] -= factor * matrix[column][entry];
            }
            rhs[row] -= factor * rhs[column];
        }
    }
    std::vector<Unitless> solution(size, Unitless::zero());
    for (std::size_t row = size; row-- > 0;) {
        Unitless sum = rhs[row];
        for (std::size_t entry = row + 1; entry < size; ++entry) {
            sum -= matrix[row][entry] * solution[entry];
        }
        solution[row] = sum / matrix[row][row];
    }
    return solution;
}

} // namespace

std::vector<Unitless> solve_bounded_step(const LinearisedStep& step)
{
    const std::size_t decisions = step.current.size();
    const std::size_t goals     = step.residuals.size();
    if (step.jacobian.size() != goals || step.lower.size() != decisions || step.upper.size() != decisions ||
        step.costWeights.size() != decisions) {
        throw std::invalid_argument("The correction step's sizes are inconsistent.");
    }
    for (const std::vector<Unitless>& row : step.jacobian) {
        if (row.size() != decisions) {
            throw std::invalid_argument("The correction step's Jacobian rows must match the decisions.");
        }
    }

    // Target of the linearised residual: J d = J d0 - r
    std::vector<Unitless> goal(goals, Unitless::zero());
    for (std::size_t row = 0; row < goals; ++row) {
        goal[row] = -step.residuals[row];
        for (std::size_t column = 0; column < decisions; ++column) {
            goal[row] += step.jacobian[row][column] * step.current[column];
        }
    }

    std::vector<Unitless> solution = step.current;
    std::vector<bool> isFixed(decisions, false);
    for (std::size_t pass = 0; pass <= decisions; ++pass) {
        std::vector<std::size_t> free;
        for (std::size_t column = 0; column < decisions; ++column) {
            if (!isFixed[column]) { free.push_back(column); }
        }
        if (free.empty()) { break; }

        // Normal equations over the free decisions, with the fixed ones moved to the right-hand side
        const std::size_t size = free.size();
        std::vector<std::vector<Unitless>> normal(size, std::vector<Unitless>(size, Unitless::zero()));
        std::vector<Unitless> rhs(size, Unitless::zero());
        for (std::size_t a = 0; a < size; ++a) {
            const std::size_t ja = free[a];
            normal[a][a] += step.costWeights[ja] + step.damping;
            rhs[a] += step.damping * step.current[ja];
            for (std::size_t row = 0; row < goals; ++row) {
                Unitless fixedPart = Unitless::zero();
                for (std::size_t column = 0; column < decisions; ++column) {
                    if (isFixed[column]) { fixedPart += step.jacobian[row][column] * solution[column]; }
                }
                rhs[a] += step.jacobian[row][ja] * (goal[row] - fixedPart);
                for (std::size_t b = 0; b < size; ++b) {
                    normal[a][b] += step.jacobian[row][ja] * step.jacobian[row][free[b]];
                }
            }
        }
        const std::vector<Unitless> freeSolution = solve_linear_system(std::move(normal), std::move(rhs));

        // Fix any decision that left its bounds at that bound, and re-solve the rest
        bool anyFixed = false;
        for (std::size_t a = 0; a < size; ++a) {
            const std::size_t ja = free[a];
            solution[ja]         = freeSolution[a];
            if (solution[ja] < step.lower[ja] || solution[ja] > step.upper[ja]) {
                solution[ja] = std::clamp(solution[ja], step.lower[ja], step.upper[ja]);
                isFixed[ja]  = true;
                anyFixed     = true;
            }
        }
        if (!anyFixed) { break; }
    }
    return solution;
}

} // namespace mean_elements
} // namespace hermes
} // namespace astrea
