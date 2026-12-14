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

#include "astro/astro.fwd.hpp"
#include <gtest/gtest.h>

#include <ostream>
#include <string>

#include <math/operations.hpp>
#include <units/units.hpp>

#include <astro/platforms/Vehicle.hpp>
#include <astro/propagation/equations_of_motion/EquationsOfMotion.hpp>
#include <astro/propagation/equations_of_motion/TwoBody.hpp>
#include <astro/propagation/force_models/ForceModel.hpp>
#include <astro/propagation/force_models/Perturbation.hpp>
#include <astro/state/State.hpp>
#include <astro/state/attitude/Attitude.hpp>
#include <astro/state/dynamics/StateTransitionMatrix.hpp>
#include <astro/state/orbital_elements/Cartesian.hpp>
#include <astro/state/orbital_elements/OrbitalElements.hpp>
#include <astro/systems/system_utilities.hpp>
#include <astro/time/Date.hpp>
#include <tests/utilities/orbit_presets.hpp>

using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::m;
using mp_units::si::unit_symbols::N;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;

using namespace astrea;
using namespace astro;

namespace {

struct MockUserDefinedStatePartialPayload {
    std::vector<double> values{ 0.0, 0.0 };

    std::vector<double> force_to_double_vector() const { return values; }

    MockUserDefinedStatePartialPayload operator+(const MockUserDefinedStatePartialPayload& other) const
    {
        return { { values[0] + other.values[0], values[1] + other.values[1] } };
    }

    MockUserDefinedStatePartialPayload& operator+=(const MockUserDefinedStatePartialPayload& other)
    {
        values[0] += other.values[0];
        values[1] += other.values[1];
        return *this;
    }

    MockUserDefinedStatePartialPayload operator-(const MockUserDefinedStatePartialPayload& other) const
    {
        return { { values[0] - other.values[0], values[1] - other.values[1] } };
    }

    MockUserDefinedStatePartialPayload& operator-=(const MockUserDefinedStatePartialPayload& other)
    {
        values[0] -= other.values[0];
        values[1] -= other.values[1];
        return *this;
    }

    MockUserDefinedStatePartialPayload operator*(const Unitless&) const { return *this; }
    MockUserDefinedStatePartialPayload& operator*=(const Unitless&) { return *this; }
    MockUserDefinedStatePartialPayload operator/(const Unitless&) const { return *this; }
    MockUserDefinedStatePartialPayload& operator/=(const Unitless&) { return *this; }

    bool operator==(const MockUserDefinedStatePartialPayload& other) const { return values == other.values; }

    friend std::ostream& operator<<(std::ostream& os, const MockUserDefinedStatePartialPayload& payload)
    {
        os << "MockUserDefinedStatePartialPayload(" << payload.values[0] << ", " << payload.values[1] << ")";
        return os;
    }
};

struct MockUserDefinedStatePayload {
    std::vector<double> values{ 1.0, 2.0 };

    std::vector<double> force_to_double_vector() const { return values; }

    MockUserDefinedStatePayload operator+(const MockUserDefinedStatePayload& other) const
    {
        return { { values[0] + other.values[0], values[1] + other.values[1] } };
    }

    MockUserDefinedStatePayload& operator+=(const MockUserDefinedStatePayload& other)
    {
        values[0] += other.values[0];
        values[1] += other.values[1];
        return *this;
    }

    MockUserDefinedStatePayload operator-(const MockUserDefinedStatePayload& other) const
    {
        return { { values[0] - other.values[0], values[1] - other.values[1] } };
    }

    MockUserDefinedStatePayload& operator-=(const MockUserDefinedStatePayload& other)
    {
        values[0] -= other.values[0];
        values[1] -= other.values[1];
        return *this;
    }

    MockUserDefinedStatePayload operator*(const Unitless&) const { return *this; }
    MockUserDefinedStatePayload& operator*=(const Unitless&) { return *this; }
    MockUserDefinedStatePayload operator/(const Unitless&) const { return *this; }
    MockUserDefinedStatePayload& operator/=(const Unitless&) { return *this; }

    MockUserDefinedStatePartialPayload operator/(const Time&) const { return { { 100.0, 200.0 } }; }

    bool operator==(const MockUserDefinedStatePayload& other) const { return values == other.values; }

    friend std::ostream& operator<<(std::ostream& os, const MockUserDefinedStatePayload& payload)
    {
        os << "MockUserDefinedStatePayload(" << payload.values[0] << ", " << payload.values[1] << ")";
        return os;
    }
};

} // namespace

/**
 * @brief Mock implementation of EquationsOfMotion for testing purposes.
 */
class MockEquationsOfMotion : public EquationsOfMotion {
  public:
    MockEquationsOfMotion() = default;
    MockEquationsOfMotion(const ForceModel& forces) :
        EquationsOfMotion(forces)
    {
    }

    // Implementation of pure virtual methods
    OrbitalElementPartials compute_dynamics(
        const State& state,
        const Vehicle& vehicle,
        const ForceVector<frames::primary>& perts,
        const ForceVector<frames::primary>& control
    ) const override
    {
        // Return simple mock dynamics (zero acceleration for testing)
        return CartesianPartial<frames::earth::icrf>(
            0.0 * km / s, 0.0 * km / s, 0.0 * km / s, 0.0 * km / (s * s), 0.0 * km / (s * s), 0.0 * km / (s * s)
        );
    }

    constexpr std::size_t get_expected_set_id() const override
    {
        return OrbitalElements::get_set_id<Cartesian<frames::primary>>();
    }

    std::unique_ptr<EquationsOfMotion> clone() const override { return std::make_unique<MockEquationsOfMotion>(*this); }
};

class OverrideUdsEquationsOfMotion final : public MockEquationsOfMotion {
  public:
    using MockEquationsOfMotion::MockEquationsOfMotion;

    UserDefinedStatePartial
        compute_user_defined_state_partials(const State&, const Vehicle&, const Perturbation&, const Perturbation&) const override
    {
        return UserDefinedStatePartial(MockUserDefinedStatePartialPayload{ .values = { 9.0, 7.0 } });
    }

    std::unique_ptr<EquationsOfMotion> clone() const override
    {
        return std::make_unique<OverrideUdsEquationsOfMotion>(*this);
    }
};

class EquationsOfMotionTest : public testing::Test {
  public:
    EquationsOfMotionTest() {}

    void SetUp() override
    {
        // Set up test state with basic Cartesian<frames::primary> elements
        cart  = make_orbit_preset<Cartesian<frames::primary>>(OrbitPreset::LEO, get_mu<frames::primary.origin>());
        state = State(cart, epoch);

        covariance = CartesianCovariance<frames::primary>(
            1.0e-2 * pow<2>(km),
            0.0 * pow<2>(km),
            0.0 * pow<2>(km),
            2.0e-6 * pow<2>(km) / s,
            0.0 * pow<2>(km) / s,
            0.0 * pow<2>(km) / s,
            0.0 * pow<2>(km),
            1.0e-2 * pow<2>(km),
            0.0 * pow<2>(km),
            0.0 * pow<2>(km) / s,
            2.0e-6 * pow<2>(km) / s,
            0.0 * pow<2>(km) / s,
            0.0 * pow<2>(km),
            0.0 * pow<2>(km),
            1.0e-2 * pow<2>(km),
            0.0 * pow<2>(km) / s,
            0.0 * pow<2>(km) / s,
            2.0e-6 * pow<2>(km) / s,
            2.0e-6 * pow<2>(km) / s,
            0.0 * pow<2>(km) / s,
            0.0 * pow<2>(km) / s,
            1.0e-8 * pow<2>(km / s),
            0.0 * pow<2>(km / s),
            0.0 * pow<2>(km / s),
            0.0 * pow<2>(km) / s,
            2.0e-6 * pow<2>(km) / s,
            0.0 * pow<2>(km) / s,
            0.0 * pow<2>(km / s),
            1.0e-8 * pow<2>(km / s),
            0.0 * pow<2>(km / s),
            0.0 * pow<2>(km) / s,
            0.0 * pow<2>(km) / s,
            2.0e-6 * pow<2>(km) / s,
            0.0 * pow<2>(km / s),
            0.0 * pow<2>(km / s),
            1.0e-8 * pow<2>(km / s)
        );
        stateWithCovariance = state;
        stateWithCovariance.set_covariance(covariance);
    }

    const Unitless REL_TOL = 1.0e-6;

    ForceModel forceModel;
    ForceVector<frames::primary> noForce;
    TorqueVector<frames::primary> noTorque;
    Vehicle vehicle;
    Date epoch;
    Cartesian<frames::primary> cart;
    CartesianCovariance<frames::primary> covariance;
    State state;
    State stateWithCovariance;
    MockEquationsOfMotion eomDefault;
    MockEquationsOfMotion eomWithForces{ forceModel };
};

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

// Test constructors
TEST_F(EquationsOfMotionTest, DefaultConstructor) { ASSERT_NO_THROW(MockEquationsOfMotion()); }

TEST_F(EquationsOfMotionTest, ConstructorWithForceModel) { ASSERT_NO_THROW(MockEquationsOfMotion(forceModel)); }

TEST_F(EquationsOfMotionTest, Clone)
{
    std::unique_ptr<EquationsOfMotion> clone = eomDefault.clone();
    ASSERT_TRUE(clone != nullptr);
    ASSERT_EQ(clone->get_expected_set_id(), eomDefault.get_expected_set_id());
}

// Test get_expected_set_id method
TEST_F(EquationsOfMotionTest, GetExpectedSetId)
{
    ASSERT_EQ(eomDefault.get_expected_set_id(), OrbitalElements::get_set_id<Cartesian<frames::primary>>());
    ASSERT_EQ(eomWithForces.get_expected_set_id(), OrbitalElements::get_set_id<Cartesian<frames::primary>>());
}

// Test operator() method
TEST_F(EquationsOfMotionTest, OperatorCall)
{
    // Test with default constructor (no force model)
    StatePartial result1;
    ASSERT_NO_THROW(result1 = eomDefault(state, vehicle));

    // Verify the result has proper structure
    ASSERT_EQ(result1.get_epoch(), epoch);

    // Test with force model
    StatePartial result2;
    ASSERT_NO_THROW(result2 = eomWithForces(state, vehicle));

    // Verify the result has proper structure
    ASSERT_EQ(result2.get_epoch(), epoch);
}

// Test compute_dynamics method
TEST_F(EquationsOfMotionTest, ComputeDynamics)
{
    OrbitalElementPartials result;
    ASSERT_NO_THROW(result = eomDefault.compute_dynamics(state, vehicle, noForce, noForce));

    // Check that we get a valid CartesianPartial (our mock returns zeros)
    auto cartResult = std::get<CartesianPartial<frames::primary>>(result.extract());
    EXPECT_TRUE(math::nearly_equal(cartResult.get_vx(), 0.0 * km / s));
    EXPECT_TRUE(math::nearly_equal(cartResult.get_vy(), 0.0 * km / s));
    EXPECT_TRUE(math::nearly_equal(cartResult.get_vz(), 0.0 * km / s));
    EXPECT_TRUE(math::nearly_equal(cartResult.get_ax(), 0.0 * km / (s * s)));
    EXPECT_TRUE(math::nearly_equal(cartResult.get_ay(), 0.0 * km / (s * s)));
    EXPECT_TRUE(math::nearly_equal(cartResult.get_az(), 0.0 * km / (s * s)));
}

// Test compute_kinematics method with attitude
TEST_F(EquationsOfMotionTest, ComputeKinematicsWithAttitude)
{
    // Create a state with attitude
    Attitude attitude;
    State stateWithAttitude = state;
    stateWithAttitude.set_attitude(attitude);

    AttitudePartials result;
    ASSERT_NO_THROW(result = eomDefault.compute_kinematics(stateWithAttitude, vehicle, noTorque, noTorque));

    // Verify that we get valid attitude partials (check structure exists)
    ASSERT_NO_THROW(result.force_to_double_vector());
}

// Test operator() with different force scenarios
TEST_F(EquationsOfMotionTest, OperatorCallWithForces)
{
    // Test with non-zero forces (still using mock that returns zeros)
    ForceVector<frames::primary> testForce(1.0 * N, 0.0 * N, 0.0 * N);
    TorqueVector<frames::primary> testTorque(0.1 * N * m, 0.0 * N * m, 0.0 * N * m);

    StatePartial result;
    ASSERT_NO_THROW(result = eomDefault(state, vehicle));

    // Verify basic structure
    ASSERT_EQ(result.get_epoch(), epoch);
}

// Test operator() with attitude state
TEST_F(EquationsOfMotionTest, OperatorCallWithAttitude)
{
    // Create state with attitude
    Attitude attitude;
    State stateWithAttitude = state;
    stateWithAttitude.set_attitude(attitude);

    StatePartial result;
    ASSERT_NO_THROW(result = eomDefault(stateWithAttitude, vehicle));

    // Verify the result has proper structure and includes attitude partials
    ASSERT_EQ(result.get_epoch(), epoch);

    // The result should include attitude partials when attitude is present
    auto vectorResult = result.force_to_double_vector();
    ASSERT_GT(vectorResult.size(), 6); // Should have more than just 6 orbital elements
}

// Test operator() without attitude state
TEST_F(EquationsOfMotionTest, OperatorCallWithoutAttitude)
{
    // Use default state without attitude
    StatePartial result;
    ASSERT_NO_THROW(result = eomDefault(state, vehicle));

    // Verify the result has proper structure
    ASSERT_EQ(result.get_epoch(), epoch);

    // The result should only have orbital elements (6 components)
    auto vectorResult = result.force_to_double_vector();
    ASSERT_EQ(vectorResult.size(), 6); // Should have exactly 6 orbital elements
}

// Test that different EOM objects can be created and used
TEST_F(EquationsOfMotionTest, MultipleInstances)
{
    MockEquationsOfMotion eom1;
    MockEquationsOfMotion eom2(forceModel);

    StatePartial result1, result2;
    ASSERT_NO_THROW(result1 = eom1(state, vehicle));
    ASSERT_NO_THROW(result2 = eom2(state, vehicle));
}

// Test virtual destructor functionality
TEST_F(EquationsOfMotionTest, VirtualDestructor)
{
    // Test that we can properly delete through base class pointer
    std::unique_ptr<EquationsOfMotion> eomPtr = std::make_unique<MockEquationsOfMotion>();
    ASSERT_NO_THROW(eomPtr.reset()); // Should call virtual destructor without issues
}

TEST_F(EquationsOfMotionTest, ComputeUserDefinedStatePartialsWithInjectedFunction)
{
    eomDefault.set_user_defined_state_partial_function([](const State&, const Vehicle&, const Perturbation&, const Perturbation&) {
        return UserDefinedStatePartial(MockUserDefinedStatePartialPayload{ .values = { 4.0, 5.0 } });
    });

    State stateWithUDS = state;
    stateWithUDS.set_user_defined_state(UserDefinedState(MockUserDefinedStatePayload{}));

    StatePartial result;
    ASSERT_NO_THROW(result = eomDefault(stateWithUDS, vehicle));

    auto vectorResult = result.force_to_double_vector();
    ASSERT_EQ(vectorResult.size(), 8);
    EXPECT_DOUBLE_EQ(vectorResult[6], 4.0);
    EXPECT_DOUBLE_EQ(vectorResult[7], 5.0);
}

TEST_F(EquationsOfMotionTest, ComputeUserDefinedStatePartialsThrowsWhenFunctionNotSet)
{
    State stateWithUDS = state;
    stateWithUDS.set_user_defined_state(UserDefinedState(MockUserDefinedStatePayload{}));

    EXPECT_THROW((void)eomDefault(stateWithUDS, vehicle), std::runtime_error);
}

TEST_F(EquationsOfMotionTest, ComputeUserDefinedStatePartialsCanBeOverridden)
{
    OverrideUdsEquationsOfMotion overrideEom;
    overrideEom.set_user_defined_state_partial_function([](const State&, const Vehicle&, const Perturbation&, const Perturbation&) {
        return UserDefinedStatePartial(MockUserDefinedStatePartialPayload{ .values = { -1.0, -1.0 } });
    });

    State stateWithUDS = state;
    stateWithUDS.set_user_defined_state(UserDefinedState(MockUserDefinedStatePayload{}));

    StatePartial result;
    ASSERT_NO_THROW(result = overrideEom(stateWithUDS, vehicle));

    const auto vectorResult = result.force_to_double_vector();
    ASSERT_EQ(vectorResult.size(), 8);
    EXPECT_DOUBLE_EQ(vectorResult[6], 9.0);
    EXPECT_DOUBLE_EQ(vectorResult[7], 7.0);
}

TEST_F(EquationsOfMotionTest, ComputeCovariancePartialWithoutStm)
{
    StatePartial partial;
    TwoBody eoms;
    ASSERT_NO_THROW(partial = eoms(stateWithCovariance, vehicle));

    const auto covPartial = partial.get_covariance_rate();

    // TODO: We need to actually test these outputs somehow
}

TEST_F(EquationsOfMotionTest, ComputeCovariancePartialWithStm)
{
    stateWithCovariance.initialize_stm();

    StatePartial partial;
    TwoBody eoms;
    ASSERT_NO_THROW(partial = eoms(stateWithCovariance, vehicle));

    const auto covPartial = partial.get_covariance_rate();

    const auto stmPartial = partial.get_stm_rate();

    // TODO: We need to actually test these outputs somehow
}