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

#include <hermes/qlaw/QLawSolver.hpp>
#include <hermes/sims-flanagan/SimsFlanaganSolver.hpp>
#include <hermes/solver/TransferSolver.hpp>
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
    EXPECT_FALSE(solution.get_native_solution<SimsFlanaganSolution>()->isOptimized);
    EXPECT_LT(solution.metrics.totalDeltaV, 1.0e-9 * km / s);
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

TEST_F(SimsFlanaganSolverTest, OptimizerReceivesTheReExpressedDecisionVector)
{
    std::size_t calls = 0;
    const SimsFlanaganOptimizer identity = [&calls](const SimsFlanaganProblem& problem, const DoubleVector& initialGuess) {
        ++calls;
        EXPECT_EQ(initialGuess.size(), problem.get_nx());
        return initialGuess;
    };

    const astro::State arrival     = coast(2.0 * h);
    const TransferProblem problem  = build_problem();
    const DynamicsContext dynamics = build_dynamics();
    const TransferSolver plain = SimsFlanaganSolver({ .arrival = arrival }, { .nSegments = 2, .nSubsegmentsPerSegment = 6 });
    const TransferSolver optimized =
        SimsFlanaganSolver({ .arrival = arrival }, { .nSegments = 2, .nSubsegmentsPerSegment = 6, .optimizer = identity });

    const TransferSolution plainSolution = plain.solve(problem, dynamics, std::nullopt, { .checkRoundTrip = false });
    const TransferSolution optimizedSolution = optimized.solve(problem, dynamics, std::nullopt, { .checkRoundTrip = false });

    // An optimiser that changes nothing reproduces the plain re-expression
    EXPECT_EQ(calls, 1);
    EXPECT_TRUE(optimizedSolution.get_native_solution<SimsFlanaganSolution>()->isOptimized);
    expect_states_near(State(optimizedSolution.trajectory.get_final_state()), State(plainSolution.trajectory.get_final_state()));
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
