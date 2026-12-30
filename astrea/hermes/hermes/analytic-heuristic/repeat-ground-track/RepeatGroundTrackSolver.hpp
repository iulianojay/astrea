/**
 * @file RepeatGroundTrackSolver.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Repeat-repeat-ground-track targeting with duty-cycled in-track thrust arcs, as a TransferSolver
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

#include <cstddef>
#include <memory>
#include <optional>
#include <string>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/analytic-heuristic/repeat-ground-track/RepeatGroundTrackPlanner.hpp>
#include <hermes/analytic-heuristic/repeat-ground-track/RepeatGroundTrackTransfer.hpp>
#include <hermes/analytic-heuristic/repeat-ground-track/scheduling.hpp>
#include <hermes/secular/SecularDrift.hpp>
#include <hermes/transfer/TransferSolver.hpp>

namespace astrea {
namespace hermes {
namespace repeat_ground_track {

/**
 * @brief A repeat ground track to reach
 */
struct RepeatGroundTrackTarget {
    Angle inclination;                     //!< The mean inclination of the reference orbit
    std::size_t revolutions;               //!< The number of revolutions in one repeat cycle
    std::size_t days = 1;                  //!< The number of nodal days in one repeat cycle
    Angle nodeLongitude;                   //!< The Earth-fixed ascending-node longitude of a reference track
    std::optional<Distance> semimajorAxis; //!< The reference mean semimajor axis (unset: the exact repeat orbit of the drift model)
    RepeatSlotFamily slotFamily; //!< The repeat slots the transfer may land on
    Distance semimajorAxisTolerance =
        100.0 * mp_units::si::unit_symbols::m; //!< Converged when the flown mean semimajor axis is within this
    Distance groundTrackTolerance = 1.0 * mp_units::si::unit_symbols::km; //!< Converged when the flown slot residual is within this
};

/**
 * @brief Planning, arc-layout and drift-calibration settings
 */
struct RepeatGroundTrackSettings {
    PlanDecisions decisions; //!< The plan decisions (waypoints, time weights, extra time, slot choice)
    Unitless maxDutyCycle = 0.5 * mp_units::one; //!< The largest share of time spent thrusting when planning
    ArcScheduleSettings arcs;                    //!< How thrust arcs are laid out
    std::size_t calibrationRevolutions = 5;      //!< Revolutions flown per calibration sample
    std::shared_ptr<const secular::SecularDriftModel> driftModel; //!< A drift model to use instead of calibrating one from the dynamics
};

/**
 * @brief Reaches a repeat ground track by ramping the mean semimajor axis with duty-cycled in-track thrust arcs
 *
 * Orbit-averaged targeting with the secular drift calibrated from the caller's own
 * dynamics:
 *   1. coast to the departure's next ascending node and describe it with Brouwer mean elements;
 *   2. calibrate the natural drift (semimajor-axis decay, precession and nodal period) by flying the dynamics at a few
 *      semimajor axes, unless a drift model is supplied, and plan from the semimajor axis whose modelled nodal period
 *      matches the start orbit's measured one;
 *   3. plan a piecewise-constant semimajor-axis rate profile that lands the ground-track error on a repeat slot at the
 *      stable semimajor axis (RepeatGroundTrackPlanner);
 *   4. lay out duty-cycled in-track arcs that fly it (schedule_thrust_arcs), fly them, and measure the result at the
 *      next ascending node (the final semimajor axis again from a measured nodal period).
 *
 * Reads the problem's thrust acceleration and maximum duration (the plan's deadline after the initial coast). Throws if
 * the waypoints cannot close the ground-track error; use build_planner() to explore plan decisions cheaply.
 */
class RepeatGroundTrackSolver {
  public:
    using Target = RepeatGroundTrackTarget; //!< The repeat ground track to reach

    /**
     * @brief Construct a new RepeatGroundTrackSolver
     *
     * @param target The repeat ground track to reach
     * @param settings Planning, arc-layout and calibration settings
     */
    explicit RepeatGroundTrackSolver(const Target& target, const RepeatGroundTrackSettings& settings = {});

    /**
     * @brief Get the name of the solver
     *
     * @return std::string "Repeat-ground-track targeting"
     */
    std::string get_name() const { return "Repeat-ground-track targeting"; }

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
     * @brief Check that the problem and settings can be solved
     *
     * @param problem The transfer problem
     * @return ValidationReport Issues with the problem's thrust, the target and the settings
     */
    ValidationReport validate(const TransferProblem& problem) const;

    /**
     * @brief Build the planner for a problem: find the starting node, calibrate the drift and set the rate bounds
     *
     * Planning with it is cheap, so an outer optimiser can search PlanDecisions with it and pass the best back through
     * the settings.
     *
     * @param problem The transfer problem
     * @param dynamics The integrator and spacecraft used to find the node and calibrate the drift
     * @return RepeatGroundTrackPlanner The planner
     * @throws std::invalid_argument If the problem has no thrust acceleration or the thrust cannot beat the drift
     */
    RepeatGroundTrackPlanner build_planner(const TransferProblem& problem, const DynamicsContext& dynamics) const;

    /**
     * @brief Plan, schedule and fly the transfer
     *
     * @param problem The transfer problem
     * @param dynamics The integrator and spacecraft flown
     * @param seed Ignored
     * @return TransferSolution The flown transfer, ending at the first ascending node after the plan
     * @throws std::runtime_error If the plan decisions cannot close the ground-track error
     */
    TransferSolution
        solve(const TransferProblem& problem, const DynamicsContext& dynamics, const std::optional<TransferSeed>& seed) const;

    /**
     * @brief Get the target
     *
     * @return const Target& The repeat ground track to reach
     */
    const Target& get_target() const { return _target; }

    /**
     * @brief Get the settings
     *
     * @return const RepeatGroundTrackSettings& The planning, arc-layout and calibration settings
     */
    const RepeatGroundTrackSettings& get_settings() const { return _settings; }

  private:
    Target _target;                      //!< The repeat ground track to reach
    RepeatGroundTrackSettings _settings; //!< Planning, arc-layout and calibration settings
};

} // namespace repeat_ground_track
} // namespace hermes
} // namespace astrea
