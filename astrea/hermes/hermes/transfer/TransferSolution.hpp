/**
 * @file TransferSolution.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief What every transfer solver returns: the shared trajectory, status, metrics and the solver's own result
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

#include <any>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include <units/units.hpp>

#include <hermes/trajectory/Trajectory.hpp>
#include <hermes/trajectory/propagation.hpp>

namespace astrea {
namespace hermes {

/**
 * @brief Whether a solve reached its target and respected the problem's limits, with anything worth reporting
 */
struct SolutionStatus {
    bool isConverged    = false;          //!< Whether the solver reached its target within its tolerances
    bool isWithinLimits = true;           //!< Whether the solution respects the problem's limits
    std::vector<std::string> diagnostics; //!< Human-readable notes: why it did not converge, which limits were broken, ...
};

/**
 * @brief Solver-independent measures of a solution, computed from its shared trajectory
 */
struct TransferMetrics {
    Velocity impulsiveDeltaV = Velocity::zero(); //!< Delta-v delivered by impulses
    Velocity thrustDeltaV    = Velocity::zero(); //!< Delta-v delivered by continuous thrust
    Velocity totalDeltaV     = Velocity::zero(); //!< Total delta-v
    Time duration            = Time::zero();     //!< Time from departure to arrival
    std::optional<RoundTripReport> roundTrip;    //!< The round-trip check, when it was run
};

/**
 * @brief The result of a transfer solve
 *
 * The trajectory is the solver-independent result that seeds the next solver or becomes commands. The solver's own
 * result (an ImpulsiveTransfer, QLawTransfer, ...) is kept alongside for anything solver-specific.
 */
struct TransferSolution {
    Trajectory trajectory;   //!< The solution in the shared trajectory format
    SolutionStatus status;   //!< Whether the solve converged and respected the limits
    TransferMetrics metrics; //!< Solver-independent measures, filled in by TransferSolver::solve
    std::any native;         //!< The solver's own result

    /**
     * @brief Get the solver's own result
     *
     * @tparam NativeSolution The solver's result type, e.g. qlaw::QLawTransfer
     * @return const NativeSolution* The solver's result, or nullptr if it is of a different type
     */
    template <class NativeSolution>
    const NativeSolution* get_native_solution() const
    {
        return std::any_cast<NativeSolution>(&native);
    }
};

/**
 * @brief A trajectory handed to a later solver as its starting point, with whether it reached its own target
 *
 * Only a converged seed has an end state a later solver may adopt as its own target; an unconverged seed is just a
 * starting guess.
 */
struct TransferSeed {
    /**
     * @brief Seed from an earlier solution, keeping whether it converged
     *
     * @param solution The earlier solution
     */
    TransferSeed(const TransferSolution& solution) :
        trajectory(solution.trajectory),
        isConverged(solution.status.isConverged)
    {
    }

    /**
     * @brief Seed from any trajectory
     *
     * @param trajectory The trajectory to start from
     * @param isConverged Whether the trajectory reaches the intended end state; unconverged by default
     */
    explicit TransferSeed(Trajectory trajectory, bool isConverged = false) :
        trajectory(std::move(trajectory)),
        isConverged(isConverged)
    {
    }

    Trajectory trajectory; //!< The trajectory to start from
    bool isConverged;      //!< Whether the trajectory reached its own target, so its end state is a valid target
};

/**
 * @brief Measure a trajectory: its delta-v, its duration and, optionally, its round-trip consistency
 *
 * @param trajectory The trajectory to measure
 * @param integrator The integrator used for the round-trip check
 * @param spacecraft The spacecraft used for the round-trip check
 * @param checkRoundTrip Whether to re-propagate the trajectory (as expensive as flying it again)
 * @return TransferMetrics The trajectory's metrics
 */
TransferMetrics
    compute_transfer_metrics(const Trajectory& trajectory, astro::Integrator& integrator, const astro::Spacecraft& spacecraft, bool checkRoundTrip);

} // namespace hermes
} // namespace astrea
