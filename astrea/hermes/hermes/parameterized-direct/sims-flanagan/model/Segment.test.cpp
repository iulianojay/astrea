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

#include <set>
#include <stdexcept>

#include <gtest/gtest.h>

#include <tests/utilities/sims_flanagan_fixture.hpp>

using namespace astrea;
using namespace hermes::sims_flanagan;
using namespace hermes::test_helpers;

using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::min;
using mp_units::si::unit_symbols::s;

/**
 * @brief Fixture for Segment tests
 */
class SegmentTest : public SimsFlanaganFixture {
  public:
    const Time duration = 90.0 * min; //!< The duration of the test segment

    const DeltaV initialBurn{ 0.01 * km / s, 0.0 * km / s, 0.0 * km / s };  //!< The burn at the first node
    const DeltaV burn1{ 0.0 * km / s, 0.02 * km / s, 0.0 * km / s };        //!< The burn at the first internal node
    const DeltaV burn2{ 0.0 * km / s, 0.0 * km / s, -0.015 * km / s };      //!< The burn at the second internal node
    const DeltaV finalBurn{ -0.01 * km / s, 0.005 * km / s, 0.0 * km / s }; //!< The burn at the last node

    /**
     * @brief Build an unpropagated three-subsegment segment with burn1 and burn2 at its internal nodes
     *
     * @param isForward Whether the segment is forward-propagating (true) or backward-propagating (false)
     * @param seed The seed state of the segment
     * @return Segment The unpropagated segment
     */
    Segment build_segment(bool isForward, const State& seed) const
    {
        return Segment(
            SegmentSettings{ .nSubsegments = 3, .isForward = isForward, .duration = duration, .subsegBurns = { burn1, burn2 }, .seedState = seed }
        );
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


TEST_F(SegmentTest, ForwardSegmentAppliesEachBurnOnceAtItsNode)
{
    const State seed = leo();
    Segment segment  = build_segment(true, seed);
    segment.propagate(integrator, vehicle, initialBurn, finalBurn);

    const auto& subsegments = segment.get_subsegments();
    const Time dt           = duration / 3;

    State expected = seed + initialBurn;
    expected       = integrator.propagate_no_storage(expected.get_state(), dt, vehicle);
    expect_states_near(subsegments[0].get_final_node().get_state_in(), expected);

    expected = integrator.propagate_no_storage((expected + burn1).get_state(), dt, vehicle);
    expect_states_near(subsegments[1].get_final_node().get_state_in(), expected);

    expected = integrator.propagate_no_storage((expected + burn2).get_state(), dt, vehicle);
    expect_states_near(segment.get_final_node().get_state_in(), expected);
    expect_states_near(segment.get_final_state(), expected + finalBurn);

    expect_states_near(segment.get_initial_state(), seed);
    for (std::size_t ii = 0; ii + 1 < subsegments.size(); ++ii) {
        expect_states_near(subsegments[ii].get_final_node().get_state_out(), subsegments[ii + 1].get_initial_node().get_state_out());
    }
}

TEST_F(SegmentTest, BackwardSegmentRetracesForwardSegment)
{
    Segment forward = build_segment(true, leo());
    forward.propagate(integrator, vehicle, initialBurn, finalBurn);

    const State backwardSeed = forward.get_final_node().get_state_out();
    Segment backward         = build_segment(false, backwardSeed);
    backward.propagate(integrator, vehicle, initialBurn, finalBurn);

    for (std::size_t ii = 0; ii < 3; ++ii) {
        const auto& fwd = forward.get_subsegments()[ii];
        const auto& bwd = backward.get_subsegments()[ii];
        expect_states_near(bwd.get_initial_node().get_state_in(), fwd.get_initial_node().get_state_in());
        expect_states_near(bwd.get_initial_node().get_state_out(), fwd.get_initial_node().get_state_out());
        expect_states_near(bwd.get_final_node().get_state_in(), fwd.get_final_node().get_state_in());
        expect_states_near(bwd.get_final_node().get_state_out(), fwd.get_final_node().get_state_out());
    }

    // Propagation must not move the seed, so repeated propagation is idempotent
    expect_states_near(backward.get_seed_state(), backwardSeed);
    backward.propagate(integrator, vehicle, initialBurn, finalBurn);
    expect_states_near(backward.get_initial_state(), forward.get_initial_state());
}

TEST_F(SegmentTest, SubsegmentsAndNodesHaveUniqueIds)
{
    Segment segment(SegmentSettings{ .nSubsegments = 4, .isForward = true, .duration = duration, .subsegBurns = {}, .seedState = leo() });

    std::set<std::size_t> subsegmentIds;
    std::set<std::size_t> nodeIds;
    for (const auto& subsegment : segment.get_subsegments()) {
        subsegmentIds.insert(subsegment.get_id());
        nodeIds.insert(subsegment.get_initial_node().get_id());
        nodeIds.insert(subsegment.get_final_node().get_id());
    }
    EXPECT_EQ(subsegmentIds.size(), 4);
    EXPECT_EQ(nodeIds.size(), 8);

    const std::size_t thirdId = segment.get_subsegments()[2].get_id();
    const auto found          = segment.get_subsegment(thirdId);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(&found->get(), &segment.get_subsegments()[2]);
}

TEST_F(SegmentTest, BurnsArePaddedToOnePerInternalNode)
{
    const Segment segment(
        SegmentSettings{ .nSubsegments = 4, .isForward = true, .duration = duration, .subsegBurns = { burn1 }, .seedState = leo() }
    );
    ASSERT_EQ(segment.get_burns().size(), 3);
    EXPECT_EQ(segment.get_burns()[0].get_dy(), burn1.get_dy());
    EXPECT_EQ(segment.get_burns()[2].get_delta_v().norm(), 0.0 * km / s);

    EXPECT_THROW(
        Segment(SegmentSettings{ .nSubsegments = 2, .isForward = true, .duration = duration, .subsegBurns = { burn1, burn2 }, .seedState = leo() }),
        std::invalid_argument
    );
    EXPECT_THROW(Segment(SegmentSettings{ .nSubsegments = 0 }), std::invalid_argument);
}
