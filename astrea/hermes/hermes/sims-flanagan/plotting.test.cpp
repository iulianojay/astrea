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

#include <hermes/sims-flanagan/plotting.hpp>
#include <tests/utilities/sims_flanagan_fixture.hpp>

using namespace astrea;
using namespace hermes;
using namespace hermes::plotting;
using namespace hermes::test_helpers;

using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::min;
using mp_units::si::unit_symbols::s;

class PlottingTest : public SimsFlanaganFixture {
  public:
    const Time segmentDuration = 30.0 * min;

    const DeltaV departure{ 0.02 * km / s, 0.0 * km / s, 0.0 * km / s };
    const DeltaV internal{ 0.0 * km / s, 0.01 * km / s, 0.0 * km / s };
    const DeltaV junction{ 0.0 * km / s, 0.0 * km / s, -0.01 * km / s };

    // Segment 0 has one non-zero internal burn, segment 1 has none; the arrival burn is zero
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

    // Seed for the backward segment that makes the junction continuous
    State continuous_seed()
    {
        Trajectory forwardOnly(settings(leo()));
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
};


int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}


TEST_F(PlottingTest, BurnArrowsSitAtTheirNodesAndSkipZeroBurns)
{
    Trajectory trajectory(settings(continuous_seed()));
    const TrajectoryPlotData data = build_plot_data(trajectory, integrator, vehicle);

    const auto& segments = trajectory.get_segments();
    ASSERT_EQ(data.burns.size(), 3);

    EXPECT_EQ(data.burns[0].location, BurnLocation::DEPARTURE);
    EXPECT_EQ(data.burns[0].segmentIndex, 0);
    EXPECT_LT((data.burns[0].position - leoCartesian.get_position()).norm(), POSITION_TOL);
    EXPECT_EQ(data.burns[0].deltaV.get_x(), departure.get_dx());

    EXPECT_EQ(data.burns[1].location, BurnLocation::INTERNAL);
    EXPECT_EQ(data.burns[1].segmentIndex, 0);
    const auto internalNode = segments[0].get_subsegments()[2].get_initial_node().get_state_in().get_cartesian().get_position();
    EXPECT_LT((data.burns[1].position - internalNode).norm(), POSITION_TOL);
    EXPECT_EQ(data.burns[1].deltaV.get_y(), internal.get_dy());

    EXPECT_EQ(data.burns[2].location, BurnLocation::JUNCTION);
    EXPECT_EQ(data.burns[2].segmentIndex, 0);
    const auto junctionNode = segments[0].get_final_node().get_state_in().get_cartesian().get_position();
    EXPECT_LT((data.burns[2].position - junctionNode).norm(), POSITION_TOL);
    EXPECT_EQ(data.burns[2].deltaV.get_z(), junction.get_dz());
}

TEST_F(PlottingTest, SegmentTracesCoverEveryNode)
{
    Trajectory trajectory(settings(continuous_seed()));
    const TrajectoryPlotData data = build_plot_data(trajectory, integrator, vehicle);

    ASSERT_EQ(data.segments.size(), 2);
    EXPECT_TRUE(data.segments[0].isForward);
    EXPECT_FALSE(data.segments[1].isForward);
    for (const auto& trace : data.segments) {
        ASSERT_EQ(trace.nodes.size(), 4);
        ASSERT_GT(trace.history.size(), trace.nodes.size());
        EXPECT_LT((trace.history.first().get_position() - trace.nodes.front()).norm(), POSITION_TOL);
        EXPECT_LT((trace.history.last().get_position() - trace.nodes.back()).norm(), POSITION_TOL);
    }
}

TEST_F(PlottingTest, OnlyMismatchedJunctionsAreReportedAsGaps)
{
    Trajectory continuous(settings(continuous_seed()));
    EXPECT_TRUE(build_plot_data(continuous, integrator, vehicle).gaps.empty());

    const State seed  = continuous_seed();
    const auto offset = astro::RadiusVector<astro::frames::primary>{ 50.0 * km, 0.0 * km, 0.0 * km };
    Trajectory broken(settings(State(astro::State{ seed.get_cartesian() + offset, seed.get_state().get_epoch() })));
    const TrajectoryPlotData data = build_plot_data(broken, integrator, vehicle);

    ASSERT_EQ(data.gaps.size(), 1);
    EXPECT_EQ(data.gaps[0].segmentIndex, 0);
    EXPECT_GT((data.gaps[0].to - data.gaps[0].from).norm(), 10.0 * km);
}
