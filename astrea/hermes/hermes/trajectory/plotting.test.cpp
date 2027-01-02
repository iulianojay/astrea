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

#include <vector>

#include <gtest/gtest.h>

#include <hermes/parameterized-direct/sims-flanagan/transforms.hpp>
#include <hermes/trajectory/plotting.hpp>
#include <hermes/trajectory/propagation.hpp>
#include <tests/utilities/sims_flanagan_fixture.hpp>

using namespace astrea;
using namespace hermes::plotting;
using namespace hermes::test_helpers;

using hermes::sims_flanagan::DeltaV;
using hermes::sims_flanagan::Segment;
using hermes::sims_flanagan::SegmentSettings;
using hermes::sims_flanagan::TrajectorySettings;

using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::min;
using mp_units::si::unit_symbols::s;

/**
 * @brief Fixture building a two-segment Sims-Flanagan trajectory (forward then backward) for plotting tests
 */
class PlottingTest : public SimsFlanaganFixture {
  public:
    const Time segmentDuration = 30.0 * min; //!< Duration of each segment

    const DeltaV departure{ 0.02 * km / s, 0.0 * km / s, 0.0 * km / s }; //!< Departure burn
    const DeltaV internal{ 0.0 * km / s, 0.01 * km / s, 0.0 * km / s };  //!< Internal burn within segment 0
    const DeltaV junction{ 0.0 * km / s, 0.0 * km / s, -0.01 * km / s }; //!< Burn at the junction between segments

    /**
     * @brief Build the Sims-Flanagan settings: segment 0 has one non-zero internal burn, segment 1 has none, and the
     * arrival burn is zero
     *
     * @param seed1 The seed (final) state of the backward segment 1
     * @return TrajectorySettings The two-segment trajectory settings
     */
    TrajectorySettings settings(const State& seed1) const
    {
        return TrajectorySettings{
            .segmentSettings = { SegmentSettings{ .nSubsegments = 3,
                                                  .isForward    = true,
                                                  .duration     = segmentDuration,
                                                  .subsegBurns  = { DeltaV{}, internal },
                                                  .seedState    = leo() },
                                 SegmentSettings{
                                     .nSubsegments = 3, .isForward = false, .duration = segmentDuration, .subsegBurns = {}, .seedState = seed1 } },
            .initialBurn     = departure,
            .finalBurn       = DeltaV{},
            .segBurns        = { junction },
        };
    }

    /**
     * @brief Compute the seed for the backward segment that makes the junction continuous
     *
     * Flies segment 0 forward, then flies segment 1 forward from its end through the junction burn; the resulting final
     * state, used as the backward seed, propagates back onto the end of segment 0.
     *
     * @return State The seed (final) state for segment 1
     */
    State compute_continuous_backward_seed()
    {
        hermes::sims_flanagan::Trajectory forwardOnly(settings(leo()));
        forwardOnly.propagate(integrator, vehicle);

        Segment second(
            SegmentSettings{ .nSubsegments = 3,
                             .isForward    = true,
                             .duration     = segmentDuration,
                             .subsegBurns  = {},
                             .seedState    = forwardOnly.get_segments()[0].get_final_node().get_state_in() }
        );
        second.propagate(integrator, vehicle, junction);
        return second.get_final_node().get_state_out();
    }

    /**
     * @brief Propagate the Sims-Flanagan trajectory and convert it to the shared trajectory format
     *
     * @param seed1 The seed (final) state of the backward segment 1
     * @return hermes::Trajectory The shared trajectory
     */
    hermes::Trajectory build_shared_trajectory(const State& seed1)
    {
        hermes::sims_flanagan::Trajectory trajectory(settings(seed1));
        trajectory.propagate(integrator, vehicle);
        return hermes::sims_flanagan::convert_to_trajectory(trajectory);
    }
};


/**
 * @brief Run all tests in this file
 *
 * @param argc Argument count
 * @param argv Argument values
 * @return int The gtest result code
 */
int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}


TEST_F(PlottingTest, BurnArrowsSitAtTheirBoundariesAndSkipZeroBurns)
{
    const hermes::Trajectory trajectory = build_shared_trajectory(compute_continuous_backward_seed());
    const TrajectoryPlotData data       = build_plot_data(trajectory, integrator, spacecraft);
    const auto& arcs                    = trajectory.get_arcs();

    ASSERT_EQ(data.burns.size(), 3);

    EXPECT_EQ(data.burns[0].location, BurnLocation::DEPARTURE);
    EXPECT_EQ(data.burns[0].boundary, 0);
    EXPECT_LT((data.burns[0].position - leoCartesian.get_position()).norm(), POSITION_TOL);
    EXPECT_EQ(data.burns[0].deltaV.get_x(), departure.get_dx());

    // The non-zero internal burn sits between the second and third subsegments of segment 0
    EXPECT_EQ(data.burns[1].location, BurnLocation::INTERNAL);
    EXPECT_EQ(data.burns[1].boundary, 2);
    EXPECT_LT((data.burns[1].position - arcs[1].finalState.get_position()).norm(), POSITION_TOL);
    EXPECT_EQ(data.burns[1].deltaV.get_y(), internal.get_dy());

    EXPECT_EQ(data.burns[2].location, BurnLocation::JUNCTION);
    EXPECT_EQ(data.burns[2].boundary, 3);
    EXPECT_LT((data.burns[2].position - arcs[2].finalState.get_position()).norm(), POSITION_TOL);
    EXPECT_EQ(data.burns[2].deltaV.get_z(), junction.get_dz());
}

TEST_F(PlottingTest, SegmentTracesGroupArcsAndCoverEveryBoundary)
{
    const TrajectoryPlotData data =
        build_plot_data(build_shared_trajectory(compute_continuous_backward_seed()), integrator, spacecraft);

    ASSERT_EQ(data.segments.size(), 2);
    EXPECT_TRUE(data.segments[0].isForward);
    EXPECT_FALSE(data.segments[1].isForward);
    for (const auto& trace : data.segments) {
        ASSERT_EQ(trace.histories.size(), 3);
        ASSERT_EQ(trace.nodes.size(), 4);
        for (std::size_t ii = 0; ii < trace.histories.size(); ++ii) {
            EXPECT_LT((trace.histories[ii].first().get_position() - trace.nodes[ii]).norm(), POSITION_TOL);
            EXPECT_LT((trace.histories[ii].last().get_position() - trace.nodes[ii + 1]).norm(), POSITION_TOL);
        }
    }
}

TEST_F(PlottingTest, OnlyMismatchedBoundariesAreReportedAsGaps)
{
    EXPECT_TRUE(
        build_plot_data(build_shared_trajectory(compute_continuous_backward_seed()), integrator, spacecraft).gaps.empty()
    );

    const State seed              = compute_continuous_backward_seed();
    const auto offset             = astro::RadiusVector<astro::frames::primary>{ 50.0 * km, 0.0 * km, 0.0 * km };
    const TrajectoryPlotData data = build_plot_data(
        build_shared_trajectory(State(astro::State{ seed.get_cartesian() + offset, seed.get_state().get_epoch() })), integrator, spacecraft
    );

    ASSERT_EQ(data.gaps.size(), 1);
    EXPECT_EQ(data.gaps[0].boundary, 3);
    EXPECT_GT((data.gaps[0].to - data.gaps[0].from).norm(), 10.0 * km);
}

TEST_F(PlottingTest, ThrustArrowsSitAtIntervalMidpoints)
{
    const astro::ThrustProfile profile(
        {
            astro::ThrustInterval{ .start        = epoch,
                                   .end          = epoch + 10.0 * min,
                                   .acceleration = 1.0e-5 * km / (s * s),
                                   .direction    = { 0.0 * mp_units::one, 1.0 * mp_units::one, 0.0 * mp_units::one } },
            astro::ThrustInterval{ .start        = epoch + 20.0 * min,
                                   .end          = epoch + 30.0 * min,
                                   .acceleration = 2.0e-5 * km / (s * s),
                                   .direction    = { 1.0 * mp_units::one, 0.0 * mp_units::one, 0.0 * mp_units::one } },
        }
    );
    const hermes::Trajectory trajectory({ build_thrusting_arc(astro::State{ leoCartesian, epoch }, 40.0 * min, profile) });
    const TrajectoryPlotData data = build_plot_data(trajectory, integrator, spacecraft);

    ASSERT_EQ(data.thrust.size(), 2);
    const astro::State middle = hermes::get_state_at_epoch(trajectory, epoch + 25.0 * min, integrator, spacecraft);
    EXPECT_LT((data.thrust[1].position - middle.get_position()).norm(), POSITION_TOL);
    EXPECT_EQ(data.thrust[1].acceleration, 2.0e-5 * km / (s * s));

    // The radial direction at the midpoint is along the position vector
    EXPECT_LT((data.thrust[1].direction - middle.get_position().direction()).norm(), 1.0e-9 * mp_units::one);
}
