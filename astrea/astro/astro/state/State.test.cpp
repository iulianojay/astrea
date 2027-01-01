/*
 * The GNU Lesser General Public License (LGPL)
 *
 * Copyright (c) 2025-2026 Jay Iuliano
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 */

#include <gtest/gtest.h>

#include <math/operations.hpp>
#include <units/units.hpp>

#include <astro/state/State.hpp>
#include <astro/state/StateHistory.hpp>
#include <astro/state/attitude/Attitude.hpp>
#include <astro/state/orbital_elements/Cartesian.hpp>
#include <astro/state/orbital_elements/Equinoctial.hpp>
#include <astro/state/orbital_elements/Keplerian.hpp>
#include <astro/state/orbital_elements/OrbitalElements.hpp>
#include <astro/systems/system_utilities.hpp>
#include <astro/time/Date.hpp>

using namespace astrea;
using namespace astro;
using namespace mp_units;
using mp_units::si::unit_symbols::m;
using mp_units::si::unit_symbols::s;

class StateTest : public testing::Test {
  public:
    StateTest() {}

    void SetUp() override { state = State(elements, epoch); }

    State state;
    Date epoch;
    OrbitalElements elements;
    Attitude attitude;
};


int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}


TEST_F(StateTest, DefaultConstructor) { ASSERT_NO_THROW(State()); }

TEST_F(StateTest, Constructor)
{
    State state0(elements, epoch);
    SUCCEED();
}

TEST_F(StateTest, ConstructorWithAttitude)
{
    State state0(elements, epoch, attitude);
    SUCCEED();
}

TEST_F(StateTest, ConstructFromStateHistory)
{
    StateHistory history;
    history.fast_append(state);
    ASSERT_EQ(State(history), state);

    State newState = state;
    history.fast_append(newState);
    ASSERT_ANY_THROW(State{ history });
}

TEST_F(StateTest, Getters)
{
    EXPECT_EQ(state.get_epoch(), epoch);
    EXPECT_EQ(state.get_elements(), elements);
}

TEST_F(StateTest, ConvertInPlace)
{
    state.convert_to_set<Keplerian<frames::earth::icrf>>();
    state.convert_to_set<Equinoctial<frames::earth::icrf>>();
    state.convert_to_set<Cartesian<frames::earth::icrf>>();
}

TEST_F(StateTest, Convert)
{
    state.set_attitude(Attitude());
    state.set_user_defined_state(UserDefinedState());
    state.set_covariance(
        CartesianCovariance<frames::primary>::from_diagonal(
            1.0 * pow<2>(m), 1.0 * pow<2>(m), 1.0 * pow<2>(m), 1.0 * pow<2>(m / s), 1.0 * pow<2>(m / s), 1.0 * pow<2>(m / s)
        )
    );
    state.initialize_stm();

    const State constState = state;
    const State state1     = constState.convert_to_set<Keplerian<frames::earth::icrf>>();
    const State state2     = constState.convert_to_set<Equinoctial<frames::earth::icrf>>();
    const State state3     = constState.convert_to_set<Cartesian<frames::earth::icrf>>();

    EXPECT_TRUE(state1.has_attitude());
    EXPECT_TRUE(state1.has_user_defined_state());
    EXPECT_TRUE(state1.has_covariance());
    EXPECT_TRUE(state1.has_stm());

    EXPECT_TRUE(state2.has_attitude());
    EXPECT_TRUE(state2.has_user_defined_state());
    EXPECT_TRUE(state2.has_covariance());
    EXPECT_TRUE(state2.has_stm());

    EXPECT_TRUE(state3.has_attitude());
    EXPECT_TRUE(state3.has_user_defined_state());
    EXPECT_TRUE(state3.has_covariance());
    EXPECT_TRUE(state3.has_stm());
}

TEST_F(StateTest, Stream) { ASSERT_NO_THROW(std::cout << state); }

TEST_F(StateTest, InterpolatePreservesOptionalMembers)
{
    const Time t0   = 0.0 * s;
    const Time t1   = 10.0 * s;
    const Time tm   = 5.0 * s;
    const Date date = Date("2024-01-01 00:00:00.000");

    State a(elements, date);
    a.set_attitude(Attitude());
    a.set_user_defined_state(UserDefinedState());
    a.set_covariance(
        CartesianCovariance<frames::primary>::from_diagonal(
            1.0 * pow<2>(m), 1.0 * pow<2>(m), 1.0 * pow<2>(m), 1.0 * pow<2>(m / s), 1.0 * pow<2>(m / s), 1.0 * pow<2>(m / s)
        )
    );
    a.initialize_stm();

    State b(elements, date + t1);
    b.set_attitude(Attitude());
    b.set_user_defined_state(UserDefinedState());
    b.set_covariance(
        CartesianCovariance<frames::primary>::from_diagonal(
            2.0 * pow<2>(m), 2.0 * pow<2>(m), 2.0 * pow<2>(m), 2.0 * pow<2>(m / s), 2.0 * pow<2>(m / s), 2.0 * pow<2>(m / s)
        )
    );
    b.initialize_stm();

    const State interpolated = a.interpolate(t0, t1, b, tm);

    EXPECT_TRUE(interpolated.has_attitude());
    EXPECT_TRUE(interpolated.has_user_defined_state());
    EXPECT_TRUE(interpolated.has_covariance());
    EXPECT_TRUE(interpolated.has_stm());
}
