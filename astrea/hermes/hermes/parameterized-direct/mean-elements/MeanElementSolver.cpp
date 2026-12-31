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

#include <hermes/parameterized-direct/mean-elements/MeanElementSolver.hpp>

#include <algorithm>
#include <cmath>
#include <format>
#include <numbers>

#include <mp-units/math.h>

#include <hermes/parameterized-direct/mean-elements/MeanElementPlanner.hpp>
#include <hermes/parameterized-direct/mean-elements/scheduling.hpp>
#include <hermes/parameterized-direct/mean-elements/seeding.hpp>

namespace astrea {
namespace hermes {
namespace mean_elements {

using mp_units::one;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::rad;

namespace {

using RicDirection = astro::Direction<astro::frames::dynamic::ric>;

/**
 * @brief Shift the planning target so the next plan cancels the last flown miss
 *
 * @param planning The planning target the last plan aimed at
 * @param target The true target
 * @param flown The flown mean elements
 * @return MeanElementTarget The planning target moved by the miss (target - flown)
 */
MeanElementTarget shift_target(const MeanElementTarget& planning, const MeanElementTarget& target, const astro::AveragedElements& flown)
{
    MeanElementTarget shifted = planning;
    if (target.semimajorAxis) { *shifted.semimajorAxis += *target.semimajorAxis - flown.get_semimajor(); }
    if (target.h) { *shifted.h += *target.h - flown.get_h(); }
    if (target.k) { *shifted.k += *target.k - flown.get_k(); }
    if (target.inclination) { *shifted.inclination += *target.inclination - compute_inclination(flown); }
    if (target.rightAscension) {
        *shifted.rightAscension += astro::wrap_to_pm_pi(*target.rightAscension - compute_right_ascension(flown));
    }
    if (target.meanLongitude) {
        *shifted.meanLongitude += astro::wrap_to_pm_pi(*target.meanLongitude - flown.get_mean_longitude());
    }
    return shifted;
}

/**
 * @brief The outcome of flying a schedule
 */
struct FlownSchedule {
    astro::State finalState;                   //!< The state at the end of the transfer
    std::vector<MeanElementControlStep> steps; //!< The flown coast and thrust steps
};

/**
 * @brief Fly the scheduled arcs, coasting between them, to the end of the transfer
 *
 * @param departure The departure state
 * @param end The end of the transfer
 * @param arcs The scheduled arcs
 * @param dynamics The integrator and spacecraft
 * @return FlownSchedule The final state and the flown steps
 */
FlownSchedule fly_schedule(const astro::State& departure, const astro::Date& end, const std::vector<ScheduledArc>& arcs, const DynamicsContext& dynamics)
{
    FlownSchedule flown{ .finalState = departure, .steps = {} };
    const auto coast_to = [&](const astro::Date& epoch) {
        const Time duration = epoch - flown.finalState.get_epoch();
        if (duration <= Time::zero()) { return; }
        flown.steps.push_back(
            MeanElementControlStep{ .start       = flown.finalState.get_epoch(),
                                    .duration    = duration,
                                    .direction   = RicDirection{ 0.0 * one, 1.0 * one, 0.0 * one },
                                    .isThrusting = false,
                                    .details     = {} }
        );
        flown.finalState =
            dynamics.integrator.propagate_no_storage(flown.finalState, duration, astro::Vehicle(dynamics.spacecraft));
    };

    for (const ScheduledArc& arc : arcs) {
        coast_to(arc.interval.start);
        const Time duration = arc.interval.end - arc.interval.start;
        if (duration <= Time::zero()) { continue; }
        flown.steps.push_back(
            MeanElementControlStep{ .start       = arc.interval.start,
                                    .duration    = duration,
                                    .direction   = arc.interval.direction,
                                    .isThrusting = true,
                                    .details     = { .channel = arc.channel, .segment = arc.segment } }
        );
        const astro::Vehicle vehicle(astro::ProfiledThrustVehicle(dynamics.spacecraft, astro::ThrustProfile({ arc.interval })));
        flown.finalState = dynamics.integrator.propagate_no_storage(flown.finalState, duration, vehicle);
    }
    coast_to(end);
    return flown;
}

} // namespace

MeanElementSolver::MeanElementSolver(const Target& target, const MeanElementSettings& settings) :
    _target(target),
    _settings(settings)
{
}

ValidationReport MeanElementSolver::validate(const TransferProblem& problem) const
{
    ValidationReport report;
    if (!problem.propulsion.thrustAcceleration || *problem.propulsion.thrustAcceleration <= Acceleration::zero()) {
        report.add_issue("Mean-element targeting needs a positive thrust acceleration");
    }
    if (count_goals(_target) == 0) { report.add_issue("The target needs at least one goal"); }
    const Time duration = _settings.transferDuration.value_or(problem.limits.maxDuration);
    if (duration <= Time::zero() || duration > problem.limits.maxDuration) {
        report.add_issue("The transfer duration must be positive and within the problem's maximum duration");
    }
    if (_settings.segmentCount == 0 || _settings.channels.empty()) {
        report.add_issue("The plan needs at least one segment and one channel");
    }
    if (_settings.arcHalfWidth <= Angle::zero() || _settings.arcHalfWidth > 45.0 * deg) {
        report.add_issue("Channel arcs need a half-width in (0, 45] deg");
    }
    if (_settings.maxDuty <= 0.0 * one || _settings.maxDuty > 1.0 * one) {
        report.add_issue("The maximum duty must be in (0, 1]");
    }
    if (_settings.correctionPasses == 0 || _settings.averagingRevolutions == 0) {
        report.add_issue("The solver needs at least one correction pass and one averaging revolution");
    }
    return report;
}

TransferSolution
    MeanElementSolver::solve(const TransferProblem& problem, const DynamicsContext& dynamics, const std::optional<TransferSeed>& seed) const
{
    const Acceleration thrustAcceleration = *problem.propulsion.thrustAcceleration;
    const Time duration                   = _settings.transferDuration.value_or(problem.limits.maxDuration);
    const astro::Date start               = problem.departure.get_epoch();
    const astro::Date end                 = start + duration;
    const astro::Vehicle coastingVehicle(dynamics.spacecraft);

    const astro::MeanElementSet startMean = astro::compute_mean_element_set(
        problem.departure, dynamics.integrator, coastingVehicle, _settings.averagingRevolutions, 64, problem.mu
    );
    const Distance& semimajor = startMean.get_elements().get_semimajor();
    const Time period         = 2.0 * std::numbers::pi * mp_units::sqrt(semimajor * semimajor * semimajor / problem.mu);

    PlannerSettings plannerSettings;
    plannerSettings.segmentDurations =
        std::vector<Time>(_settings.segmentCount, duration / static_cast<double>(_settings.segmentCount));
    plannerSettings.channels         = _settings.channels;
    plannerSettings.arcHalfWidth     = _settings.arcHalfWidth;
    plannerSettings.maxDuty          = _settings.maxDuty;
    plannerSettings.forces           = _settings.forces;
    plannerSettings.quadraturePoints = _settings.quadraturePoints;
    plannerSettings.maxIterations    = _settings.plannerIterations;

    // Plan, fly, measure; shift the planning target by each miss and re-plan from the last duties
    MeanElementTarget planningTarget = _target;
    std::optional<DutyPlan> previous;
    if (seed) {
        const ChannelDynamics seedDynamics(
            _settings.forces, dynamics.spacecraft, thrustAcceleration, _settings.arcHalfWidth, _settings.quadraturePoints
        );
        previous = estimate_seed_duties(
            seed->trajectory,
            plannerSettings.segmentDurations,
            _settings.channels,
            _settings.maxDuty,
            seedDynamics,
            dynamics.integrator,
            dynamics.spacecraft,
            _settings.averagingRevolutions,
            problem.mu
        );
    }
    std::vector<std::size_t> plannerIterations;
    std::optional<PlanResult> plan;
    FlownSchedule flown{ .finalState = problem.departure, .steps = {} };
    astro::MeanElementSet finalMean = startMean;
    std::size_t pass                = 0;
    bool converged                  = false;
    while (pass < _settings.correctionPasses && !converged) {
        const MeanElementPlanner planner(startMean, planningTarget, dynamics.spacecraft, thrustAcceleration, plannerSettings);
        plan = planner.plan(previous);
        plannerIterations.push_back(plan->iterations);

        const astro::MeanElementHistory history = planner.propagate(plan->plan);
        const std::vector<ChannelOrbit> orbits  = assign_channel_orbits(plan->plan, start, period);
        const std::vector<ScheduledArc> arcs = schedule_channel_arcs(orbits, history, thrustAcceleration, _settings.arcHalfWidth);
        flown     = fly_schedule(problem.departure, end, arcs, dynamics);
        finalMean = astro::compute_mean_element_set(
            flown.finalState, dynamics.integrator, coastingVehicle, _settings.averagingRevolutions, 64, problem.mu
        );

        const std::vector<Unitless> residuals = compute_goal_residuals(_target, finalMean.get_elements());
        converged      = std::all_of(residuals.begin(), residuals.end(), [](const Unitless& residual) {
            return mp_units::abs(residual) <= 1.0 * one;
        });
        planningTarget = shift_target(planningTarget, _target, finalMean.get_elements());
        previous       = plan->plan;
        ++pass;
    }

    SolutionStatus status{ .isConverged = converged, .isWithinLimits = true, .diagnostics = {} };
    if (!plan->isConverged) {
        status.diagnostics.push_back("The last plan did not meet its goals with the averaged model");
    }
    if (!converged) {
        status.diagnostics.push_back(
            std::format(
                "The flown transfer missed the target after {} passes: {}",
                pass,
                describe_goal_errors(_target, finalMean.get_elements())
            )
        );
    }

    MeanElementTransfer transfer(
        get_name(), problem.departure, flown.finalState, thrustAcceleration, std::move(flown.steps), *plan, startMean, finalMean, plannerIterations, seed.has_value(), converged
    );
    Trajectory trajectory = transfer.convert_to_trajectory();
    return TransferSolution{ .trajectory = std::move(trajectory), .status = std::move(status), .metrics = {}, .native = std::move(transfer) };
}

} // namespace mean_elements
} // namespace hermes
} // namespace astrea
