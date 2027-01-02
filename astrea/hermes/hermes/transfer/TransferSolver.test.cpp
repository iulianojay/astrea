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
#include <vector>

#include <gtest/gtest.h>

#include <mp-units/math.h>

#include <hermes/analytic-heuristic/edelbaum/EdelbaumSolver.hpp>
#include <hermes/analytic-heuristic/impulsive/ImpulsiveSolver.hpp>
#include <hermes/analytic-heuristic/qlaw/QLawSolver.hpp>
#include <hermes/analytic-heuristic/thrust-arcs/ThrustArcSolver.hpp>
#include <hermes/transfer/TransferSolver.hpp>
#include <tests/utilities/sims_flanagan_fixture.hpp>

using namespace astrea;
using namespace hermes;
using namespace hermes::test_helpers;

using mp_units::one;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::m;
using mp_units::si::unit_symbols::s;

using Elements = astro::Keplerian<astro::frames::primary>;

/**
 * @brief Fixture with one shared problem (a small raise and plane change from LEO) and every Layer 1 solver aimed at it
 */
class TransferSolverTest : public SimsFlanaganFixture {
  public:
    const GravParam mu = astro::get_mu<astro::frames::primary.origin>();

    /**
     * @brief Build the shared problem: a circular 7000 km, 28.5 deg departure with both kinds of propulsion
     *
     * @return TransferProblem The problem
     */
    TransferProblem build_problem() const
    {
        const Elements departure{ 7000.0 * km, 0.0 * one, 28.5 * deg, 0.0 * deg, 0.0 * deg, 0.0 * deg };
        return TransferProblem{ .departure = astro::State{ astro::Cartesian<astro::frames::primary>(departure, mu), epoch },
                                .propulsion = { .thrustAcceleration = 1.0e-2 * m / (s * s), .maxImpulseDeltaV = 1.0 * km / s },
                                .limits = {},
                                .mu     = mu };
    }

    /**
     * @brief Build every Layer 1 solver, each with its own target type, all aimed at a 7300 km, 29 deg circular orbit
     *
     * @return std::vector<TransferSolver> The solvers
     */
    std::vector<TransferSolver> build_solvers() const
    {
        return {
            impulsive::ImpulsiveSolver(Elements{ 7300.0 * km, 0.0 * one, 29.0 * deg, 0.0 * deg, 0.0 * deg, 0.0 * deg }),
            qlaw::ClassicalQLawSolver({ .semimajorAxis = 7300.0 * km, .eccentricity = 0.0 * one, .inclination = 29.0 * deg }),
            qlaw::EquinoctialQLawSolver(
                qlaw::EquinoctialQLawTarget::build_from_keplerian(Elements{ 7300.0 * km, 0.0 * one, 29.0 * deg, 0.0 * deg, 0.0 * deg, 0.0 * deg }, mu)
            ),
            edelbaum::EdelbaumSolver({ .radius = 7300.0 * km, .inclination = 29.0 * deg }),
            thrust_arcs::ThrustArcSolver({ .semimajorAxis = 7300.0 * km, .eccentricity = 0.0 * one, .inclination = 29.0 * deg })
        };
    }

    /**
     * @brief Get the dynamics every solver flies with
     *
     * @return DynamicsContext The fixture's integrator and spacecraft
     */
    DynamicsContext build_dynamics() { return DynamicsContext{ .integrator = integrator, .spacecraft = spacecraft }; }
};

TEST_F(TransferSolverTest, EverySolverRunsThroughTheSameInterface)
{
    const TransferProblem problem  = build_problem();
    const DynamicsContext dynamics = build_dynamics();

    for (const TransferSolver& solver : build_solvers()) {
        SCOPED_TRACE(solver.get_name());
        ASSERT_TRUE(solver.validate(problem).is_valid()) << solver.validate(problem).describe();

        const TransferSolution solution = solver.solve(problem, dynamics);
        EXPECT_TRUE(solution.status.isConverged);
        EXPECT_TRUE(solution.status.isWithinLimits);
        EXPECT_GT(solution.metrics.totalDeltaV, Velocity::zero());
        EXPECT_EQ(solution.metrics.duration, solution.trajectory.get_duration());

        // Every solution is dynamically consistent with the dynamics it was solved with
        ASSERT_TRUE(solution.metrics.roundTrip.has_value());
        EXPECT_LT(solution.metrics.roundTrip->get_max_position_error(), POSITION_TOL);
    }
}

TEST_F(TransferSolverTest, NativeSolutionsAndSolversCanBeRecovered)
{
    const TransferProblem problem = build_problem();
    const TransferSolver solver = qlaw::ClassicalQLawSolver({ .semimajorAxis = 7300.0 * km, .eccentricity = 0.0 * one });

    ASSERT_NE(solver.extract<qlaw::ClassicalQLawSolver>(), nullptr);
    EXPECT_EQ(solver.extract<edelbaum::EdelbaumSolver>(), nullptr);

    // Copies are independent deep copies
    const TransferSolver copy = solver;
    EXPECT_NE(copy.extract<qlaw::ClassicalQLawSolver>(), solver.extract<qlaw::ClassicalQLawSolver>());

    const TransferSolution solution = solver.solve(problem, build_dynamics(), std::nullopt, { .checkRoundTrip = false });
    ASSERT_NE(solution.get_native_solution<qlaw::QLawTransfer>(), nullptr);
    EXPECT_EQ(solution.get_native_solution<edelbaum::EdelbaumTransfer>(), nullptr);
    // The shared trajectory measures its intervals on the nanosecond date grid, so the two agree to rounding
    EXPECT_LT(mp_units::abs(solution.get_native_solution<qlaw::QLawTransfer>()->get_total_delta_v() - solution.metrics.thrustDeltaV), 1.0e-9 * km / s);
    EXPECT_FALSE(solution.metrics.roundTrip.has_value());
}

TEST_F(TransferSolverTest, MissingPropulsionIsReportedAndRejected)
{
    TransferProblem noThrust               = build_problem();
    noThrust.propulsion.thrustAcceleration = std::nullopt;
    TransferProblem noImpulses             = build_problem();
    noImpulses.propulsion.maxImpulseDeltaV = std::nullopt;

    const TransferSolver continuous = edelbaum::EdelbaumSolver({ .radius = 7300.0 * km, .inclination = 29.0 * deg });
    const TransferSolver impulsive =
        impulsive::ImpulsiveSolver(Elements{ 7300.0 * km, 0.0 * one, 29.0 * deg, 0.0 * deg, 0.0 * deg, 0.0 * deg });

    EXPECT_FALSE(continuous.validate(noThrust).is_valid());
    EXPECT_TRUE(continuous.validate(noImpulses).is_valid());
    EXPECT_FALSE(impulsive.validate(noImpulses).is_valid());
    EXPECT_THROW(continuous.solve(noThrust, build_dynamics()), std::invalid_argument);
}

TEST_F(TransferSolverTest, SolverSpecificIssuesAreReported)
{
    const TransferProblem problem = build_problem();

    const TransferSolver nothingTargeted = thrust_arcs::ThrustArcSolver(thrust_arcs::ThrustArcTarget{});
    EXPECT_FALSE(nothingTargeted.validate(problem).is_valid());

    TransferProblem eccentric = problem;
    eccentric.departure       = astro::State{
        astro::Cartesian<astro::frames::primary>(Elements{ 7000.0 * km, 0.1 * one, 28.5 * deg, 0.0 * deg, 0.0 * deg, 0.0 * deg }, mu), epoch
    };
    const TransferSolver edelbaumSolver = edelbaum::EdelbaumSolver({ .radius = 7300.0 * km, .inclination = 29.0 * deg });
    EXPECT_FALSE(edelbaumSolver.validate(eccentric).is_valid());
}

TEST_F(TransferSolverTest, LimitsAndIgnoredSeedsAreReported)
{
    TransferProblem shortProblem    = build_problem();
    shortProblem.limits.maxDuration = 1000.0 * s;
    const DynamicsContext dynamics  = build_dynamics();

    // Edelbaum flies its full analytic duration, which breaks the limit
    const TransferSolver edelbaumSolver = edelbaum::EdelbaumSolver({ .radius = 7300.0 * km, .inclination = 29.0 * deg });
    const TransferSolution tooLong = edelbaumSolver.solve(shortProblem, dynamics, std::nullopt, { .checkRoundTrip = false });
    EXPECT_FALSE(tooLong.status.isWithinLimits);

    // Q-Law stops at the limit instead, unconverged
    const TransferSolver qlawSolver = qlaw::ClassicalQLawSolver({ .semimajorAxis = 7300.0 * km, .eccentricity = 0.0 * one });
    const TransferSolution stopped = qlawSolver.solve(shortProblem, dynamics, std::nullopt, { .checkRoundTrip = false });
    EXPECT_FALSE(stopped.status.isConverged);
    EXPECT_TRUE(stopped.status.isWithinLimits);

    // Layer 1 solvers start from the problem alone and say so when handed a seed
    const TransferSolution seeded = qlawSolver.solve(build_problem(), dynamics, stopped, { .checkRoundTrip = false });
    EXPECT_FALSE(seeded.status.diagnostics.empty());
}
