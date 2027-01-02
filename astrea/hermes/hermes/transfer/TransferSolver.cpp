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

#include <hermes/transfer/TransferSolver.hpp>

#include <algorithm>
#include <format>
#include <stdexcept>

namespace astrea {
namespace hermes {

using mp_units::non_si::day;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::s;

namespace {

// Impulses this far (relative) above the per-impulse limit are rounding, not a broken limit
constexpr double IMPULSE_LIMIT_RELATIVE_TOLERANCE = 1.0e-9;

} // namespace

std::string ValidationReport::describe() const
{
    std::string description;
    for (const std::string& issue : _issues) {
        description += (description.empty() ? "" : "; ") + issue;
    }
    return description;
}

TransferSolver::TransferSolver(const TransferSolver& other) :
    _ptr(other._ptr->clone())
{
}

TransferSolver& TransferSolver::operator=(const TransferSolver& other)
{
    if (this != &other) { _ptr = other._ptr->clone(); }
    return *this;
}

ValidationReport TransferSolver::validate(const TransferProblem& problem) const
{
    ValidationReport report;

    // The propulsion each thrust model needs
    const PropulsionModel& propulsion = problem.propulsion;
    if (get_capabilities().thrustModel == ThrustModel::CONTINUOUS &&
        (!propulsion.thrustAcceleration || *propulsion.thrustAcceleration <= Acceleration::zero())) {
        report.add_issue(get_name() + " needs a positive continuous thrust acceleration");
    }
    if (get_capabilities().thrustModel == ThrustModel::IMPULSIVE &&
        (!propulsion.maxImpulseDeltaV || *propulsion.maxImpulseDeltaV <= Velocity::zero())) {
        report.add_issue(get_name() + " needs a positive maximum delta-v per impulse");
    }

    if (problem.limits.maxDuration <= Time::zero()) {
        report.add_issue("The maximum transfer duration must be positive");
    }
    if (problem.limits.minPeriapsisRadius <= Distance::zero()) {
        report.add_issue("The minimum periapsis radius must be positive");
    }

    report.merge(_ptr->validate(problem));
    return report;
}

TransferSolution
    TransferSolver::solve(const TransferProblem& problem, const DynamicsContext& dynamics, const std::optional<TransferSeed>& seed, const SolveOptions& options) const
{
    // Receive and validate
    const ValidationReport report = validate(problem);
    if (!report.is_valid()) {
        throw std::invalid_argument(std::format("{} cannot solve this problem: {}", get_name(), report.describe()));
    }

    // Solve natively; solvers without a forward transform start from the problem alone
    const bool useSeed        = seed.has_value() && get_capabilities().acceptsSeed;
    TransferSolution solution = _ptr->solve(problem, dynamics, useSeed ? seed : std::nullopt);
    if (seed.has_value() && !useSeed) {
        solution.status.diagnostics.push_back(get_name() + " does not accept a seed trajectory; the seed was ignored");
    }

    // Measure the shared trajectory and check it against the limits
    solution.metrics =
        compute_transfer_metrics(solution.trajectory, dynamics.integrator, dynamics.spacecraft, options.checkRoundTrip);
    if (solution.metrics.duration > problem.limits.maxDuration) {
        solution.status.isWithinLimits = false;
        solution.status.diagnostics.push_back(
            std::format(
                "The transfer takes {:.3f} days, longer than the {:.3f}-day limit",
                solution.metrics.duration.numerical_value_in(day),
                problem.limits.maxDuration.numerical_value_in(day)
            )
        );
    }

    // Re-expressed or optimised impulses must still respect the per-impulse limit
    if (problem.propulsion.maxImpulseDeltaV) {
        Velocity largestImpulse = Velocity::zero();
        for (const Impulse& impulse : solution.trajectory.get_impulses()) {
            largestImpulse = std::max(largestImpulse, impulse.deltaV.norm());
        }
        // Burns clipped to exactly the limit can land a rounding error above it
        if (largestImpulse > (1.0 + IMPULSE_LIMIT_RELATIVE_TOLERANCE) * *problem.propulsion.maxImpulseDeltaV) {
            solution.status.isWithinLimits = false;
            solution.status.diagnostics.push_back(
                std::format(
                    "The largest impulse is {:.4f} km/s, more than the {:.4f} km/s limit",
                    largestImpulse.numerical_value_in(km / s),
                    problem.propulsion.maxImpulseDeltaV->numerical_value_in(km / s)
                )
            );
        }
    }
    return solution;
}

} // namespace hermes
} // namespace astrea
