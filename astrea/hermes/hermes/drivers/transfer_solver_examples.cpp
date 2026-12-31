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

// Transfer solver examples: the same transfers as solver_examples, built entirely from the common solver structures.
//
// Every case is a problem (departure, propulsion, limits), a type-erased TransferSolver holding its own target and
// settings, and optionally the solution of an earlier case as its seed. One generic loop solves, measures and plots
// them all, so adding a solver or a case is one line, and the Sims-Flanagan cases read as small Layer 1 -> Layer 2
// pipelines. A final section targets a practical goal, a repeat ground track, under J2 dynamics.

#include <algorithm>
#include <array>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <numbers>
#include <optional>
#include <string>
#include <vector>

#include <matplot/matplot.h>
#include <pagmo/algorithm.hpp>
#include <pagmo/algorithms/nlopt.hpp>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/hermes.hpp>
#include <hermes/trajectory/plotting.hpp>
#include <hermes/trajectory/propagation.hpp>

using namespace astrea;
using namespace astro;

using mp_units::one;
using mp_units::non_si::day;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::h;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::m;
using mp_units::si::unit_symbols::s;

namespace {

/**
 * @brief Segment directions that propagate the first half forward from the departure and the second half backward from
 * the arrival, meeting in the middle
 *
 * @param segmentCount The number of segments
 * @return std::vector<bool> Forward (true) for the first half of the segments, backward (false) for the rest
 */
std::vector<bool> build_meet_in_the_middle_directions(std::size_t segmentCount)
{
    std::vector<bool> directions(segmentCount, false);
    std::fill(directions.begin(), directions.begin() + static_cast<std::ptrdiff_t>(segmentCount / 2), true);
    return directions;
}

/**
 * @brief Build the local optimiser Sims-Flanagan closes its re-expressed trajectories with
 *
 * BOBYQA is a derivative-free local method for smooth bound-constrained problems, which suits the closure objective
 * over the unit-box decision vector. It stops once the closure objective falls below 0.25, i.e. once the position and
 * velocity mismatches are both within half their tolerances.
 *
 * @return pagmo::algorithm NLopt's BOBYQA, wrapped for pagmo
 */
pagmo::algorithm build_closure_optimizer()
{
    pagmo::nlopt bobyqa("bobyqa");
    bobyqa.set_stopval(0.25);
    bobyqa.set_ftol_rel(0.0);
    bobyqa.set_xtol_rel(1.0e-12);
    bobyqa.set_maxeval(20000);
    return pagmo::algorithm(bobyqa);
}

using Elements = Keplerian<frames::primary>;

/**
 * @brief One case of the example: a solver applied to a problem, optionally seeded by an earlier case
 */
struct ExampleCase {
    std::string label;                      //!< How the case is shown in the summary and plot title
    std::string file;                       //!< The plot file name
    const hermes::TransferProblem* problem; //!< The problem to solve
    hermes::TransferSolver solver;          //!< The solver, with its own target and settings
    std::optional<std::size_t> seedCase;    //!< The earlier case whose solution seeds this one
    bool isEccentricTarget;                 //!< Whether to draw the eccentric target orbit as a reference
};

/**
 * @brief Propagate one period of the orbit through a state, to draw as a reference
 *
 * @param state A state on the orbit
 * @param integrator The integrator to propagate with
 * @param vehicle The vehicle to propagate
 * @param mu The gravitational parameter of the central body
 * @return StateHistory One period of the orbit
 */
StateHistory propagate_one_orbit(const State& state, Integrator& integrator, const Vehicle& vehicle, const GravParam& mu)
{
    const Distance semimajor = Elements(state.in_element_set<Cartesian<frames::primary>>(), mu).get_semimajor();
    const Time period        = 2.0 * std::numbers::pi * mp_units::sqrt(semimajor * semimajor * semimajor / mu);
    return integrator.propagate(state, period, vehicle);
}

/**
 * @brief Print one summary row per case from its solution
 *
 * @param cases The cases, in run order
 * @param solutions The solution of each case
 */
void print_summary(const std::vector<ExampleCase>& cases, const std::vector<hermes::TransferSolution>& solutions)
{
    std::cout << std::left << std::setw(44) << "Case" << std::setw(11) << "Converged" << std::setw(9) << "Limits"
              << std::right << std::setw(11) << "Impulsive" << std::setw(10) << "Thrust" << std::setw(10) << "Total"
              << std::setw(10) << "Duration" << std::setw(12) << "Round trip" << "\n"
              << std::left << std::setw(64) << "" << std::right << std::setw(11) << "[km/s]" << std::setw(10)
              << "[km/s]" << std::setw(10) << "[km/s]" << std::setw(10) << "[h]" << std::setw(12) << "[km]" << "\n";

    for (std::size_t ii = 0; ii < cases.size(); ++ii) {
        const hermes::TransferMetrics& metrics = solutions[ii].metrics;
        const hermes::SolutionStatus& status   = solutions[ii].status;
        std::cout << std::left << std::setw(44) << cases[ii].label << std::setw(11) << (status.isConverged ? "yes" : "no")
                  << std::setw(9) << (status.isWithinLimits ? "ok" : "broken") << std::right << std::fixed
                  << std::setprecision(4) << std::setw(11) << metrics.impulsiveDeltaV.numerical_value_in(km / s)
                  << std::setw(10) << metrics.thrustDeltaV.numerical_value_in(km / s) << std::setw(10)
                  << metrics.totalDeltaV.numerical_value_in(km / s) << std::setprecision(2) << std::setw(10)
                  << metrics.duration.numerical_value_in(h) << std::setprecision(3) << std::setw(12)
                  << metrics.roundTrip->get_max_position_error().numerical_value_in(km) << "\n";
    }
}

/**
 * @brief Reach a 15 rev / day sun-synchronous repeat ground track with J2 dynamics
 *
 * A practical target rather than an orbit: the repeat-ground-track solver calibrates the secular drift from the
 * dynamics it is given, plans a semimajor-axis rate profile that lands the ground track on a repeat slot, and flies it
 * with duty-cycled in-track arcs. Its planner is cheap, so a sweep over the intermediate waypoint (standing in for an
 * outer optimiser) picks the fastest plan before the solver flies it.
 */
void run_ground_track_example()
{
    ForceModel forces;
    forces.add<OblatenessForce<planets::Earth, 2, 0>>();
    CowellsMethod eom(forces);
    Integrator integrator;
    integrator.set_equations_of_motion(eom);
    integrator.set_abs_tol(1.0e-10);
    integrator.set_rel_tol(1.0e-10);
    const Spacecraft spacecraft;
    const hermes::DynamicsContext dynamics{ .integrator = integrator, .spacecraft = spacecraft };
    const GravParam mu = get_mu<frames::primary.origin>();

    // Start below the repeat orbit with a 2e-5 m/s^2 thruster and a 30-day deadline
    const Angle inclination = 97.8 * deg;
    const Distance reference =
        hermes::repeat_ground_track::RepeatGroundTrackModel::find_repeat_semimajor_axis(hermes::secular::J2SecularDrift(), inclination, 15, 1);
    const Elements departureElements{ reference - 3.0 * km, 0.0 * one, inclination, 30.0 * deg, 0.0 * deg, 200.0 * deg };
    const hermes::TransferProblem problem{ .departure = State{ Cartesian<frames::primary>(departureElements, mu), J2000 },
                                           .propulsion = { .thrustAcceleration = 2.0e-5 * m / (s * s), .maxImpulseDeltaV = std::nullopt },
                                           .limits = { .maxDuration = 30.0 * day },
                                           .mu     = mu };

    // The targeted track's ascending node is 30 km east of the departure's first node
    const hermes::secular::NodeCrossing firstNode =
        hermes::secular::find_next_ascending_node(problem.departure, integrator, spacecraft, mu);
    const hermes::repeat_ground_track::RepeatGroundTrackTarget target{
        .inclination   = inclination,
        .revolutions   = 15,
        .nodeLongitude = firstNode.nodeLongitude +
                         30.0 * km / get_equatorial_radius<frames::primary.origin>() * mp_units::si::unit_symbols::rad
    };

    // Sweep the intermediate waypoint with the cheap planner, keeping the fastest plan that meets the deadline
    hermes::repeat_ground_track::RepeatGroundTrackSettings settings;
    const hermes::repeat_ground_track::RepeatGroundTrackPlanner planner =
        hermes::repeat_ground_track::RepeatGroundTrackSolver(target, settings).build_planner(problem, dynamics);
    std::optional<Time> fastest;
    for (double offset = -20.0; offset <= 20.0; offset += 1.0) {
        hermes::repeat_ground_track::PlanDecisions decisions{ .intermediateSemimajorAxes = { reference + offset * km } };
        const std::optional<hermes::repeat_ground_track::RepeatGroundTrackPlan> plan = planner.plan(decisions);
        if (plan && plan->get_total_duration() <= planner.get_deadline() && (!fastest || plan->get_total_duration() < *fastest)) {
            fastest            = plan->get_total_duration();
            settings.decisions = decisions;
        }
    }
    if (!fastest) {
        std::cout << "Repeat-ground-track targeting: no waypoint in the sweep meets the deadline\n";
        return;
    }

    const hermes::TransferSolution solution =
        hermes::TransferSolver(hermes::repeat_ground_track::RepeatGroundTrackSolver(target, settings)).solve(problem, dynamics);
    const auto* transfer = solution.get_native_solution<hermes::repeat_ground_track::RepeatGroundTrackTransfer>();
    const hermes::repeat_ground_track::RepeatGroundTrackOutcome& outcome = transfer->get_outcome();

    std::cout << std::fixed << std::setprecision(3) << "\nRepeat-ground-track targeting (15 rev / day, J2)\n"
              << "  waypoint:               " << settings.decisions.intermediateSemimajorAxes.front().numerical_value_in(km)
              << " km (" << (settings.decisions.intermediateSemimajorAxes.front() - reference).numerical_value_in(km)
              << " km from the repeat orbit)\n"
              << "  initial GTE:            " << planner.get_initial_ground_track_error().numerical_value_in(km) << " km\n"
              << "  plan duration:          " << transfer->get_plan().get_total_duration().numerical_value_in(day)
              << " days, " << transfer->get_plan().segments.size() << " segments\n"
              << "  thrust arcs:            "
              << std::count_if(
                     transfer->get_steps().begin(),
                     transfer->get_steps().end(),
                     [](const auto& step) { return step.isThrusting; }
                 )
              << " (delta-v " << solution.metrics.totalDeltaV.numerical_value_in(m / s) << " m/s)\n"
              << "  flown slot residual:    " << outcome.slotResidual.numerical_value_in(km) << " km\n"
              << "  flown semimajor axis:   " << outcome.semimajorAxisError.numerical_value_in(m) << " m from stable\n"
              << "  converged:              " << (solution.status.isConverged ? "yes" : "no") << std::endl;
}

/**
 * @brief Plot the planned mean elements against the mean elements measured along the flown transfer
 *
 * @param history The planned (averaged) mean elements
 * @param flown The mean elements measured from the flown trajectory at a few epochs
 * @param start The transfer's start epoch
 * @param outfile Where to write the plot
 */
void plot_mean_elements(const MeanElementHistory& history, const std::vector<MeanElementSet>& flown, const Date& start, const std::filesystem::path& outfile)
{
    using hermes::mean_elements::compute_inclination;
    using hermes::mean_elements::compute_right_ascension;

    // Raw numbers for matplot, which cannot take quantities
    struct Series {
        std::vector<double> days, semimajor, eccentricity, inclination, rightAscension;
    };
    const auto build_series = [&](const std::vector<MeanElementSet>& sets) {
        Series series;
        for (const MeanElementSet& set : sets) {
            const AveragedElements& elements = set.get_elements();
            series.days.push_back((set.get_epoch() - start).numerical_value_in(day));
            series.semimajor.push_back(elements.get_semimajor().numerical_value_in(km));
            series.eccentricity.push_back(mp_units::hypot(elements.get_h(), elements.get_k()).numerical_value_in(one));
            series.inclination.push_back(compute_inclination(elements).numerical_value_in(deg));
            series.rightAscension.push_back(compute_right_ascension(elements).numerical_value_in(deg));
        }
        return series;
    };
    const Series planned  = build_series(history.get_sets());
    const Series measured = build_series(flown);

    auto fig = matplot::figure(true);
    if (fig->backend() && fig->backend()->consumes_gnuplot_commands()) {
        fig->backend()->run_command("set termoption noenhanced");
        fig->backend()->run_command("unset warnings");
    }
    fig->number_title(false);
    fig->size(2000, 1400);
    fig->title("Mean-element targeting: planned (line) and flown (markers)");
    fig->font_size(18.0f);

    const std::array<std::pair<std::string, std::pair<const std::vector<double>*, const std::vector<double>*>>, 4> panels{
        { { "Semimajor axis (km)", { &planned.semimajor, &measured.semimajor } },
          { "Eccentricity", { &planned.eccentricity, &measured.eccentricity } },
          { "Inclination (deg)", { &planned.inclination, &measured.inclination } },
          { "Right ascension (deg)", { &planned.rightAscension, &measured.rightAscension } } }
    };
    for (std::size_t panel = 0; panel < panels.size(); ++panel) {
        auto ax = fig->add_subplot(2, 2, panel);
        ax->hold(true);
        ax->plot(planned.days, *panels[panel].second.first)->line_width(2.0f);
        ax->plot(measured.days, *panels[panel].second.second, "o")->marker_size(8.0f);
        ax->xlabel("Days");
        ax->ylabel(panels[panel].first);
        ax->grid(true);
        ax->x_axis().tick_label_format("%g");
        ax->y_axis().tick_label_format("%g");
    }
    fig->save(outfile.string());
}

/**
 * @brief Target mean elements with duty-cycled thrust channels under J2, and plot the result
 *
 * Raises the mean semimajor axis by 20 km and the inclination by 0.1 deg, moves the node 0.05 deg beyond its natural J2
 * drift and sets a 0.001 eccentricity with its perigee at the north antinode, over two days. The solver plans with
 * averaged dynamics, flies the arcs with the full J2 dynamics, and corrects its plan until the flown mean elements meet
 * the goals.
 *
 * @param outputDir Where to write the plots
 */
void run_mean_element_example(const std::filesystem::path& outputDir)
{
    ForceModel forces;
    forces.add<OblatenessForce<planets::Earth, 2, 0>>();
    CowellsMethod eom(forces);
    Integrator integrator;
    integrator.set_equations_of_motion(eom);
    integrator.set_abs_tol(1.0e-10);
    integrator.set_rel_tol(1.0e-10);
    const Spacecraft spacecraft;
    const Vehicle vehicle(spacecraft);
    const hermes::DynamicsContext dynamics{ .integrator = integrator, .spacecraft = spacecraft };
    const GravParam mu = get_mu<frames::primary.origin>();

    const Time duration = 2.0 * day;
    const Elements departureElements{ 7000.0 * km, 0.0 * one, 50.0 * deg, 20.0 * deg, 0.0 * deg, 0.0 * deg };
    const hermes::TransferProblem problem{ .departure = State{ Cartesian<frames::primary>(departureElements, mu), J2000 },
                                           .propulsion = { .thrustAcceleration = 1.0e-3 * m / (s * s), .maxImpulseDeltaV = std::nullopt },
                                           .limits = { .maxDuration = duration },
                                           .mu     = mu };

    // Goals relative to the measured start, with the node moved beyond its natural drift
    const MeanElementSet startMean = compute_mean_element_set(problem.departure, integrator, vehicle);
    MeanElementIntegrator naturalIntegrator;
    naturalIntegrator.set_equations_of_motion(NumericallyAveragedEquationsOfMotion(forces, 32));
    const MeanElementSet natural = naturalIntegrator.propagate_no_storage(startMean, duration, vehicle);

    hermes::mean_elements::MeanElementTarget target;
    target.semimajorAxis  = startMean.get_elements().get_semimajor() + 20.0 * km;
    target.inclination    = hermes::mean_elements::compute_inclination(startMean.get_elements()) + 0.1 * deg;
    target.rightAscension = hermes::mean_elements::compute_right_ascension(natural.get_elements()) + 0.05 * deg;
    target.set_eccentricity(0.001 * one, 90.0 * deg, *target.rightAscension);

    hermes::mean_elements::MeanElementSettings settings;
    settings.segmentCount = 4;
    settings.forces       = forces;
    const hermes::mean_elements::MeanElementSolver solver(target, settings);
    const hermes::TransferSolution solution = hermes::TransferSolver(solver).solve(problem, dynamics);
    const auto* transfer = solution.get_native_solution<hermes::mean_elements::MeanElementTransfer>();

    // Layer 1 -> layer 2: a thrust-arc solution on the same problem, re-expressed as channel duties, seeds the targeter
    const hermes::TransferSolution arcSolution =
        hermes::TransferSolver(
            hermes::thrust_arcs::ThrustArcSolver(
                // Tolerances tighter than the defaults, but no tighter than J2's short-period swing in the osculating elements
                { .semimajorAxis          = *target.semimajorAxis,
                  .eccentricity           = 0.001 * one,
                  .inclination            = *target.inclination,
                  .semimajorAxisTolerance = 2.0 * km,
                  .eccentricityTolerance  = 5.0e-4 * one,
                  .inclinationTolerance   = 0.01 * deg }
            )
        )
            .solve(problem, dynamics);
    const hermes::TransferSolution seededSolution =
        hermes::TransferSolver(solver).solve(problem, dynamics, hermes::TransferSeed(arcSolution));
    const auto* seededTransfer  = seededSolution.get_native_solution<hermes::mean_elements::MeanElementTransfer>();
    const auto print_iterations = [](const std::vector<std::size_t>& iterations) {
        std::string text;
        for (const std::size_t count : iterations) {
            text += std::to_string(count) + " ";
        }
        return text;
    };

    // Mean elements measured from the flown trajectory every six hours
    std::vector<MeanElementSet> flown;
    for (Time offset = Time::zero(); offset <= duration; offset += 6.0 * h) {
        const State state =
            hermes::get_state_at_epoch(solution.trajectory, problem.departure.get_epoch() + offset, integrator, spacecraft);
        flown.push_back(compute_mean_element_set(state, integrator, vehicle));
    }

    std::cout << std::fixed << std::setprecision(3) << "\nMean-element targeting (J2, two days)\n"
              << "  correction passes:      " << transfer->get_correction_passes() << "\n"
              << "  planned delta-v:        " << transfer->get_plan().deltaV.numerical_value_in(m / s) << " m/s (flown "
              << solution.metrics.totalDeltaV.numerical_value_in(m / s) << " m/s)\n"
              << "  flown misses:           "
              << hermes::mean_elements::describe_goal_errors(target, transfer->get_final_mean().get_elements()) << "\n"
              << "  converged:              " << (solution.status.isConverged ? "yes" : "no") << "\n"
              << "  planner iterations:     " << print_iterations(transfer->get_planner_iterations()) << "(per pass, unseeded)\n"
              << "  thrust-arc seed:        " << arcSolution.metrics.totalDeltaV.numerical_value_in(m / s) << " m/s, "
              << (arcSolution.status.isConverged ? "converged" : "not converged") << "\n"
              << "  seeded iterations:      " << print_iterations(seededTransfer->get_planner_iterations()) << "(per pass)\n"
              << "  seeded delta-v:         " << seededSolution.metrics.totalDeltaV.numerical_value_in(m / s)
              << " m/s, " << (seededSolution.status.isConverged ? "converged" : "not converged") << ", misses "
              << hermes::mean_elements::describe_goal_errors(target, seededTransfer->get_final_mean().get_elements()) << "\n";
    for (const std::string& diagnostic : seededSolution.status.diagnostics) {
        std::cout << "    " << diagnostic << "\n";
    }
    for (std::size_t segment = 0; segment < transfer->get_plan().plan.duties.size(); ++segment) {
        std::cout << "  segment " << segment << " duties:      ";
        for (const auto channel : hermes::mean_elements::ALL_CHANNELS) {
            std::cout << hermes::mean_elements::get_channel_name(channel) << " "
                      << transfer->get_plan().plan.duties[segment][static_cast<std::size_t>(channel)].numerical_value_in(one)
                      << "  ";
        }
        std::cout << "\n";
    }

    const State arrival = solution.trajectory.get_final_state();
    hermes::plotting::plot_trajectory(
        solution.trajectory,
        integrator,
        spacecraft,
        outputDir / "mean-elements.png",
        { .title            = "Mean-element targeting (J2, two days)",
          .references       = { propagate_one_orbit(problem.departure, integrator, vehicle, mu),
                                propagate_one_orbit(arrival, integrator, vehicle, mu) },
          .maxArrowFraction = 0.08 }
    );
    plot_mean_elements(transfer->get_plan().predictedHistory, flown, problem.departure.get_epoch(), outputDir / "mean-elements-history.png");
    std::cout << "  plots: mean-elements.png, mean-elements-history.png" << std::endl;
}

} // namespace

int main()
{
    // ---------------------------------------------------------------------------------------------------------------
    // Dynamics and problems
    // ---------------------------------------------------------------------------------------------------------------
    TwoBody eom;
    Integrator integrator;
    integrator.set_equations_of_motion(eom);
    integrator.set_abs_tol(1.0e-10);
    integrator.set_rel_tol(1.0e-10);
    const Spacecraft spacecraft;
    const Vehicle vehicle{ spacecraft };
    const hermes::DynamicsContext dynamics{ .integrator = integrator, .spacecraft = spacecraft };

    const GravParam mu = get_mu<frames::primary.origin>();

    // A 28.5 deg LEO raised to a higher, slightly more inclined circle, and to an eccentric orbit with a rotated node
    const Elements departureElements{ 7000.0 * km, 0.0 * one, 28.5 * deg, 0.0 * deg, 0.0 * deg, 0.0 * deg };
    const Elements circularTarget{ 9000.0 * km, 0.0 * one, 30.0 * deg, 0.0 * deg, 0.0 * deg, 0.0 * deg };
    const Elements eccentricTarget{ 9000.0 * km, 0.1 * one, 30.0 * deg, 10.0 * deg, 90.0 * deg, 0.0 * deg };

    // One problem with practically unlimited impulses and one capping each impulse at 0.25 km/s; both have the same
    // low-thrust acceleration, so every solver can read the propulsion it needs from either
    const hermes::TransferProblem problem{
        .departure  = State{ Cartesian<frames::primary>(departureElements, mu), J2000 },
        .propulsion = { .thrustAcceleration = 2.0e-2 * m / (s * s), .maxImpulseDeltaV = 1.0e3 * km / s },
        .limits     = { .maxDuration = 30.0 * day },
        .mu         = mu,
    };
    hermes::TransferProblem limitedProblem     = problem;
    limitedProblem.propulsion.maxImpulseDeltaV = 0.25 * km / s;

    // ---------------------------------------------------------------------------------------------------------------
    // Cases: each solver brings its own target type and settings
    // ---------------------------------------------------------------------------------------------------------------
    hermes::qlaw::QLawSettings coastingSettings;
    coastingSettings.effectivityThreshold = 0.5 * one;

    const std::vector<ExampleCase> cases = {
        { "Impulsive, unlimited burns",
          "impulsive.png",
          &problem,
          hermes::impulsive::ImpulsiveSolver(circularTarget, { .finalCoast = 1.0 * h }),
          std::nullopt,
          false },
        { "Impulsive, burns limited to 0.25 km/s",
          "impulsive-limited.png",
          &limitedProblem,
          hermes::impulsive::ImpulsiveSolver(circularTarget, { .finalCoast = 1.0 * h }),
          std::nullopt,
          false },
        { "Q-Law (classical)",
          "qlaw-classical.png",
          &problem,
          hermes::qlaw::ClassicalQLawSolver(
              { .semimajorAxis = circularTarget.get_semimajor(),
                .eccentricity  = circularTarget.get_eccentricity(),
                .inclination   = circularTarget.get_inclination() }
          ),
          std::nullopt,
          false },
        { "Q-Law (equinoctial, coasting)",
          "qlaw-equinoctial.png",
          &problem,
          hermes::qlaw::EquinoctialQLawSolver(hermes::qlaw::EquinoctialQLawTarget::build_from_keplerian(eccentricTarget, mu), coastingSettings),
          std::nullopt,
          true },
        { "Edelbaum",
          "edelbaum.png",
          &problem,
          hermes::edelbaum::EdelbaumSolver({ .radius = circularTarget.get_semimajor(), .inclination = circularTarget.get_inclination() }),
          std::nullopt,
          false },
        { "Thrust arcs (+/-30 deg)",
          "thrust-arcs.png",
          &problem,
          hermes::thrust_arcs::ThrustArcSolver(
              { .semimajorAxis  = eccentricTarget.get_semimajor(),
                .eccentricity   = eccentricTarget.get_eccentricity(),
                .inclination    = eccentricTarget.get_inclination(),
                .rightAscension = eccentricTarget.get_right_ascension() }
          ),
          std::nullopt,
          true },

        // Layer 1 -> Layer 2: Sims-Flanagan re-expresses earlier converged solutions (case 0 and case 2), adopts their
        // end states, and closes the mismatches the re-expression leaves with its own local optimiser
        { "Sims-Flanagan 2x6 from impulsive",
          "sims-flanagan-impulsive.png",
          &problem,
          hermes::sims_flanagan::SimsFlanaganSolver(
              {}, { .nSegments = 2, .nSubsegmentsPerSegment = 6, .segmentDirections = { true, false }, .optimizer = build_closure_optimizer() }
          ),
          0,
          false },
        { "Sims-Flanagan 4x20 from Q-Law (classical)",
          "sims-flanagan-qlaw.png",
          &problem,
          hermes::sims_flanagan::SimsFlanaganSolver(
              {}, { .nSegments = 4, .nSubsegmentsPerSegment = 20, .segmentDirections = build_meet_in_the_middle_directions(4), .optimizer = build_closure_optimizer() }
          ),
          2,
          false },
    };

    // ---------------------------------------------------------------------------------------------------------------
    // Solve every case through the same interface
    // ---------------------------------------------------------------------------------------------------------------
    std::vector<hermes::TransferSolution> solutions;
    for (const ExampleCase& exampleCase : cases) {
        // An earlier solution seeds with its trajectory and whether it converged (a converged end state can be adopted)
        const std::optional<hermes::TransferSeed> seed =
            exampleCase.seedCase ? std::optional<hermes::TransferSeed>(solutions[*exampleCase.seedCase]) : std::nullopt;
        solutions.push_back(exampleCase.solver.solve(*exampleCase.problem, dynamics, seed));
    }

    // Solver-specific results are still available alongside the shared ones
    const auto* edelbaum = solutions[4].get_native_solution<hermes::edelbaum::EdelbaumTransfer>();
    std::cout << "Edelbaum analytic delta-v: " << edelbaum->get_solution().get_delta_v() << "\n";
    for (std::size_t ii = 0; ii < cases.size(); ++ii) {
        for (const std::string& diagnostic : solutions[ii].status.diagnostics) {
            std::cout << cases[ii].label << ": " << diagnostic << "\n";
        }
    }

    // ---------------------------------------------------------------------------------------------------------------
    // Plots and summary
    // ---------------------------------------------------------------------------------------------------------------
    const StateHistory departureOrbit = propagate_one_orbit(problem.departure, integrator, vehicle, mu);
    const std::vector<StateHistory> circularReferences{
        departureOrbit, propagate_one_orbit(State{ Cartesian<frames::primary>(circularTarget, mu), J2000 }, integrator, vehicle, mu)
    };
    const std::vector<StateHistory> eccentricReferences{
        departureOrbit, propagate_one_orbit(State{ Cartesian<frames::primary>(eccentricTarget, mu), J2000 }, integrator, vehicle, mu)
    };

    const std::filesystem::path outputDir = std::filesystem::path(_HERMES_ROOT_) / "results" / "transfer-solver-examples";
    std::filesystem::create_directories(outputDir);
    for (std::size_t ii = 0; ii < cases.size(); ++ii) {
        hermes::plotting::plot_trajectory(
            solutions[ii].trajectory,
            integrator,
            spacecraft,
            outputDir / cases[ii].file,
            { .title = cases[ii].label, .references = cases[ii].isEccentricTarget ? eccentricReferences : circularReferences, .maxArrowFraction = 0.08 }
        );
    }

    std::cout << "\n";
    print_summary(cases, solutions);
    std::cout << "\nPlots written to " << outputDir << std::endl;

    run_ground_track_example();
    run_mean_element_example(outputDir);
    return 0;
}
