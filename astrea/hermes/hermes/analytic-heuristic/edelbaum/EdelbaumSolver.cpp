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

#include <hermes/analytic-heuristic/edelbaum/EdelbaumSolver.hpp>

#include <format>

namespace astrea {
namespace hermes {
namespace edelbaum {

using mp_units::one;

EdelbaumSolver::EdelbaumSolver(const Target& target, const EdelbaumSettings& settings) :
    _target(target),
    _settings(settings)
{
}

ValidationReport EdelbaumSolver::validate(const TransferProblem& problem) const
{
    ValidationReport report;
    if (_target.radius <= Distance::zero()) { report.add_issue("The Edelbaum target radius must be positive"); }
    if (_settings.controlStepOrbitFraction <= 0.0 * one) {
        report.add_issue("The Edelbaum control step fraction must be positive");
    }

    // Edelbaum assumes circular orbits throughout
    const astro::Keplerian<astro::frames::primary> departure(
        problem.departure.in_element_set<astro::Cartesian<astro::frames::primary>>(), problem.mu
    );
    if (departure.get_eccentricity() > _settings.maxInitialEccentricity) {
        report.add_issue(
            std::format(
                "Edelbaum transfers start from circular orbits; the departure eccentricity {:.4f} exceeds the limit "
                "{:.4f}",
                departure.get_eccentricity().numerical_value_in(one),
                _settings.maxInitialEccentricity.numerical_value_in(one)
            )
        );
    }
    return report;
}

TransferSolution
    EdelbaumSolver::solve(const TransferProblem& problem, const DynamicsContext& dynamics, const std::optional<TransferSeed>& /*seed*/) const
{
    EdelbaumTransfer transfer = solve_edelbaum_transfer(
        problem.departure,
        _target,
        *problem.propulsion.thrustAcceleration,
        dynamics.integrator,
        dynamics.spacecraft,
        _settings,
        problem.mu
    );
    Trajectory trajectory = transfer.convert_to_trajectory();
    return TransferSolution{ .trajectory = std::move(trajectory),
                             .status     = { .isConverged    = true,
                                             .isWithinLimits = true,
                                             .diagnostics = { "Edelbaum flies its analytic schedule open loop; the final "
                                                                  "orbit is not "
                                                                  "corrected toward the target" } },
                             .metrics    = {},
                             .native     = std::move(transfer) };
}

} // namespace edelbaum
} // namespace hermes
} // namespace astrea
