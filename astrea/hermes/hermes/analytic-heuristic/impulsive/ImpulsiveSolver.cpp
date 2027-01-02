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

#include <hermes/analytic-heuristic/impulsive/ImpulsiveSolver.hpp>

namespace astrea {
namespace hermes {
namespace impulsive {

using mp_units::one;

ImpulsiveSolver::ImpulsiveSolver(const Target& target, const TransferOptions& options) :
    _target(target),
    _options(options)
{
}

ValidationReport ImpulsiveSolver::validate(const TransferProblem& /*problem*/) const
{
    ValidationReport report;
    if (_target.get_semimajor() <= Distance::zero()) {
        report.add_issue("The impulsive target needs a positive semimajor axis");
    }
    if (_target.get_eccentricity() < 0.0 * one || _target.get_eccentricity() >= 1.0 * one) {
        report.add_issue("The impulsive target must be a closed orbit (eccentricity in [0, 1))");
    }
    return report;
}

TransferSolution
    ImpulsiveSolver::solve(const TransferProblem& problem, const DynamicsContext& /*dynamics*/, const std::optional<TransferSeed>& /*seed*/) const
{
    // The problem's periapsis limit replaces the option's
    TransferOptions options    = _options;
    options.minPeriapsisRadius = problem.limits.minPeriapsisRadius;

    ImpulsiveTransfer transfer =
        plan_transfer(problem.departure, _target, *problem.propulsion.maxImpulseDeltaV, options, problem.mu);
    Trajectory trajectory = transfer.convert_to_trajectory();
    return TransferSolution{ .trajectory = std::move(trajectory),
                             .status     = { .isConverged = true, .isWithinLimits = true, .diagnostics = {} },
                             .metrics    = {},
                             .native     = std::move(transfer) };
}

} // namespace impulsive
} // namespace hermes
} // namespace astrea
