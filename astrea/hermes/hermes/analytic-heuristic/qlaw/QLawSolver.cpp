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

#include <hermes/analytic-heuristic/qlaw/QLawSolver.hpp>

namespace astrea {
namespace hermes {
namespace qlaw {

using mp_units::one;

namespace {

/**
 * @brief Check the settings both Q-Law solvers share
 *
 * @param settings The settings to check
 * @param report The report to add issues to
 */
void validate_settings(const QLawSettings& settings, ValidationReport& report)
{
    if (settings.controlStepOrbitFraction <= 0.0 * one) {
        report.add_issue("The Q-Law control step fraction must be positive");
    }
    if (settings.fastAngleSamples == 0) { report.add_issue("Q-Law needs at least one fast-angle sample"); }
}

/**
 * @brief Apply the problem's limits to the Q-Law settings
 *
 * @param settings The solver's settings
 * @param limits The problem's limits, which replace the settings' maximum duration and minimum periapsis radius
 * @return QLawSettings The settings to solve with
 */
QLawSettings apply_limits(QLawSettings settings, const TransferLimits& limits)
{
    settings.maxDuration        = limits.maxDuration;
    settings.minPeriapsisRadius = limits.minPeriapsisRadius;
    return settings;
}

/**
 * @brief Wrap a flown Q-Law transfer as a solution
 *
 * @param transfer The flown transfer
 * @return TransferSolution The shared trajectory, the convergence status and the transfer as the native solution
 */
TransferSolution build_solution(QLawTransfer transfer)
{
    SolutionStatus status{ .isConverged = transfer.is_converged(), .isWithinLimits = true, .diagnostics = {} };
    if (!transfer.is_converged()) {
        status.diagnostics.push_back("Q-Law did not reach the target before the maximum duration");
    }

    Trajectory trajectory = transfer.convert_to_trajectory();
    return TransferSolution{ .trajectory = std::move(trajectory), .status = std::move(status), .metrics = {}, .native = std::move(transfer) };
}

} // namespace

ClassicalQLawSolver::ClassicalQLawSolver(const Target& target, const QLawSettings& settings) :
    _target(target),
    _settings(settings)
{
}

ValidationReport ClassicalQLawSolver::validate(const TransferProblem& /*problem*/) const
{
    ValidationReport report;
    const Unitless zero    = 0.0 * one;
    const bool anyTargeted = (_target.semimajorAxis && _target.semimajorAxisWeight != zero) ||
                             (_target.eccentricity && _target.eccentricityWeight != zero) ||
                             (_target.inclination && _target.inclinationWeight != zero) ||
                             (_target.rightAscension && _target.rightAscensionWeight != zero) ||
                             (_target.argumentOfPerigee && _target.argumentOfPerigeeWeight != zero);
    if (!anyTargeted) { report.add_issue("Q-Law needs at least one targeted element with a non-zero weight"); }
    validate_settings(_settings, report);
    return report;
}

TransferSolution
    ClassicalQLawSolver::solve(const TransferProblem& problem, const DynamicsContext& dynamics, const std::optional<TransferSeed>& /*seed*/) const
{
    return build_solution(solve_classical_qlaw_transfer(
        problem.departure,
        _target,
        *problem.propulsion.thrustAcceleration,
        dynamics.integrator,
        dynamics.spacecraft,
        apply_limits(_settings, problem.limits),
        problem.mu
    ));
}

EquinoctialQLawSolver::EquinoctialQLawSolver(const Target& target, const QLawSettings& settings) :
    _target(target),
    _settings(settings)
{
}

ValidationReport EquinoctialQLawSolver::validate(const TransferProblem& /*problem*/) const
{
    ValidationReport report;
    const Unitless zero = 0.0 * one;
    if (_target.semilatusRectumWeight == zero && _target.fWeight == zero && _target.gWeight == zero &&
        _target.hWeight == zero && _target.kWeight == zero) {
        report.add_issue("Q-Law needs at least one targeted element with a non-zero weight");
    }
    validate_settings(_settings, report);
    return report;
}

TransferSolution
    EquinoctialQLawSolver::solve(const TransferProblem& problem, const DynamicsContext& dynamics, const std::optional<TransferSeed>& /*seed*/) const
{
    return build_solution(solve_equinoctial_qlaw_transfer(
        problem.departure,
        _target,
        *problem.propulsion.thrustAcceleration,
        dynamics.integrator,
        dynamics.spacecraft,
        apply_limits(_settings, problem.limits),
        problem.mu
    ));
}

} // namespace qlaw
} // namespace hermes
} // namespace astrea
