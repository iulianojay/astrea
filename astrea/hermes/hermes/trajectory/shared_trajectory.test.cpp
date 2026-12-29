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

#include <hermes/trajectory/Trajectory.hpp>
#include <hermes/trajectory/propagation.hpp>
#include <tests/utilities/sims_flanagan_fixture.hpp>

using namespace astrea;
using namespace hermes::test_helpers;

using hermes::Arc;
using hermes::Impulse;
using hermes::ImpulseSide;
using hermes::PropagationDirection;

using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::min;
using mp_units::si::unit_symbols::s;

class SharedTrajectoryTest : public SimsFlanaganFixture {
  public:
    const astro::VelocityVector<astro::frames::primary> departure{ 0.02 * km / s, 0.0 * km / s, 0.0 * km / s };
    const astro::VelocityVector<astro::frames::primary> midcourse{ 0.0 * km / s, 0.01 * km / s, -0.01 * km / s };

    astro::State start() const { return astro::State{ leoCartesian, epoch }; }

    // Departure impulse, a 20 minute forward arc, a midcourse impulse, then a 30 minute backward-computed arc
    std::vector<Arc> arcs()
    {
        const astro::State firstStart  = hermes::apply_delta_v(start(), departure);
        const astro::State firstEnd    = integrator.propagate_no_storage(firstStart, 20.0 * min, vehicle);
        const astro::State secondStart = hermes::apply_delta_v(firstEnd, midcourse);
        const astro::State secondEnd   = integrator.propagate_no_storage(secondStart, 30.0 * min, vehicle);
        return { Arc{ .initialState = firstStart, .finalState = firstEnd },
                 Arc{ .initialState = secondStart, .finalState = secondEnd, .segment = 1, .direction = PropagationDirection::BACKWARD } };
    }

    std::vector<Impulse> impulses(const std::vector<Arc>& arcs) const
    {
        return { Impulse{ .epoch = arcs[1].get_start(), .deltaV = midcourse, .label = "midcourse" },
                 Impulse{ .epoch = epoch, .deltaV = departure, .label = "departure" } };
    }
};


int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}


TEST_F(SharedTrajectoryTest, ConstructionValidatesArcsAndImpulses)
{
    const auto good = arcs();
    const hermes::Trajectory trajectory(good, impulses(good));

    // Impulses are stored in boundary order regardless of input order
    ASSERT_EQ(trajectory.get_impulses().size(), 2);
    EXPECT_EQ(trajectory.get_impulses()[0].label, "departure");
    ASSERT_TRUE(trajectory.get_impulse_at_boundary(1).has_value());
    EXPECT_EQ(trajectory.get_impulse_at_boundary(1)->get().label, "midcourse");
    EXPECT_FALSE(trajectory.get_impulse_at_boundary(2).has_value());

    EXPECT_THROW(hermes::Trajectory({}), std::invalid_argument);
    EXPECT_THROW(hermes::Trajectory({ good[1], good[0] }), std::invalid_argument);
    EXPECT_THROW(hermes::Trajectory(good, { Impulse{ .epoch = epoch + 5.0 * min, .deltaV = midcourse } }), std::invalid_argument);
    EXPECT_THROW(hermes::Trajectory(good, { Impulse{ .epoch = epoch, .deltaV = midcourse }, Impulse{ .epoch = epoch, .deltaV = departure } }), std::invalid_argument);
}

TEST_F(SharedTrajectoryTest, BoundaryStatesAndDefectsAccountForImpulses)
{
    auto parts = arcs();
    const hermes::Trajectory continuous(parts, impulses(parts));

    EXPECT_LT((continuous.get_initial_state().get_position() - start().get_position()).norm(), POSITION_TOL);
    EXPECT_LT((continuous.get_initial_state().get_velocity() - start().get_velocity()).norm(), VELOCITY_TOL);
    EXPECT_LT(mp_units::abs(continuous.get_total_delta_v() - (departure.norm() + midcourse.norm())), 1.0e-12 * km / s);

    ASSERT_EQ(continuous.get_defects().size(), 1);
    EXPECT_LT(continuous.get_defects()[0].position, POSITION_TOL);
    EXPECT_LT(continuous.get_defects()[0].velocity, VELOCITY_TOL);

    // Leaving out the midcourse impulse turns it into a pure velocity defect
    const hermes::Trajectory missingImpulse(parts, { impulses(parts)[1] });
    EXPECT_LT(missingImpulse.get_defects()[0].position, POSITION_TOL);
    EXPECT_LT(mp_units::abs(missingImpulse.get_defects()[0].velocity - midcourse.norm()), VELOCITY_TOL);
}

TEST_F(SharedTrajectoryTest, StateAtPicksTheRequestedSideAndPropagatesInsideArcs)
{
    auto parts = arcs();
    const hermes::Trajectory trajectory(parts, impulses(parts));
    const astro::Date junction = parts[1].get_start();

    const astro::State before = hermes::get_state_at_epoch(trajectory, junction, integrator, vehicle, ImpulseSide::BEFORE);
    const astro::State after = hermes::get_state_at_epoch(trajectory, junction, integrator, vehicle, ImpulseSide::AFTER);
    EXPECT_LT((before.get_velocity() - parts[0].finalState.get_velocity()).norm(), VELOCITY_TOL);
    EXPECT_LT((after.get_velocity() - parts[1].initialState.get_velocity()).norm(), VELOCITY_TOL);

    const astro::State inside   = hermes::get_state_at_epoch(trajectory, epoch + 10.0 * min, integrator, vehicle);
    const astro::State expected = integrator.propagate_no_storage(parts[0].initialState, 10.0 * min, vehicle);
    EXPECT_LT((inside.get_position() - expected.get_position()).norm(), POSITION_TOL);

    EXPECT_THROW(hermes::get_state_at_epoch(trajectory, epoch + 2.0 * trajectory.get_duration(), integrator, vehicle), std::out_of_range);
}

TEST_F(SharedTrajectoryTest, RoundTripFlagsDynamicallyInconsistentArcs)
{
    auto parts = arcs();
    const hermes::RoundTripReport clean = hermes::check_round_trip(hermes::Trajectory(parts, impulses(parts)), integrator, vehicle);
    EXPECT_LT(clean.get_max_position_error(), POSITION_TOL);
    EXPECT_LT(clean.get_max_velocity_error(), VELOCITY_TOL);

    // The second arc is backward, so its residual is measured at its initial state
    const auto offset = astro::RadiusVector<astro::frames::primary>{ 10.0 * km, 0.0 * km, 0.0 * km };
    parts[1].initialState = astro::State{ parts[1].initialState.in_element_set<astro::Cartesian<astro::frames::primary>>() + offset,
                                          parts[1].get_start() };
    const hermes::RoundTripReport tampered =
        hermes::check_round_trip(hermes::Trajectory(parts, impulses(parts)), integrator, vehicle);
    EXPECT_LT(tampered.arcs[0].position, POSITION_TOL);
    EXPECT_LT(mp_units::abs(tampered.arcs[1].position - 10.0 * km), POSITION_TOL);
}
