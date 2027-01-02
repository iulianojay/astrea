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
using namespace hermes::test_helpers;

using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::min;
using mp_units::si::unit_symbols::s;

/**
 * @brief Fixture for Trajectory tests
 */
class TrajectoryTest : public SimsFlanaganFixture {
  public:
    const Time segmentDuration = 40.0 * min; //!< The duration of each segment

    const DeltaV initialBurn{ 0.02 * km / s, 0.0 * km / s, 0.0 * km / s }; //!< The departure burn
    const DeltaV finalBurn{ 0.0 * km / s, -0.01 * km / s, 0.0 * km / s };  //!< The arrival burn

    //! The internal node burns of each of the three segments
    const std::vector<std::vector<DeltaV>> internalBurns = {
        { DeltaV{ 0.0 * km / s, 0.01 * km / s, 0.0 * km / s } },
        { DeltaV{ 0.0 * km / s, 0.0 * km / s, 0.01 * km / s } },
        { DeltaV{ -0.01 * km / s, 0.0 * km / s, 0.0 * km / s } },
    };
    //! The burns at the two junctions
    const std::vector<DeltaV> junctionBurns = {
        DeltaV{ 0.005 * km / s, 0.005 * km / s, 0.0 * km / s },
        DeltaV{ 0.0 * km / s, -0.005 * km / s, 0.005 * km / s },
    };

    /**
     * @brief Build and propagate three forward segments, chained so that every junction is continuous by construction
     *
     * @return std::vector<Segment> The propagated reference segments
     */
    std::vector<Segment> build_reference_segments()
    {
        std::vector<Segment> segments;
        State seed = leo();
        for (std::size_t ii = 0; ii < 3; ++ii) {
            Segment segment(
                SegmentSettings{
                    .nSubsegments = 2, .isForward = true, .duration = segmentDuration, .subsegBurns = internalBurns[ii], .seedState = seed }
            );
            segment.propagate(integrator, vehicle, ii == 0 ? initialBurn : junctionBurns[ii - 1], ii == 2 ? finalBurn : junctionBurns[ii]);
            seed = segment.get_final_node().get_state_in();
            segments.push_back(segment);
        }
        return segments;
    }

    /**
     * @brief Build settings that reproduce the reference segments with the given directions
     *
     * Each segment is seeded from the reference node its direction propagates from, so the propagated result should
     * match the reference.
     *
     * @param reference The propagated reference segments
     * @param directions Forward (true) / backward (false) per segment
     * @return TrajectorySettings The settings for the mixed-direction trajectory
     */
    TrajectorySettings build_mixed_direction_settings(const std::vector<Segment>& reference, const std::vector<bool>& directions) const
    {
        TrajectorySettings settings{ .segmentSettings = {}, .initialBurn = initialBurn, .finalBurn = finalBurn, .segBurns = junctionBurns };
        for (std::size_t ii = 0; ii < reference.size(); ++ii) {
            const State seed = directions[ii] ? reference[ii].get_initial_node().get_state_in() :
                                                reference[ii].get_final_node().get_state_out();
            settings.segmentSettings.push_back(
                SegmentSettings{
                    .nSubsegments = 2, .isForward = directions[ii], .duration = segmentDuration, .subsegBurns = internalBurns[ii], .seedState = seed }
            );
        }
        return settings;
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


TEST_F(TrajectoryTest, BallisticAppliesDepartureBurn)
{
    const State seed      = leo();
    const Time propTime   = 3.0 * segmentDuration;
    Trajectory trajectory = Trajectory::ballistic(integrator, vehicle, seed, propTime, 3, 2, initialBurn);

    const State expected = integrator.propagate_no_storage((seed + initialBurn).get_state(), propTime, vehicle);
    expect_states_near(trajectory.get_final_state(), expected);
    expect_states_near(trajectory.get_initial_state(), seed);

    // Re-propagating must reproduce the same arc rather than apply the departure burn a second time
    trajectory.propagate(integrator, vehicle);
    expect_states_near(trajectory.get_final_state(), expected);

    const auto violations = compute_continuity_violations(trajectory);
    EXPECT_LT(violations.positionViolation, POSITION_TOL);
    EXPECT_LT(violations.velocityViolation, VELOCITY_TOL);
}

TEST_F(TrajectoryTest, MixedDirectionSegmentsMeetAtJunctions)
{
    const std::vector<Segment> reference = build_reference_segments();

    for (const auto& directions :
         std::vector<std::vector<bool>>{ { true, true, true }, { true, false, false }, { false, true, false } }) {
        Trajectory trajectory(build_mixed_direction_settings(reference, directions));
        trajectory.propagate(integrator, vehicle);

        const auto violations = compute_continuity_violations(trajectory);
        EXPECT_LT(violations.positionViolation, POSITION_TOL);
        EXPECT_LT(violations.velocityViolation, VELOCITY_TOL);
        expect_states_near(trajectory.get_initial_state(), reference.front().get_initial_state());
        expect_states_near(trajectory.get_final_state(), reference.back().get_final_state());

        const auto boundary = compute_boundary_violations(
            trajectory, reference.front().get_initial_state().get_cartesian(), reference.back().get_final_state().get_cartesian()
        );
        EXPECT_LT(boundary.positionViolation, POSITION_TOL);
        EXPECT_LT(boundary.velocityViolation, VELOCITY_TOL);
    }
}

TEST_F(TrajectoryTest, PerturbedSeedBreaksJunctionContinuity)
{
    const std::vector<Segment> reference = build_reference_segments();
    TrajectorySettings settings          = build_mixed_direction_settings(reference, { true, false, true });

    const auto seed   = settings.segmentSettings[1].seedState;
    const auto offset = astro::RadiusVector<astro::frames::primary>{ 1.0 * km, 0.0 * km, 0.0 * km };
    settings.segmentSettings[1].seedState = State(astro::State{ seed.get_cartesian() + offset, seed.get_state().get_epoch() });

    Trajectory trajectory(settings);
    trajectory.propagate(integrator, vehicle);

    const auto violations = compute_continuity_violations(trajectory);
    EXPECT_GT(violations.positionViolation, 0.5 * km);
}

TEST_F(TrajectoryTest, TotalDeltaVIncludesEveryBurn)
{
    const std::vector<Segment> reference = build_reference_segments();
    const Trajectory trajectory(build_mixed_direction_settings(reference, { true, true, true }));

    Velocity expected = initialBurn.get_delta_v().norm() + finalBurn.get_delta_v().norm();
    for (const auto& burns : internalBurns) {
        for (const auto& burn : burns) {
            expected += burn.get_delta_v().norm();
        }
    }
    for (const auto& burn : junctionBurns) {
        expected += burn.get_delta_v().norm();
    }

    const auto costs = compute_total_delta_v(trajectory);
    EXPECT_LT(mp_units::abs(costs.totalDeltaV - expected), 1.0e-12 * km / s);
    EXPECT_EQ(costs.initialBurnDV, initialBurn.get_delta_v().norm());
    EXPECT_EQ(costs.finalBurnDV, finalBurn.get_delta_v().norm());
}

TEST_F(TrajectoryTest, JunctionBurnsArePaddedToOnePerJunction)
{
    const std::vector<Segment> reference = build_reference_segments();
    EXPECT_EQ(Trajectory(reference).get_burns().size(), 2);
    EXPECT_THROW(Trajectory(reference, initialBurn, finalBurn, { initialBurn, initialBurn, initialBurn }), std::invalid_argument);
}
