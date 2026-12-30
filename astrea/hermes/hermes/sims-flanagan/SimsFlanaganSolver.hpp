/**
 * @file SimsFlanaganSolver.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief The Sims-Flanagan model as a TransferSolver: re-express a seed, optionally optimise it, and evaluate it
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

#include <functional>
#include <optional>
#include <string>
#include <vector>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/sims-flanagan/SimsFlanaganProblem.hpp>
#include <hermes/sims-flanagan/calculations.hpp>
#include <hermes/sims-flanagan/model.hpp>
#include <hermes/solver/TransferSolver.hpp>
#include <hermes/types/typedefs.hpp>

namespace astrea {
namespace hermes {
namespace sims_flanagan {

/**
 * @brief Where a Sims-Flanagan solution must end
 *
 * Sims-Flanagan always needs an end state. When the arrival is not set, the end state of a converged seed is adopted;
 * an unconverged seed never reached its own target, so it cannot supply one.
 */
struct SimsFlanaganTarget {
    std::optional<astro::State> arrival; //!< The required post-arrival-burn state; empty adopts a converged seed's end state
};

/**
 * @brief Any optimiser that improves a Sims-Flanagan decision vector
 *
 * Given the problem (bounds, fitness and constraints) and an initial decision vector, return an improved one. This
 * keeps the solver independent of any particular optimisation library.
 */
using SimsFlanaganOptimizer = std::function<DoubleVector(const SimsFlanaganProblem& problem, const DoubleVector& initialGuess)>;

/**
 * @brief Settings for the Sims-Flanagan solver
 */
struct SimsFlanaganSolverSettings {
    std::size_t nSegments              = 2;  //!< The number of segments
    std::size_t nSubsegmentsPerSegment = 10; //!< The number of subsegments in each segment
    std::vector<bool> segmentDirections;     //!< Forward (true) / backward (false) per segment; empty means all forward
    Distance positionTolerance = 1.0 * mp_units::si::unit_symbols::km; //!< Converged when the summed position mismatches are within this
    Velocity velocityTolerance = 1.0e-3 * mp_units::si::unit_symbols::km /
                                 mp_units::si::unit_symbols::s; //!< Converged when the summed velocity mismatches are within this
    std::optional<SimsFlanaganOptimizer> optimizer; //!< Improves the re-expressed decision vector; empty evaluates it as is
    double boundsMargin = 1.5; //!< Decision bounds for the optimiser are the seed's extremes scaled by this factor
};

/**
 * @brief The Sims-Flanagan model: segments of impulses and coasts, propagated forward or backward from free seeds
 *
 * The end state is the target arrival, or else the end of a converged seed. A seed (any shared trajectory) is
 * re-expressed on an even grid of nodes: impulses move to the nearest node and continuous thrust is lumped into node
 * impulses. Without a seed, a ballistic first guess from the departure to the arrival epoch is used. If an optimiser is
 * set it improves the decision vector against the boundary states; otherwise the re-expressed trajectory is evaluated
 * as is, which shows how well the seed survives the re-expression. A solution is converged when the junction and
 * boundary mismatches are within the tolerances.
 */
class SimsFlanaganSolver {
  public:
    using Target = SimsFlanaganTarget; //!< The required arrival state, if any

    /**
     * @brief Construct a new SimsFlanaganSolver
     *
     * @param target Where the solution must end
     * @param settings The segment layout, tolerances and optional optimiser
     */
    explicit SimsFlanaganSolver(const Target& target = {}, const SimsFlanaganSolverSettings& settings = {});

    /**
     * @brief Get the name of the solver
     *
     * @return std::string "Sims-Flanagan NxM", with the segment and subsegment counts
     */
    std::string get_name() const;

    /**
     * @brief Get what the solver needs and can do
     *
     * @return SolverCapabilities Impulsive, layer 2, accepts a seed
     */
    SolverCapabilities get_capabilities() const
    {
        return { .thrustModel = ThrustModel::IMPULSIVE, .layer = FidelityLayer::PARAMETERIZED_DIRECT, .acceptsSeed = true };
    }

    /**
     * @brief Check the segment layout and tolerances
     *
     * @param problem The problem to check
     * @return ValidationReport Issues: no segments or subsegments, a direction count that does not match the segment
     * count, non-positive tolerances or bounds margin, or an arrival target that is not after the departure
     */
    ValidationReport validate(const TransferProblem& problem) const;

    /**
     * @brief Re-express the seed, optionally optimise it, and evaluate it
     *
     * @param problem The problem to solve
     * @param dynamics The dynamics the segments are propagated with
     * @param seed The trajectory to re-express; without one a ballistic first guess to the arrival is used
     * @return TransferSolution The propagated Sims-Flanagan trajectory, with the SimsFlanaganSolution as its native solution
     * @throws std::invalid_argument If there is no end state (no target arrival and no converged seed), or the seed
     * cannot be re-expressed (see convert_from_trajectory)
     */
    TransferSolution
        solve(const TransferProblem& problem, const DynamicsContext& dynamics, const std::optional<TransferSeed>& seed) const;

    /**
     * @brief Get the target
     *
     * @return const Target& Where the solution must end
     */
    const Target& get_target() const { return _target; }

    /**
     * @brief Get the settings
     *
     * @return const SimsFlanaganSolverSettings& The segment layout, tolerances and optional optimiser
     */
    const SimsFlanaganSolverSettings& get_settings() const { return _settings; }

  private:
    Target _target;                       //!< Where the solution must end
    SimsFlanaganSolverSettings _settings; //!< The segment layout, tolerances and optional optimiser
};

/**
 * @brief The native result of a Sims-Flanagan solve: the propagated model and its mismatches
 */
struct SimsFlanaganSolution {
    sims_flanagan::Trajectory trajectory; //!< The propagated Sims-Flanagan model
    ContinuityViolations junctions;       //!< The summed mismatches at the junctions between segments
    ContinuityViolations boundaries;      //!< The summed mismatches against the departure and arrival states
    bool isOptimized;                     //!< Whether an optimiser improved the decision vector
};

} // namespace sims_flanagan
} // namespace hermes
} // namespace astrea
