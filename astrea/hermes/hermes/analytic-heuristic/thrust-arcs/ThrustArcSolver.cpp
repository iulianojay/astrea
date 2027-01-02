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

#include <hermes/analytic-heuristic/thrust-arcs/ThrustArcSolver.hpp>

namespace astrea {
namespace hermes {
namespace thrust_arcs {

using mp_units::one;
using mp_units::si::unit_symbols::deg;

ThrustArcSolver::ThrustArcSolver(const Target& target, const ThrustArcSettings& settings) :
    _target(target),
    _settings(settings)
{
}

ValidationReport ThrustArcSolver::validate(const TransferProblem& /*problem*/) const
{
    ValidationReport report;
    if (!_target.semimajorAxis && !_target.eccentricity && !_target.inclination && !_target.rightAscension) {
        report.add_issue("The thrust arcs need at least one targeted element");
    }
    if (_target.semimajorAxis && _target.eccentricity &&
        *_target.semimajorAxis * (1.0 * one - *_target.eccentricity) <= Distance::zero()) {
        report.add_issue("The thrust-arc target must have a positive perigee radius");
    }
    if (_settings.arcHalfWidth <= Angle::zero() || _settings.arcHalfWidth > 90.0 * deg) {
        report.add_issue("The thrust arc half-width must be positive and at most 90 deg");
    }
    if (_settings.controlStepOrbitFraction <= 0.0 * one) {
        report.add_issue("The thrust-arc control step fraction must be positive");
    }
    return report;
}

TransferSolution
    ThrustArcSolver::solve(const TransferProblem& problem, const DynamicsContext& dynamics, const std::optional<TransferSeed>& /*seed*/) const
{
    // The problem's duration limit replaces the setting's
    ThrustArcSettings settings = _settings;
    settings.maxDuration       = problem.limits.maxDuration;

    ThrustArcTransfer transfer = solve_thrust_arc_transfer(
        problem.departure,
        _target,
        *problem.propulsion.thrustAcceleration,
        dynamics.integrator,
        dynamics.spacecraft,
        settings,
        problem.mu
    );

    SolutionStatus status{ .isConverged = transfer.is_converged(), .isWithinLimits = true, .diagnostics = {} };
    if (!transfer.is_converged()) {
        status.diagnostics.push_back("The thrust arcs did not reach the target before the maximum duration");
    }

    Trajectory trajectory = transfer.convert_to_trajectory();
    return TransferSolution{ .trajectory = std::move(trajectory), .status = std::move(status), .metrics = {}, .native = std::move(transfer) };
}

} // namespace thrust_arcs
} // namespace hermes
} // namespace astrea
