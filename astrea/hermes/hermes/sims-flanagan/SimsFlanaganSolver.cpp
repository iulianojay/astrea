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

#include <hermes/sims-flanagan/SimsFlanaganSolver.hpp>

#include <algorithm>
#include <format>
#include <stdexcept>
#include <utility>

#include <mp-units/math.h>

#include <hermes/sims-flanagan/transforms.hpp>

namespace astrea {
namespace hermes {
namespace sims_flanagan {

using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::s;

namespace {

using PrimaryCartesian = astro::Cartesian<astro::frames::primary>;

/**
 * @brief Build a ballistic first guess: the departure state coasting until the arrival epoch
 *
 * @param departure The departure state
 * @param arrivalEpoch When the transfer must arrive
 * @param dynamics The dynamics to coast with
 * @return hermes::Trajectory One ballistic arc from the departure to the arrival epoch
 */
hermes::Trajectory build_ballistic_seed(const astro::State& departure, const astro::Date& arrivalEpoch, const DynamicsContext& dynamics)
{
    const astro::State coasted = dynamics.integrator.propagate_no_storage(
        departure, arrivalEpoch - departure.get_epoch(), astro::Vehicle(dynamics.spacecraft)
    );
    Arc arc{ .initialState  = departure,
             .finalState    = coasted,
             .control       = ArcControl::BALLISTIC,
             .segment       = 0,
             .direction     = PropagationDirection::FORWARD,
             .thrustProfile = astro::ThrustProfile() };
    return hermes::Trajectory({ std::move(arc) }, {}, { .source = "sims-flanagan", .description = "Ballistic first guess" });
}

/**
 * @brief Build the optimisation problem around a re-expressed trajectory, with bounds from the seed's extremes
 *
 * @param seed The trajectory the model was re-expressed from; its boundary states set the position and velocity bounds
 * @param problem The transfer problem (departure, impulse limit and gravitational parameter)
 * @param arrival The required post-arrival-burn state
 * @param settings The solver settings (segment layout and bounds margin)
 * @param dynamics The dynamics the problem propagates with
 * @return SimsFlanaganProblem The optimisation problem
 * @throws std::invalid_argument If the segment layout is invalid (see SimsFlanaganProblem)
 */
SimsFlanaganProblem build_optimization_problem(
    const hermes::Trajectory& seed,
    const TransferProblem& problem,
    const astro::State& arrival,
    const SimsFlanaganSolverSettings& settings,
    const DynamicsContext& dynamics
)
{
    // The seed's largest position and velocity components, scaled by the margin, bound every segment seed state
    Distance largestPosition = Distance::zero();
    Velocity largestVelocity = Velocity::zero();
    for (const Arc& arc : seed.get_arcs()) {
        for (const astro::State* state : { &arc.initialState, &arc.finalState }) {
            const PrimaryCartesian cartesian = state->in_element_set<PrimaryCartesian>();
            largestPosition                  = std::max(largestPosition, cartesian.get_position().norm());
            largestVelocity                  = std::max(largestVelocity, cartesian.get_velocity().norm());
        }
    }

    const Time segmentDuration = seed.get_duration() / static_cast<double>(settings.nSegments);
    return SimsFlanaganProblem(
        SimsFlanaganSettings{
            .epoch                  = problem.departure.get_epoch(),
            .nSegments              = settings.nSegments,
            .nSubsegmentsPerSegment = settings.nSubsegmentsPerSegment,
            .maxFlightTime          = settings.boundsMargin * segmentDuration,
            .minPosition            = -settings.boundsMargin * largestPosition,
            .maxPosition            = settings.boundsMargin * largestPosition,
            .minVelocity            = -settings.boundsMargin * largestVelocity,
            .maxVelocity            = settings.boundsMargin * largestVelocity,
            .maxDeltaV              = *problem.propulsion.maxImpulseDeltaV,
            .integrator             = dynamics.integrator,
            .vehicle                = astro::Vehicle(dynamics.spacecraft),
            .initialCartesian       = problem.departure.in_element_set<PrimaryCartesian>(),
            .targetCartesian        = arrival.in_element_set<PrimaryCartesian>(),
            .segmentDirections      = settings.segmentDirections.empty() ? std::vector<bool>(settings.nSegments, true) :
                                                                           settings.segmentDirections,
            .initialBurn            = std::nullopt,
            .finalBurn              = std::nullopt,
        }
    );
}

} // namespace

SimsFlanaganSolver::SimsFlanaganSolver(const Target& target, const SimsFlanaganSolverSettings& settings) :
    _target(target),
    _settings(settings)
{
}

std::string SimsFlanaganSolver::get_name() const
{
    return std::format("Sims-Flanagan {}x{}", _settings.nSegments, _settings.nSubsegmentsPerSegment);
}

ValidationReport SimsFlanaganSolver::validate(const TransferProblem& problem) const
{
    ValidationReport report;
    if (_settings.nSegments == 0) { report.add_issue("Sims-Flanagan needs at least one segment"); }
    if (_settings.nSubsegmentsPerSegment == 0) {
        report.add_issue("Sims-Flanagan needs at least one subsegment per segment");
    }
    if (!_settings.segmentDirections.empty() && _settings.segmentDirections.size() != _settings.nSegments) {
        report.add_issue(
            std::format(
                "Sims-Flanagan has {} segments but {} segment directions",
                _settings.nSegments,
                _settings.segmentDirections.size()
            )
        );
    }
    if (_settings.positionTolerance <= Distance::zero() || _settings.velocityTolerance <= Velocity::zero()) {
        report.add_issue("The Sims-Flanagan continuity tolerances must be positive");
    }
    if (_settings.boundsMargin < 1.0) { report.add_issue("The Sims-Flanagan bounds margin must be at least 1"); }
    if (_target.arrival && _target.arrival->get_epoch() <= problem.departure.get_epoch()) {
        report.add_issue("The Sims-Flanagan arrival must come after the departure");
    }
    return report;
}

TransferSolution
    SimsFlanaganSolver::solve(const TransferProblem& problem, const DynamicsContext& dynamics, const std::optional<TransferSeed>& seed) const
{
    // The end state: the explicit target, or the end of a converged seed (an unconverged seed never reached its target)
    std::optional<astro::State> arrival = _target.arrival;
    if (!arrival && seed && seed->isConverged) { arrival = seed->trajectory.get_final_state(); }
    if (!arrival) {
        throw std::invalid_argument(
            "Sims-Flanagan needs a target end state: set the target arrival, or seed it with a converged solution "
            "whose end state "
            "it can adopt."
        );
    }

    // Forward transform: re-express the seed (or a ballistic first guess to the arrival epoch) on the segment grid
    const hermes::Trajectory start =
        seed ? seed->trajectory : build_ballistic_seed(problem.departure, arrival->get_epoch(), dynamics);
    sims_flanagan::Trajectory model = convert_from_trajectory(
        start,
        _settings.nSegments,
        _settings.nSubsegmentsPerSegment,
        dynamics.integrator,
        dynamics.spacecraft,
        _settings.segmentDirections
    );

    // Optimise the decision vector when an optimiser is available
    if (_settings.optimizer) {
        const SimsFlanaganProblem optimizationProblem = build_optimization_problem(start, problem, *arrival, _settings, dynamics);
        const DoubleVector improved = (*_settings.optimizer)(optimizationProblem, optimizationProblem.encode_trajectory(model));
        model = optimizationProblem.decode_decision_vector(improved);
    }

    // Evaluate: propagate every segment and measure the mismatches it leaves
    astro::Vehicle vehicle(dynamics.spacecraft);
    model.propagate(dynamics.integrator, vehicle);
    const ContinuityViolations junctions = compute_continuity_violations(model);
    const ContinuityViolations boundaries =
        compute_boundary_violations(model, problem.departure.in_element_set<PrimaryCartesian>(), arrival->in_element_set<PrimaryCartesian>());

    const Distance positionMismatch = junctions.positionViolation + boundaries.positionViolation;
    const Velocity velocityMismatch = junctions.velocityViolation + boundaries.velocityViolation;
    SolutionStatus status{ .isConverged = positionMismatch <= _settings.positionTolerance &&
                                          velocityMismatch <= _settings.velocityTolerance,
                           .isWithinLimits = true,
                           .diagnostics    = {} };
    if (!status.isConverged) {
        status.diagnostics.push_back(
            std::format(
                "Sims-Flanagan mismatches of {:.3f} km and {:.6f} km/s exceed the {:.3f} km and {:.6f} km/s tolerances",
                positionMismatch.numerical_value_in(km),
                velocityMismatch.numerical_value_in(km / s),
                _settings.positionTolerance.numerical_value_in(km),
                _settings.velocityTolerance.numerical_value_in(km / s)
            )
        );
    }

    hermes::Trajectory trajectory = convert_to_trajectory(model, get_name());
    return TransferSolution{ .trajectory = std::move(trajectory),
                             .status     = std::move(status),
                             .metrics    = {},
                             .native     = SimsFlanaganSolution{ .trajectory  = std::move(model),
                                                                 .junctions   = junctions,
                                                                 .boundaries  = boundaries,
                                                                 .isOptimized = _settings.optimizer.has_value() } };
}

} // namespace sims_flanagan
} // namespace hermes
} // namespace astrea
