/**
 * @file EdelbaumSolver.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief The Edelbaum low-thrust transfer as a TransferSolver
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

#include <hermes/analytic-heuristic/edelbaum/solver.hpp>
#include <hermes/transfer/TransferSolver.hpp>

namespace astrea {
namespace hermes {
namespace edelbaum {

/**
 * @brief Edelbaum's analytic yaw schedule between circular orbits, flown with the integrator
 *
 * Reads the problem's thrust acceleration. The schedule is flown open loop for its analytic duration, so a solution is
 * converged once the schedule is complete; how closely it lands on the target depends on how well Edelbaum's averaged
 * assumptions hold.
 */
class EdelbaumSolver {
  public:
    using Target = EdelbaumTarget; //!< The final circular radius and inclination

    /**
     * @brief Construct a new EdelbaumSolver
     *
     * @param target The final circular radius and inclination
     * @param settings Control step and circularity settings
     */
    explicit EdelbaumSolver(const Target& target, const EdelbaumSettings& settings = {});

    /**
     * @brief Get the name of the solver
     *
     * @return std::string "Edelbaum"
     */
    std::string get_name() const { return "Edelbaum"; }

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
     * @brief Check the problem, target and settings
     *
     * @param problem The problem to check
     * @return ValidationReport Issues: a departure orbit that is not near-circular, a non-positive target radius, or a
     * non-positive control step fraction
     */
    ValidationReport validate(const TransferProblem& problem) const;

    /**
     * @brief Fly the Edelbaum transfer
     *
     * @param problem The problem to solve
     * @param dynamics The dynamics each control step is flown with
     * @param seed Ignored; Edelbaum needs no seed
     * @return TransferSolution The flown transfer, with the EdelbaumTransfer as its native solution
     */
    TransferSolution
        solve(const TransferProblem& problem, const DynamicsContext& dynamics, const std::optional<TransferSeed>& seed) const;

    /**
     * @brief Get the target
     *
     * @return const Target& The final circular radius and inclination
     */
    const Target& get_target() const { return _target; }

    /**
     * @brief Get the settings
     *
     * @return const EdelbaumSettings& The Edelbaum settings
     */
    const EdelbaumSettings& get_settings() const { return _settings; }

  private:
    Target _target;             //!< The final circular radius and inclination
    EdelbaumSettings _settings; //!< Control step and circularity settings
};

} // namespace edelbaum
} // namespace hermes
} // namespace astrea
