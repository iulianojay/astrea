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

#include <tests/utilities/sims_flanagan_fixture.hpp>

using namespace astrea;
using namespace hermes::sims_flanagan;
using hermes::DoubleVector;
using namespace hermes::test_helpers;

using mp_units::non_si::day;
using mp_units::si::unit_symbols::h;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::s;

/**
 * @brief Fixture for SimsFlanaganProblem tests
 */
class SimsFlanaganProblemTest : public SimsFlanaganFixture {
  public:
    const DeltaV departureBurn{ -0.1 * km / s, 0.05 * km / s, 0.02 * km / s }; //!< A departure burn to fix or encode

    /**
     * @brief Build problem settings around the LEO state with free departure and arrival burns
     *
     * @param nSegments The number of segments
     * @param nSubsegments The number of subsegments per segment
     * @param directions Forward (true) / backward (false) per segment; empty uses the problem default
     * @return SimsFlanaganSettings Settings whose boundary states are both the LEO state
     */
    SimsFlanaganSettings build_problem_settings(std::size_t nSegments, std::size_t nSubsegments, const std::vector<bool>& directions) const
    {
        return SimsFlanaganSettings{ .epoch                  = epoch,
                                     .nSegments              = nSegments,
                                     .nSubsegmentsPerSegment = nSubsegments,
                                     .maxFlightTime          = 2.0 * h,
                                     .minPosition            = -10000.0 * km,
                                     .maxPosition            = 10000.0 * km,
                                     .minVelocity            = -10.0 * km / s,
                                     .maxVelocity            = 10.0 * km / s,
                                     .maxDeltaV              = 0.5 * km / s,
                                     .integrator             = integrator,
                                     .vehicle                = vehicle,
                                     .initialCartesian       = leoCartesian,
                                     .targetCartesian        = leoCartesian,
                                     .segmentDirections      = directions };
    }
};


/**
 * @brief Run every test in this file
 *
 * @param argc The number of command-line arguments
 * @param argv The command-line arguments, forwarded to GoogleTest
 * @return int Zero if every test passed, non-zero otherwise
 */
int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}


TEST_F(SimsFlanaganProblemTest, DecisionVectorSizeAccountsForFixedBurns)
{
    // Per segment: duration + 6 seed elements + 3 per internal burn; then 3 per junction burn, plus free end burns
    SimsFlanaganSettings settings = build_problem_settings(3, 4, {});
    EXPECT_EQ(SimsFlanaganProblem(settings).get_nx(), 3 * (7 + 3 * 3) + 3 * 2 + 6);

    settings.initialBurn = departureBurn;
    EXPECT_EQ(SimsFlanaganProblem(settings).get_nx(), 3 * (7 + 3 * 3) + 3 * 2 + 3);

    settings.finalBurn = DeltaV{};
    EXPECT_EQ(SimsFlanaganProblem(settings).get_nx(), 3 * (7 + 3 * 3) + 3 * 2);

    EXPECT_EQ(SimsFlanaganProblem(build_problem_settings(1, 1, {})).get_nx(), 7 + 6);
}

TEST_F(SimsFlanaganProblemTest, InvalidShapesThrow)
{
    EXPECT_THROW(SimsFlanaganProblem(build_problem_settings(3, 2, { true, false })), std::invalid_argument);
    EXPECT_THROW(SimsFlanaganProblem(build_problem_settings(0, 2, {})), std::invalid_argument);
    EXPECT_THROW(SimsFlanaganProblem(build_problem_settings(2, 0, {})), std::invalid_argument);

    const SimsFlanaganProblem problem(build_problem_settings(2, 2, {}));
    EXPECT_THROW(problem.decode_decision_vector(DoubleVector(problem.get_nx() - 1, 0.5)), std::invalid_argument);
}

TEST_F(SimsFlanaganProblemTest, DecodePropagateEncodeRoundTrips)
{
    const std::vector<bool> directions = { true, false, true };
    const SimsFlanaganProblem problem(build_problem_settings(3, 3, directions));
    const SimsFlanaganSettings settings = build_problem_settings(3, 3, directions);

    // Seeds on a real orbit so propagation is well behaved; everything else spread over [0, 1]
    const std::vector<double> seed = {
        ((leoCartesian.get_x() - settings.minPosition) / (settings.maxPosition - settings.minPosition)).numerical_value_in(mp_units::one),
        ((leoCartesian.get_y() - settings.minPosition) / (settings.maxPosition - settings.minPosition)).numerical_value_in(mp_units::one),
        ((leoCartesian.get_z() - settings.minPosition) / (settings.maxPosition - settings.minPosition)).numerical_value_in(mp_units::one),
        ((leoCartesian.get_vx() - settings.minVelocity) / (settings.maxVelocity - settings.minVelocity)).numerical_value_in(mp_units::one),
        ((leoCartesian.get_vy() - settings.minVelocity) / (settings.maxVelocity - settings.minVelocity)).numerical_value_in(mp_units::one),
        ((leoCartesian.get_vz() - settings.minVelocity) / (settings.maxVelocity - settings.minVelocity)).numerical_value_in(mp_units::one),
    };
    const std::vector<double> durations = { 0.25, 0.5, 0.375 };

    DoubleVector x(problem.get_nx());
    for (std::size_t ii = 0; ii < x.size(); ++ii) {
        x[ii] = static_cast<double>((ii * 37) % 101) / 100.0;
    }
    for (std::size_t ii = 0; ii < 3; ++ii) {
        const std::size_t idx = ii * (7 + 3 * 2);
        x[idx]                = durations[ii];
        std::copy(seed.begin(), seed.end(), x.begin() + idx + 1);
    }

    Trajectory trajectory = problem.decode_decision_vector(x);

    // Seed epochs chain from the problem epoch; backward segments are seeded at their end
    const Time maxFlightTime            = settings.maxFlightTime;
    const std::vector<Time> seedOffsets = { Time::zero(),
                                            (durations[0] + durations[1]) * maxFlightTime,
                                            (durations[0] + durations[1]) * maxFlightTime };
    for (std::size_t ii = 0; ii < 3; ++ii) {
        const Time offset = trajectory.get_segments()[ii].get_seed_state().get_state().get_epoch() - epoch;
        EXPECT_LT(mp_units::abs(offset - seedOffsets[ii]), EPOCH_TOL) << "segment " << ii;
    }

    trajectory.propagate(integrator, vehicle);
    const DoubleVector encoded = problem.encode_trajectory(trajectory);
    ASSERT_EQ(encoded.size(), x.size());
    for (std::size_t ii = 0; ii < x.size(); ++ii) {
        EXPECT_NEAR(encoded[ii], x[ii], 1.0e-12) << "index " << ii;
    }
}

TEST_F(SimsFlanaganProblemTest, BallisticGuessIsFeasible)
{
    const Time propTime        = 3.0 * h;
    const Trajectory ballistic = Trajectory::ballistic(integrator, vehicle, leo(), propTime, 3, 2, departureBurn);

    // Identical whether the departure burn is a decision variable or fixed up front, and for any segment directions
    for (const bool fixDepartureBurn : { false, true }) {
        for (const auto& directions : std::vector<std::vector<bool>>{ { true, true, true }, {}, { false, true, false } }) {
            SimsFlanaganSettings settings = build_problem_settings(3, 2, directions);
            settings.targetCartesian      = ballistic.get_final_state().get_cartesian();
            if (fixDepartureBurn) { settings.initialBurn = departureBurn; }
            const SimsFlanaganProblem problem(settings);

            const DoubleVector f = problem.fitness(problem.encode_trajectory(ballistic));
            ASSERT_EQ(f.size(), problem.get_nobj());
            EXPECT_LT(f[0] * km, POSITION_TOL);
            EXPECT_LT(f[1] * km / s, VELOCITY_TOL);
            EXPECT_LT(mp_units::abs(f[2] * km / s - departureBurn.get_delta_v().norm()), 1.0e-12 * km / s);
            EXPECT_LT(mp_units::abs(f[3] * day - propTime), EPOCH_TOL);
        }
    }
}
