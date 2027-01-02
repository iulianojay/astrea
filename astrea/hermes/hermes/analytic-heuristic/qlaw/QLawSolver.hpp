/**
 * @file QLawSolver.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief The Q-Law solvers (classical and modified-equinoctial elements) as TransferSolvers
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

#include <hermes/analytic-heuristic/qlaw/element_models.hpp>
#include <hermes/analytic-heuristic/qlaw/solver.hpp>
#include <hermes/transfer/TransferSolver.hpp>

namespace astrea {
namespace hermes {
namespace qlaw {

/**
 * @brief Q-Law feedback steering on classical elements
 *
 * Reads the problem's thrust acceleration, and its maximum duration and minimum periapsis radius in place of
 * QLawSettings::maxDuration and QLawSettings::minPeriapsisRadius.
 */
class ClassicalQLawSolver {
  public:
    using Target = ClassicalQLawTarget; //!< Classical-element targets, weights and tolerances

    /**
     * @brief Construct a new ClassicalQLawSolver
     *
     * @param target The targeted elements, weights and tolerances
     * @param settings Control step, coasting, penalty and sampling settings
     */
    explicit ClassicalQLawSolver(const Target& target, const QLawSettings& settings = {});

    /**
     * @brief Get the name of the solver
     *
     * @return std::string "Q-Law (classical)"
     */
    std::string get_name() const { return "Q-Law (classical)"; }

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
     * @return ValidationReport Issues: nothing targeted, or non-positive control step fraction or sample count
     */
    ValidationReport validate(const TransferProblem& problem) const;

    /**
     * @brief Fly the Q-Law transfer
     *
     * @param problem The problem to solve
     * @param dynamics The dynamics each control step is flown with
     * @param seed Ignored; Q-Law needs no seed
     * @return TransferSolution The flown transfer, with the QLawTransfer as its native solution; not converged if the
     * maximum duration ran out first
     * @throws std::runtime_error If the Q-Law control becomes non-finite
     */
    TransferSolution
        solve(const TransferProblem& problem, const DynamicsContext& dynamics, const std::optional<TransferSeed>& seed) const;

    /**
     * @brief Get the target
     *
     * @return const Target& The targeted elements, weights and tolerances
     */
    const Target& get_target() const { return _target; }

    /**
     * @brief Get the settings
     *
     * @return const QLawSettings& The Q-Law settings
     */
    const QLawSettings& get_settings() const { return _settings; }

  private:
    Target _target;         //!< The targeted elements, weights and tolerances
    QLawSettings _settings; //!< Control step, coasting, penalty and sampling settings
};

/**
 * @brief Q-Law feedback steering on modified equinoctial elements (singularity-free for circular and equatorial orbits)
 *
 * Reads the problem's thrust acceleration, and its maximum duration and minimum periapsis radius in place of
 * QLawSettings::maxDuration and QLawSettings::minPeriapsisRadius.
 */
class EquinoctialQLawSolver {
  public:
    using Target = EquinoctialQLawTarget; //!< Modified-equinoctial targets, weights and tolerances

    /**
     * @brief Construct a new EquinoctialQLawSolver
     *
     * @param target The targeted elements, weights and tolerances
     * @param settings Control step, coasting, penalty and sampling settings
     */
    explicit EquinoctialQLawSolver(const Target& target, const QLawSettings& settings = {});

    /**
     * @brief Get the name of the solver
     *
     * @return std::string "Q-Law (equinoctial)"
     */
    std::string get_name() const { return "Q-Law (equinoctial)"; }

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
     * @return ValidationReport Issues: every weight zero, or non-positive control step fraction or sample count
     */
    ValidationReport validate(const TransferProblem& problem) const;

    /**
     * @brief Fly the Q-Law transfer
     *
     * @param problem The problem to solve
     * @param dynamics The dynamics each control step is flown with
     * @param seed Ignored; Q-Law needs no seed
     * @return TransferSolution The flown transfer, with the QLawTransfer as its native solution; not converged if the
     * maximum duration ran out first
     * @throws std::runtime_error If the Q-Law control becomes non-finite
     */
    TransferSolution
        solve(const TransferProblem& problem, const DynamicsContext& dynamics, const std::optional<TransferSeed>& seed) const;

    /**
     * @brief Get the target
     *
     * @return const Target& The targeted elements, weights and tolerances
     */
    const Target& get_target() const { return _target; }

    /**
     * @brief Get the settings
     *
     * @return const QLawSettings& The Q-Law settings
     */
    const QLawSettings& get_settings() const { return _settings; }

  private:
    Target _target;         //!< The targeted elements, weights and tolerances
    QLawSettings _settings; //!< Control step, coasting, penalty and sampling settings
};

} // namespace qlaw
} // namespace hermes
} // namespace astrea
