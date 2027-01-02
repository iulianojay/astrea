/**
 * @file ImpulsiveSolver.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief The rule-based impulsive planner as a TransferSolver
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

#include <astro/astro.hpp>

#include <hermes/analytic-heuristic/impulsive/planning.hpp>
#include <hermes/transfer/TransferSolver.hpp>

namespace astrea {
namespace hermes {
namespace impulsive {

/**
 * @brief The rule-based impulsive planner (Hohmann, bielliptic, plane changes at the nodes, optional phasing)
 *
 * Reads the problem's maximum delta-v per impulse, and its minimum periapsis radius in place of
 * TransferOptions::minPeriapsisRadius. The planner reaches its target exactly, so solutions are always converged.
 */
class ImpulsiveSolver {
  public:
    using Target = astro::Keplerian<astro::frames::primary>; //!< The impulsive planner targets a full Keplerian orbit

    /**
     * @brief Construct a new ImpulsiveSolver
     *
     * @param target The orbit to transfer to; its true anomaly is only used when phasing
     * @param options Transfer family, plane-change placement, phasing and final coast
     */
    explicit ImpulsiveSolver(const Target& target, const TransferOptions& options = {});

    /**
     * @brief Get the name of the solver
     *
     * @return std::string "Impulsive planner"
     */
    std::string get_name() const { return "Impulsive planner"; }

    /**
     * @brief Get what the solver needs and can do
     *
     * @return SolverCapabilities Impulsive, layer 1, no seed
     */
    SolverCapabilities get_capabilities() const
    {
        return { .thrustModel = ThrustModel::IMPULSIVE, .layer = FidelityLayer::ANALYTIC_AND_HEURISTIC, .acceptsSeed = false };
    }

    /**
     * @brief Check the target against the planner's requirements
     *
     * @param problem The problem to check
     * @return ValidationReport Issues with the target: it must be a closed orbit with a positive semimajor axis
     */
    ValidationReport validate(const TransferProblem& problem) const;

    /**
     * @brief Plan the transfer
     *
     * @param problem The problem to solve
     * @param dynamics Unused; impulsive arcs are conics
     * @param seed Ignored; the planner needs no seed
     * @return TransferSolution The planned transfer, with the ImpulsiveTransfer as its native solution
     * @throws std::invalid_argument If the planner cannot build a transfer within the limits (see plan_transfer)
     * @throws std::logic_error If an internal plan places a burn between non-intersecting orbits (see plan_transfer)
     */
    TransferSolution
        solve(const TransferProblem& problem, const DynamicsContext& dynamics, const std::optional<TransferSeed>& seed) const;

    /**
     * @brief Get the target orbit
     *
     * @return const Target& The orbit to transfer to
     */
    const Target& get_target() const { return _target; }

    /**
     * @brief Get the planner options
     *
     * @return const TransferOptions& The transfer options
     */
    const TransferOptions& get_options() const { return _options; }

  private:
    Target _target;           //!< The orbit to transfer to
    TransferOptions _options; //!< Transfer family, plane-change placement, phasing and final coast
};

} // namespace impulsive
} // namespace hermes
} // namespace astrea
