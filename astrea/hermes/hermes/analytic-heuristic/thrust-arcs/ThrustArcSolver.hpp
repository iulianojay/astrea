/**
 * @file ThrustArcSolver.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief The rule-based thrust-arc solver as a TransferSolver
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

#include <optional>
#include <string>

#include <hermes/analytic-heuristic/thrust-arcs/solver.hpp>
#include <hermes/transfer/TransferSolver.hpp>

namespace astrea {
namespace hermes {
namespace thrust_arcs {

/**
 * @brief Rule-based continuous thrust arcs centred on the apses and plane nodes
 *
 * Reads the problem's thrust acceleration, and its maximum duration in place of ThrustArcSettings::maxDuration.
 */
class ThrustArcSolver {
  public:
    using Target = ThrustArcTarget; //!< Semimajor axis, eccentricity, inclination and right ascension targets

    /**
     * @brief Construct a new ThrustArcSolver
     *
     * @param target The targeted elements and tolerances
     * @param settings Arc width and control step settings
     */
    explicit ThrustArcSolver(const Target& target, const ThrustArcSettings& settings = {});

    /**
     * @brief Get the name of the solver
     *
     * @return std::string "Thrust arcs"
     */
    std::string get_name() const { return "Thrust arcs"; }

    /**
     * @brief Get what the solver needs and can do
     *
     * @return SolverCapabilities Continuous thrust, layer 1, no seed
     */
    SolverCapabilities get_capabilities() const
    {
        return { .thrustModel = ThrustModel::CONTINUOUS, .layer = FidelityLayer::ANALYTIC_AND_HEURISTIC, .acceptsSeed = false };
    }

    /**
     * @brief Check the target and settings
     *
     * @param problem The problem to check
     * @return ValidationReport Issues: nothing targeted, a targeted shape without a positive perigee radius, an arc
     * half-width outside (0, 90] deg, or a non-positive control step fraction
     */
    ValidationReport validate(const TransferProblem& problem) const;

    /**
     * @brief Fly the thrust-arc transfer
     *
     * @param problem The problem to solve
     * @param dynamics The dynamics each control step is flown with
     * @param seed Ignored; the thrust arcs need no seed
     * @return TransferSolution The flown transfer, with the ThrustArcTransfer as its native solution; not converged if
     * the maximum duration ran out first
     */
    TransferSolution
        solve(const TransferProblem& problem, const DynamicsContext& dynamics, const std::optional<TransferSeed>& seed) const;

    /**
     * @brief Get the target
     *
     * @return const Target& The targeted elements and tolerances
     */
    const Target& get_target() const { return _target; }

    /**
     * @brief Get the settings
     *
     * @return const ThrustArcSettings& The thrust-arc settings
     */
    const ThrustArcSettings& get_settings() const { return _settings; }

  private:
    Target _target;              //!< The targeted elements and tolerances
    ThrustArcSettings _settings; //!< Arc width and control step settings
};

} // namespace thrust_arcs
} // namespace hermes
} // namespace astrea
