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

#include <gtest/gtest.h>

#include <mp-units/math.h>

#include <astro/astro.hpp>

using namespace astrea;
using namespace astrea::astro;

using mp_units::one;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::m;
using mp_units::si::unit_symbols::N;
using mp_units::si::unit_symbols::s;

class ArcThrustVehicleTest : public ::testing::Test {
  public:
    /**
     * @brief Build a state on an inclined orbit at an argument of latitude
     *
     * @param eccentricity The eccentricity
     * @param argumentOfPerigee The argument of perigee
     * @param trueAnomaly The true anomaly
     * @return State The state at J2000
     */
    State build_state(const Unitless& eccentricity, const Angle& argumentOfPerigee, const Angle& trueAnomaly) const
    {
        const Keplerian<frames::primary> elements{ 7000.0 * km, eccentricity,      50.0 * deg,
                                                   20.0 * deg,  argumentOfPerigee, trueAnomaly };
        return State(Cartesian<frames::primary>(elements, mu), Date(J2000));
    }

    /**
     * @brief Get the RIC components of a vehicle's control acceleration at a state
     *
     * @param vehicle The vehicle
     * @param state The state
     * @return AccelerationVector<frames::dynamic::ric> The control acceleration in RIC
     */
    AccelerationVector<frames::dynamic::ric> get_ric_acceleration(const ArcThrustVehicle& vehicle, const State& state) const
    {
        const Cartesian<frames::primary> cartesian = state.in_element_set<Cartesian<frames::primary>>();
        const auto ricFrame = frames::dynamic::ric.instantaneous(cartesian.get_position(), cartesian.get_velocity());
        return ricFrame.rotate_into_this_frame(
            vehicle.get_control_authority(state).force / vehicle.get_mass(state), state.get_epoch()
        );
    }

    const GravParam mu        = get_mu<frames::primary.origin>();
    const Acceleration thrust = 1.0e-4 * m / (s * s);
    const Direction<frames::dynamic::ric> normal{ 0.0 * one, 0.0 * one, 1.0 * one };
    const Direction<frames::dynamic::ric> antiNormal{ 0.0 * one, 0.0 * one, -1.0 * one };
};

TEST_F(ArcThrustVehicleTest, ThrustsOnlyInsideArcsAroundTheNodes)
{
    const ArcThrustVehicle vehicle(
        Spacecraft(),
        { ThrustArc{ .centre = ArcCentre::ASCENDING_NODE, .halfWidth = 30.0 * deg, .acceleration = thrust, .direction = normal },
          ThrustArc{ .centre = ArcCentre::DESCENDING_NODE, .halfWidth = 30.0 * deg, .acceleration = thrust, .direction = antiNormal } }
    );

    // Circular orbit with zero argument of perigee: the true anomaly is the argument of latitude
    const auto at = [&](const Angle& argumentOfLatitude) {
        return get_ric_acceleration(vehicle, build_state(0.0 * one, 0.0 * deg, argumentOfLatitude));
    };
    EXPECT_NEAR(at(10.0 * deg).get_z().numerical_value_in(m / (s * s)), 1.0e-4, 1.0e-12);
    EXPECT_NEAR(at(-25.0 * deg).get_z().numerical_value_in(m / (s * s)), 1.0e-4, 1.0e-12);
    EXPECT_NEAR(at(40.0 * deg).norm().numerical_value_in(m / (s * s)), 0.0, 1.0e-15);
    EXPECT_NEAR(at(170.0 * deg).get_z().numerical_value_in(m / (s * s)), -1.0e-4, 1.0e-12);
    EXPECT_NEAR(at(90.0 * deg).norm().numerical_value_in(m / (s * s)), 0.0, 1.0e-15);
}

TEST_F(ArcThrustVehicleTest, ApsisArcsFollowTheTrueAnomaly)
{
    const Direction<frames::dynamic::ric> inTrack{ 0.0 * one, 1.0 * one, 0.0 * one };
    const ArcThrustVehicle vehicle(
        Spacecraft(), { ThrustArc{ .centre = ArcCentre::APOGEE, .halfWidth = 20.0 * deg, .acceleration = thrust, .direction = inTrack } }
    );

    // Apogee lies at an argument of latitude of 250 deg here, far from any node
    EXPECT_NEAR(get_ric_acceleration(vehicle, build_state(0.05 * one, 70.0 * deg, 175.0 * deg)).get_y().numerical_value_in(m / (s * s)), 1.0e-4, 1.0e-12);
    EXPECT_NEAR(get_ric_acceleration(vehicle, build_state(0.05 * one, 70.0 * deg, 150.0 * deg)).norm().numerical_value_in(m / (s * s)), 0.0, 1.0e-15);
    EXPECT_NEAR(get_ric_acceleration(vehicle, build_state(0.05 * one, 70.0 * deg, 0.0 * deg)).norm().numerical_value_in(m / (s * s)), 0.0, 1.0e-15);
}

TEST_F(ArcThrustVehicleTest, RejectsNegativeArcs)
{
    EXPECT_THROW(
        ArcThrustVehicle(Spacecraft(), { ThrustArc{ .centre = ArcCentre::PERIGEE, .halfWidth = -1.0 * deg, .acceleration = thrust, .direction = normal } }),
        std::invalid_argument
    );
}
