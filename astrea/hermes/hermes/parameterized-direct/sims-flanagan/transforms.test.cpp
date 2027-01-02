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

#include <hermes/analytic-heuristic/impulsive/planning.hpp>
#include <hermes/parameterized-direct/sims-flanagan/calculations.hpp>
#include <hermes/parameterized-direct/sims-flanagan/transforms.hpp>
#include <hermes/trajectory/propagation.hpp>
#include <tests/utilities/sims_flanagan_fixture.hpp>

using namespace astrea;
using namespace hermes::sims_flanagan;
using namespace hermes::test_helpers;

using mp_units::one;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::min;
using mp_units::si::unit_symbols::s;

/**
 * @brief Fixture for the Sims-Flanagan transform tests
 */
class TransformsTest : public SimsFlanaganFixture {
  public:
    const Time segmentDuration         = 30.0 * min;      //!< The duration of each segment
    const std::vector<bool> directions = { true, false }; //!< Forward then backward segments
    const Velocity UNLIMITED_DELTA_V   = 1.0e3 * km / s;  //!< A delta-v bound that never limits a burn

    const DeltaV departure{ 0.02 * km / s, 0.0 * km / s, 0.0 * km / s }; //!< The departure burn
    const DeltaV internal{ 0.0 * km / s, 0.01 * km / s, 0.0 * km / s };  //!< The burn used at internal nodes
    const DeltaV junction{ 0.0 * km / s, 0.0 * km / s, -0.01 * km / s }; //!< The junction burn
    const DeltaV arrival{ -0.005 * km / s, 0.0 * km / s, 0.0 * km / s }; //!< The arrival burn

    /**
     * @brief Check that a propagated re-expression stays on the trajectory it came from: every node lies on it and the
     * segments meet at the junctions
     *
     * @param resampled The propagated Sims-Flanagan re-expression
     * @param shared The trajectory it was re-expressed from
     */
    void expect_nodes_on_shared_trajectory(const Trajectory& resampled, const hermes::Trajectory& shared)
    {
        for (const auto& segment : resampled.get_segments()) {
            for (const auto& subsegment : segment.get_subsegments()) {
                for (const State& node :
                     { subsegment.get_initial_node().get_state_in(), subsegment.get_final_node().get_state_in() }) {
                    const astro::State onShared =
                        hermes::get_state_at_epoch(shared, node.get_state().get_epoch(), integrator, spacecraft);
                    EXPECT_LT((node.get_cartesian().get_position() - onShared.get_position()).norm(), POSITION_TOL);
                }
            }
        }

        const ContinuityViolations junctions = compute_continuity_violations(resampled);
        EXPECT_LT(junctions.positionViolation, POSITION_TOL);
        EXPECT_LT(junctions.velocityViolation, VELOCITY_TOL);
    }

    /**
     * @brief Build and propagate two segments of three subsegments, forward then backward, with a junction gap from an
     * arbitrary backward seed
     *
     * @return Trajectory The propagated Sims-Flanagan trajectory
     */
    Trajectory build_sims_flanagan_trajectory()
    {
        const State backwardSeed(astro::State{ build_circular_orbit(7300.0 * km, 0.55), epoch + 2.0 * segmentDuration });
        Trajectory trajectory(
            TrajectorySettings{
                .segmentSettings = { SegmentSettings{ .nSubsegments = 3,
                                                      .isForward    = true,
                                                      .duration     = segmentDuration,
                                                      .subsegBurns  = { DeltaV{}, internal },
                                                      .seedState    = leo() },
                                     SegmentSettings{ .nSubsegments = 3,
                                                      .isForward    = false,
                                                      .duration     = segmentDuration,
                                                      .subsegBurns  = { internal },
                                                      .seedState    = backwardSeed } },
                .initialBurn     = departure,
                .finalBurn       = arrival,
                .segBurns        = { junction },
            }
        );
        trajectory.propagate(integrator, vehicle);
        return trajectory;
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


TEST_F(TransformsTest, InverseTransformKeepsTheSimsFlanaganStructure)
{
    const Trajectory native         = build_sims_flanagan_trajectory();
    const hermes::Trajectory shared = convert_to_trajectory(native, "test");

    ASSERT_EQ(shared.get_arcs().size(), 6);
    for (std::size_t ii = 0; ii < 6; ++ii) {
        EXPECT_EQ(shared.get_arcs()[ii].segment, ii / 3);
        EXPECT_EQ(shared.get_arcs()[ii].direction, ii < 3 ? hermes::PropagationDirection::FORWARD : hermes::PropagationDirection::BACKWARD);
    }

    // Zero internal burns are dropped: departure, one internal per segment, junction, arrival
    EXPECT_EQ(shared.get_impulses().size(), 5);
    EXPECT_LT(mp_units::abs(shared.get_total_delta_v() - compute_total_delta_v(native).totalDeltaV), 1.0e-12 * km / s);

    // The only defect is the junction gap, and it matches the native continuity measure
    const auto defects    = shared.get_defects();
    const auto continuity = compute_continuity_violations(native);
    for (const auto& defect : defects) {
        if (defect.boundary == 3) {
            EXPECT_LT(mp_units::abs(defect.position - continuity.positionViolation), POSITION_TOL);
            EXPECT_GT(defect.position, 100.0 * km);
        }
        else {
            EXPECT_LT(defect.position, POSITION_TOL);
            EXPECT_LT(defect.velocity, VELOCITY_TOL);
        }
    }

    const hermes::RoundTripReport report = hermes::check_round_trip(shared, integrator, spacecraft);
    for (const auto& residual : report.arcs) {
        EXPECT_LT(residual.position, POSITION_TOL);
    }
}

TEST_F(TransformsTest, ForwardTransformReproducesAMatchingShapeExactly)
{
    const Trajectory native = build_sims_flanagan_trajectory();
    Trajectory rebuilt = convert_from_trajectory(convert_to_trajectory(native), 2, 3, integrator, spacecraft, directions);
    rebuilt.propagate(integrator, vehicle);

    ASSERT_EQ(rebuilt.get_segments().size(), 2);
    for (std::size_t ii = 0; ii < 2; ++ii) {
        const auto& expected = native.get_segments()[ii].get_subsegments();
        const auto& actual   = rebuilt.get_segments()[ii].get_subsegments();
        EXPECT_EQ(rebuilt.get_segments()[ii].is_forward(), directions[ii]);
        for (std::size_t jj = 0; jj < 3; ++jj) {
            expect_states_near(actual[jj].get_initial_node().get_state_in(), expected[jj].get_initial_node().get_state_in());
            expect_states_near(actual[jj].get_final_node().get_state_out(), expected[jj].get_final_node().get_state_out());
        }
    }
    EXPECT_LT(mp_units::abs(compute_total_delta_v(rebuilt).totalDeltaV - compute_total_delta_v(native).totalDeltaV), 1.0e-9 * km / s);

    const auto expectedGap = compute_continuity_violations(native).positionViolation;
    EXPECT_LT(mp_units::abs(compute_continuity_violations(rebuilt).positionViolation - expectedGap), POSITION_TOL);
}

TEST_F(TransformsTest, ForwardTransformKeepsAnImpulsiveSeedContinuous)
{
    using hermes::impulsive::plan_transfer;
    const astro::Keplerian<astro::frames::primary> target{ 9000.0 * km, 0.0 * one, 30.0 * deg,
                                                           0.0 * deg,   0.0 * deg, 0.0 * deg };
    const auto transfer =
        plan_transfer(astro::State{ leoCartesian, epoch }, target, UNLIMITED_DELTA_V, { .finalCoast = 20.0 * min });
    const hermes::Trajectory shared = transfer.convert_to_trajectory();

    // The arrival burn falls between nodes; it is absorbed into the burns of the nodes either side of it
    Trajectory resampled = convert_from_trajectory(shared, 3, 4, integrator, spacecraft, { true, false, false });
    resampled.propagate(integrator, vehicle);
    expect_nodes_on_shared_trajectory(resampled, shared);

    // Splitting a burn across two nodes costs a little more than the single impulse
    const Velocity resampledDeltaV = compute_total_delta_v(resampled).totalDeltaV;
    EXPECT_GT(resampledDeltaV, 0.999 * shared.get_total_delta_v());
    EXPECT_LT(resampledDeltaV, 1.05 * shared.get_total_delta_v());
}

TEST_F(TransformsTest, ForwardTransformKeepsAContinuousThrustSeedContinuous)
{
    // One 40 minute in-track interval inside a 60 minute arc, resampled onto 6 subsegments (10 minute node spacing)
    const Acceleration thrust = 1.0e-5 * km / (s * s);
    const astro::ThrustProfile profile(
        { astro::ThrustInterval{
            .start = epoch + 10.0 * min, .end = epoch + 50.0 * min, .acceleration = thrust, .direction = { 0.0 * one, 1.0 * one, 0.0 * one } } }
    );
    const hermes::Trajectory shared({ build_thrusting_arc(astro::State{ leoCartesian, epoch }, 60.0 * min, profile) });

    Trajectory resampled = convert_from_trajectory(shared, 2, 3, integrator, spacecraft, { true, false });
    resampled.propagate(integrator, vehicle);
    expect_nodes_on_shared_trajectory(resampled, shared);

    // The node burns stand in for the thrust, at about the same cost
    EXPECT_LT(mp_units::abs(compute_total_delta_v(resampled).totalDeltaV - shared.get_thrust_delta_v()), 0.02 * shared.get_thrust_delta_v());
}
