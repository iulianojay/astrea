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

#include <hermes/analytic-heuristic/repeat-ground-track/RepeatGroundTrackSolver.hpp>

#include <algorithm>
#include <format>
#include <stdexcept>
#include <vector>

#include <mp-units/math.h>

#include <hermes/secular/CalibratedSecularDrift.hpp>

namespace astrea {
namespace hermes {
namespace repeat_ground_track {

using mp_units::one;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::m;

namespace {

using RicDirection = astro::Direction<astro::frames::dynamic::ric>;

const Distance CALIBRATION_PADDING = 2.0 * km; //!< Calibration samples extend this far past the planned semimajor axes

/**
 * @brief Describe a solve for its name
 *
 * @param target The targeted repeat ground track
 * @return std::string A short description
 */
std::string describe_solve(const RepeatGroundTrackTarget& target)
{
    return std::format(
        "Repeat-ground-track targeting: {} rev / {} day repeat at {:.3f} deg, node longitude {:.3f} deg",
        target.revolutions,
        target.days,
        target.inclination.numerical_value_in(deg),
        target.nodeLongitude.numerical_value_in(deg)
    );
}

} // namespace

RepeatGroundTrackSolver::RepeatGroundTrackSolver(const Target& target, const RepeatGroundTrackSettings& settings) :
    _target(target),
    _settings(settings)
{
}

ValidationReport RepeatGroundTrackSolver::validate(const TransferProblem& problem) const
{
    ValidationReport report;
    if (!problem.propulsion.thrustAcceleration || *problem.propulsion.thrustAcceleration <= Acceleration::zero()) {
        report.add_issue("Repeat-ground-track targeting needs a positive thrust acceleration");
    }
    if (_target.revolutions == 0 || _target.days == 0) {
        report.add_issue("The repeat ground track needs at least one revolution and one day");
    }
    if (_target.slotFamily.modulus == 0 || _target.slotFamily.residue >= _target.slotFamily.modulus) {
        report.add_issue("The repeat-slot family needs a positive modulus and a residue in [0, modulus)");
    }
    const PlanDecisions& decisions = _settings.decisions;
    if (!decisions.timeWeights.empty() && decisions.timeWeights.size() != decisions.intermediateSemimajorAxes.size() + 1) {
        report.add_issue("The plan needs one time weight per segment (one more than the intermediate waypoints)");
    }
    for (const Unitless& ratio : { decisions.extraTimeRatio, decisions.slotChoice }) {
        if (!mp_units::isfinite(ratio) || ratio < 0.0 * one || ratio > 1.0 * one) {
            report.add_issue("The extra time ratio and slot choice must be in [0, 1]");
            break;
        }
    }
    const ArcScheduleSettings& arcs = _settings.arcs;
    if (arcs.burnDuration <= Time::zero() || arcs.minimumGap < Time::zero() || arcs.successFraction <= 0.0 * one) {
        report.add_issue("The thrust arcs need a positive burn duration and success fraction and a nonnegative gap");
    }
    else if (_settings.maxDutyCycle <= 0.0 * one || _settings.maxDutyCycle > compute_max_duty_cycle(arcs)) {
        report.add_issue(
            std::format(
                "The maximum duty cycle must be positive and at most {:.3f}, the most the arc duration and gap allow",
                compute_max_duty_cycle(arcs).numerical_value_in(one)
            )
        );
    }
    if (_settings.calibrationRevolutions < 2) { report.add_issue("Drift measurements need at least two revolutions"); }
    return report;
}

RepeatGroundTrackPlanner RepeatGroundTrackSolver::build_planner(const TransferProblem& problem, const DynamicsContext& dynamics) const
{
    if (!problem.propulsion.thrustAcceleration) {
        throw std::invalid_argument("Repeat-ground-track targeting needs a thrust acceleration.");
    }
    const secular::NodeCrossing start =
        secular::find_next_ascending_node(problem.departure, dynamics.integrator, dynamics.spacecraft, problem.mu);

    // The J2 repeat orbit bounds the calibration samples before the calibrated model refines it
    const secular::J2SecularDrift j2Drift;
    const Distance estimatedReference = _target.semimajorAxis ?
                                            *_target.semimajorAxis :
                                            RepeatGroundTrackModel::find_repeat_semimajor_axis(
                                                j2Drift, _target.inclination, _target.revolutions, _target.days
                                            );

    std::shared_ptr<const secular::SecularDriftModel> drift = _settings.driftModel;
    if (!drift) {
        Distance lowest  = std::min(start.meanSemimajorAxis, estimatedReference);
        Distance highest = std::max(start.meanSemimajorAxis, estimatedReference);
        for (const Distance& waypoint : _settings.decisions.intermediateSemimajorAxes) {
            lowest  = std::min(lowest, waypoint);
            highest = std::max(highest, waypoint);
        }
        lowest -= CALIBRATION_PADDING;
        highest += CALIBRATION_PADDING;
        drift = std::make_shared<secular::CalibratedSecularDrift>(secular::CalibratedSecularDrift::calibrate(
            start,
            { lowest, 0.5 * (lowest + highest), highest },
            dynamics.integrator,
            dynamics.spacecraft,
            problem.mu,
            _settings.calibrationRevolutions
        ));
    }

    const Distance reference =
        _target.semimajorAxis ?
            *_target.semimajorAxis :
            RepeatGroundTrackModel::find_repeat_semimajor_axis(*drift, _target.inclination, _target.revolutions, _target.days);
    RepeatGroundTrackModel model(
        drift, ReferenceOrbit{ .semimajorAxis = reference, .inclination = _target.inclination, .revolutions = _target.revolutions }
    );

    // Plan from the semimajor axis whose modelled nodal period matches the start orbit's measured one
    const secular::CalibratedSecularDrift::Sample startSample = secular::CalibratedSecularDrift::measure_sample(
        start, dynamics.integrator, dynamics.spacecraft, problem.mu, _settings.calibrationRevolutions
    );
    const Distance initialSemimajorAxis =
        model.find_semimajor_axis_for_nodal_period(startSample.rates.nodalPeriod, start.meanInclination);

    // The thrust's semimajor-axis authority at the middle of the transfer
    const Distance middle        = 0.5 * (initialSemimajorAxis + reference);
    const Velocity maxThrustRate = 2.0 * mp_units::sqrt(middle * middle * middle / problem.mu) *
                                   *problem.propulsion.thrustAcceleration * _settings.maxDutyCycle * _settings.arcs.successFraction;
    const Time deadline = problem.limits.maxDuration - (start.state.get_epoch() - problem.departure.get_epoch());
    return RepeatGroundTrackPlanner(
        std::move(model), start, initialSemimajorAxis, _target.nodeLongitude, maxThrustRate, deadline, _target.slotFamily
    );
}

TransferSolution RepeatGroundTrackSolver::solve(
    const TransferProblem& problem,
    const DynamicsContext& dynamics,
    const std::optional<TransferSeed>& /*seed*/
) const
{
    const RepeatGroundTrackPlanner planner               = build_planner(problem, dynamics);
    const std::optional<RepeatGroundTrackPlan> maybePlan = planner.plan(_settings.decisions);
    if (!maybePlan) {
        throw std::runtime_error("The repeat-ground-track plan decisions cannot close the ground-track error.");
    }
    const RepeatGroundTrackPlan& plan     = *maybePlan;
    const Acceleration thrustAcceleration = *problem.propulsion.thrustAcceleration;
    const astro::Date planStart           = planner.get_start().state.get_epoch();
    const std::vector<ScheduledArc> arcs  = schedule_thrust_arcs(
        plan, planStart, planner.get_model().get_drift_model(), thrustAcceleration, _settings.arcs, problem.mu
    );

    // Fly: coast to the starting node, then coast between the scheduled arcs until the plan ends
    std::vector<RepeatGroundTrackControlStep> steps;
    astro::State state   = problem.departure;
    const auto add_coast = [&](const astro::Date& epoch) {
        const Time duration = epoch - state.get_epoch();
        if (duration <= Time::zero()) { return; }
        steps.push_back(
            RepeatGroundTrackControlStep{ .start       = state.get_epoch(),
                                          .duration    = duration,
                                          .direction   = RicDirection{ 0.0 * one, 1.0 * one, 0.0 * one },
                                          .isThrusting = false,
                                          .details     = {} }
        );
        state = dynamics.integrator.propagate_no_storage(state, duration, astro::Vehicle(dynamics.spacecraft));
    };

    steps.push_back(
        RepeatGroundTrackControlStep{ .start       = problem.departure.get_epoch(),
                                      .duration    = planStart - problem.departure.get_epoch(),
                                      .direction   = RicDirection{ 0.0 * one, 1.0 * one, 0.0 * one },
                                      .isThrusting = false,
                                      .details     = {} }
    );
    state = planner.get_start().state;
    for (const ScheduledArc& arc : arcs) {
        add_coast(arc.interval.start);
        const Time duration = arc.interval.end - arc.interval.start;
        steps.push_back(
            RepeatGroundTrackControlStep{ .start       = arc.interval.start,
                                          .duration    = duration,
                                          .direction   = arc.interval.direction,
                                          .isThrusting = true,
                                          .details     = { .segment = arc.segment } }
        );
        const astro::Vehicle vehicle(astro::ProfiledThrustVehicle(dynamics.spacecraft, astro::ThrustProfile({ arc.interval })));
        state = dynamics.integrator.propagate_no_storage(state, duration, vehicle);
    }
    add_coast(planStart + plan.get_total_duration());

    // Measure at the next ascending node
    const secular::NodeCrossing finalCrossing =
        secular::find_next_ascending_node(state, dynamics.integrator, dynamics.spacecraft, problem.mu);
    add_coast(finalCrossing.state.get_epoch());
    state = finalCrossing.state;

    // The final semimajor axis, measured the same way as the initial one
    const RepeatGroundTrackModel& model                       = planner.get_model();
    const secular::CalibratedSecularDrift::Sample finalSample = secular::CalibratedSecularDrift::measure_sample(
        finalCrossing, dynamics.integrator, dynamics.spacecraft, problem.mu, _settings.calibrationRevolutions
    );
    const Distance finalSemimajorAxis =
        model.find_semimajor_axis_for_nodal_period(finalSample.rates.nodalPeriod, finalCrossing.meanInclination);
    const Distance flownGroundTrackError = model.compute_ground_track_error(finalCrossing.nodeLongitude, _target.nodeLongitude);
    const RepeatGroundTrackOutcome outcome{ .startCrossing             = planner.get_start(),
                                            .finalCrossing             = finalCrossing,
                                            .targetSemimajorAxis       = planner.get_stable_semimajor_axis(),
                                            .predictedGroundTrackError = compute_final_ground_track_error(plan, model),
                                            .flownGroundTrackError     = flownGroundTrackError,
                                            .slotResidual       = model.compute_slot_residual(flownGroundTrackError),
                                            .finalSemimajorAxis = finalSemimajorAxis,
                                            .semimajorAxisError = finalSemimajorAxis - planner.get_stable_semimajor_axis() };

    const bool converged = mp_units::abs(outcome.semimajorAxisError) <= _target.semimajorAxisTolerance &&
                           mp_units::abs(outcome.slotResidual) <= _target.groundTrackTolerance;
    SolutionStatus status{ .isConverged = converged, .isWithinLimits = true, .diagnostics = {} };
    if (!converged) {
        status.diagnostics.push_back(
            std::format(
                "The flown transfer missed the target: semimajor axis error {:.1f} m, repeat-slot residual {:.1f} m",
                outcome.semimajorAxisError.numerical_value_in(m),
                outcome.slotResidual.numerical_value_in(m)
            )
        );
    }

    RepeatGroundTrackTransfer transfer(describe_solve(_target), problem.departure, state, thrustAcceleration, std::move(steps), plan, outcome, converged);
    Trajectory trajectory = transfer.convert_to_trajectory();
    return TransferSolution{ .trajectory = std::move(trajectory), .status = std::move(status), .metrics = {}, .native = std::move(transfer) };
}

} // namespace repeat_ground_track
} // namespace hermes
} // namespace astrea
