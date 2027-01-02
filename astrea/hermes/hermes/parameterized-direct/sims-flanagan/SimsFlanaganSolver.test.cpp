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

#include <stdexcept>

#include <gtest/gtest.h>

#include <pagmo/algorithm.hpp>
#include <pagmo/algorithms/nlopt.hpp>
#include <pagmo/population.hpp>

#include <hermes/analytic-heuristic/qlaw/QLawSolver.hpp>
#include <hermes/parameterized-direct/sims-flanagan/SimsFlanaganSolver.hpp>
#include <hermes/transfer/TransferSolver.hpp>
#include <tests/utilities/sims_flanagan_fixture.hpp>

using namespace astrea;
using namespace hermes;
using namespace hermes::sims_flanagan;
using namespace hermes::test_helpers;

using mp_units::one;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::h;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::m;
using mp_units::si::unit_symbols::s;

/**
 * @brief A pagmo algorithm that leaves the population unchanged, to check what the solver hands its optimiser
 */
struct KeepPopulation {
    /**
     * @brief Return the population unchanged
     *
     * @param population The population to evolve
     * @return pagmo::population The same population
     */
    pagmo::population evolve(pagmo::population population) const { return population; }

    /**
     * @brief Get the name of the algorithm
     *
     * @return std::string "Keep population"
     */
    std::string get_name() const { return "Keep population"; }
};
/**
 * @brief Fixture with a LEO departure, both kinds of propulsion, and the fixture's dynamics
 */
class SimsFlanaganSolverTest : public SimsFlanaganFixture {
  public:
    /**
     * @brief Build a problem departing from the fixture's LEO state
     *
     * @return TransferProblem The problem
     */
    TransferProblem build_problem() const
    {
        return TransferProblem{ .departure = astro::State{ leoCartesian, epoch },
                                .propulsion = { .thrustAcceleration = 1.0e-2 * m / (s * s), .maxImpulseDeltaV = 1.0 * km / s },
                                .limits = {},
                                .mu     = astro::get_mu<astro::frames::primary.origin>() };
    }

    /**
     * @brief Get the dynamics every solve flies with
     *
     * @return DynamicsContext The fixture's integrator and spacecraft
     */
    DynamicsContext build_dynamics() { return DynamicsContext{ .integrator = integrator, .spacecraft = spacecraft }; }

    /**
     * @brief Coast the departure state for a while, to use as a reachable arrival
     *
     * @param duration How long to coast
     * @return astro::State The coasted state
     */
    astro::State coast(const Time& duration)
    {
        return integrator.propagate_no_storage(astro::State{ leoCartesian, epoch }, duration, vehicle);
    }
};

TEST_F(SimsFlanaganSolverTest, BallisticFirstGuessReachesACoastedArrival)
{
    const TransferSolver solver =
        SimsFlanaganSolver({ .arrival = coast(2.0 * h) }, { .nSegments = 2, .nSubsegmentsPerSegment = 6 });
    const TransferSolution solution = solver.solve(build_problem(), build_dynamics());

    EXPECT_TRUE(solution.status.isConverged);
    EXPECT_EQ(solution.trajectory.get_arcs().size(), 12);
    ASSERT_NE(solution.get_native_solution<SimsFlanaganSolution>(), nullptr);
    EXPECT_FALSE(solution.get_native_solution<SimsFlanaganSolution>()->optimization.has_value());
    EXPECT_LT(solution.metrics.totalDeltaV, 1.0e-6 * km / s); // Lambert round-off only
}

TEST_F(SimsFlanaganSolverTest, LowThrustSeedIsReExpressedAsImpulses)
{
    const TransferProblem problem  = build_problem();
    const DynamicsContext dynamics = build_dynamics();
    const TransferSolver qlawSolver = qlaw::ClassicalQLawSolver({ .semimajorAxis = 7200.0 * km, .eccentricity = 0.0 * one });
    const TransferSolution layer1 = qlawSolver.solve(problem, dynamics, std::nullopt, { .checkRoundTrip = false });

    const TransferSolver sims =
        SimsFlanaganSolver({}, { .nSegments = 2, .nSubsegmentsPerSegment = 20, .segmentDirections = { true, false } });
    ASSERT_TRUE(layer1.status.isConverged);
    const TransferSolution layer2 = sims.solve(problem, dynamics, layer1);

    // The continuous thrust becomes node impulses over the same span
    EXPECT_EQ(layer2.metrics.thrustDeltaV, Velocity::zero());
    EXPECT_GT(layer2.metrics.impulsiveDeltaV, Velocity::zero());
    EXPECT_EQ(layer2.trajectory.get_duration(), layer1.trajectory.get_duration());

    // Lumping leaves mismatches, which the solve reports rather than hides
    const SimsFlanaganSolution* native = layer2.get_native_solution<SimsFlanaganSolution>();
    ASSERT_NE(native, nullptr);
    EXPECT_GT(native->junctions.positionViolation + native->boundaries.positionViolation, Distance::zero());
    EXPECT_EQ(layer2.status.isConverged, layer2.status.diagnostics.empty());
}

TEST_F(SimsFlanaganSolverTest, OptimizerStartsFromTheReExpressedDecisionVector)
{
    const astro::State arrival     = coast(2.0 * h);
    const TransferProblem problem  = build_problem();
    const DynamicsContext dynamics = build_dynamics();
    const TransferSolver plain = SimsFlanaganSolver({ .arrival = arrival }, { .nSegments = 2, .nSubsegmentsPerSegment = 6 });
    const TransferSolver optimized = SimsFlanaganSolver(
        { .arrival = arrival }, { .nSegments = 2, .nSubsegmentsPerSegment = 6, .optimizer = pagmo::algorithm(KeepPopulation{}) }
    );

    const TransferSolution plainSolution = plain.solve(problem, dynamics, std::nullopt, { .checkRoundTrip = false });
    const TransferSolution optimizedSolution = optimized.solve(problem, dynamics, std::nullopt, { .checkRoundTrip = false });

    // An algorithm that keeps the population reproduces the plain re-expression, which it received as its only member
    const auto& optimization = optimizedSolution.get_native_solution<SimsFlanaganSolution>()->optimization;
    ASSERT_TRUE(optimization.has_value());
    EXPECT_EQ(optimization->size(), 1);
    expect_states_near(State(optimizedSolution.trajectory.get_final_state()), State(plainSolution.trajectory.get_final_state()));
}

TEST_F(SimsFlanaganSolverTest, InnerOptimizerClosesTheTrajectory)
{
    const TransferProblem problem  = build_problem();
    const DynamicsContext dynamics = build_dynamics();

    // An arrival 5 m/s off the coast's velocity: the ballistic first guess misses it, and a burn has to close the gap
    const astro::State coasted = coast(1.0 * h);
    const auto cartesian       = coasted.in_element_set<astro::Cartesian<astro::frames::primary>>();
    const auto offset = astro::VelocityVector<astro::frames::primary>{ 0.0 * km / s, 5.0e-3 * km / s, 0.0 * km / s };
    const astro::State arrival{ astro::Cartesian<astro::frames::primary>(cartesian.get_position(), cartesian.get_velocity() + offset),
                                coasted.get_epoch() };

    // One forward segment, so the arrival burn alone can close the arrival gap
    const SimsFlanaganSolverSettings layout{ .nSegments = 1, .nSubsegmentsPerSegment = 6 };
    SimsFlanaganSolverSettings closing = layout;
    pagmo::nlopt bobyqa("bobyqa");
    bobyqa.set_stopval(0.25);
    bobyqa.set_maxeval(5000);
    closing.optimizer           = pagmo::algorithm(bobyqa);
    closing.maxImpulseDeltaV    = 0.1 * km / s;
    closing.closureSearchRadius = 0.1;

    const TransferSolution guessed =
        TransferSolver(SimsFlanaganSolver({ .arrival = arrival }, layout)).solve(problem, dynamics, std::nullopt, { .checkRoundTrip = false });
    const TransferSolution closed =
        TransferSolver(SimsFlanaganSolver({ .arrival = arrival }, closing)).solve(problem, dynamics, std::nullopt, { .checkRoundTrip = false });

    const auto mismatch = [](const TransferSolution& solution) {
        const SimsFlanaganSolution* native = solution.get_native_solution<SimsFlanaganSolution>();
        return native->junctions.velocityViolation + native->boundaries.velocityViolation;
    };
    EXPECT_GT(mismatch(guessed), 4.0e-3 * km / s);
    EXPECT_FALSE(guessed.status.isConverged);

    // The inner optimiser ran on the closure problem and its champion replaced the first guess
    ASSERT_TRUE(closed.get_native_solution<SimsFlanaganSolution>()->optimization.has_value());
    EXPECT_LT(mismatch(closed), 0.8 * mismatch(guessed));
    EXPECT_GT(closed.metrics.impulsiveDeltaV, Velocity::zero());
}

TEST_F(SimsFlanaganSolverTest, NeedsAnEndState)
{
    const TransferProblem problem  = build_problem();
    const DynamicsContext dynamics = build_dynamics();

    // Neither a target arrival nor a seed
    EXPECT_THROW(TransferSolver(SimsFlanaganSolver()).solve(problem, dynamics), std::invalid_argument);

    // An unconverged seed never reached its own target, so its end state cannot be adopted
    TransferProblem shortProblem    = problem;
    shortProblem.limits.maxDuration = 1000.0 * s;
    const TransferSolution stopped  = TransferSolver(qlaw::ClassicalQLawSolver({ .semimajorAxis = 7200.0 * km }))
                                         .solve(shortProblem, dynamics, std::nullopt, { .checkRoundTrip = false });
    ASSERT_FALSE(stopped.status.isConverged);
    EXPECT_THROW(TransferSolver(SimsFlanaganSolver()).solve(problem, dynamics, stopped), std::invalid_argument);

    // A bare trajectory is an unconverged seed unless marked otherwise
    EXPECT_THROW(TransferSolver(SimsFlanaganSolver()).solve(problem, dynamics, TransferSeed(stopped.trajectory)), std::invalid_argument);
    EXPECT_NO_THROW(TransferSolver(SimsFlanaganSolver()).solve(problem, dynamics, TransferSeed(stopped.trajectory, true)));

    // An explicit arrival makes any seed usable
    const TransferSolver withArrival = SimsFlanaganSolver({ .arrival = stopped.trajectory.get_final_state() });
    EXPECT_NO_THROW(withArrival.solve(problem, dynamics, stopped));

    const TransferSolver mismatched = SimsFlanaganSolver({}, { .nSegments = 2, .segmentDirections = { true } });
    EXPECT_FALSE(mismatched.validate(problem).is_valid());
}
