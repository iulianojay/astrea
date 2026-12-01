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

#include <cmath>
#include <numbers>

#include <gtest/gtest.h>

#include <math/operations.hpp>
#include <units/units.hpp>

#include <astro/frames.hpp>
#include <astro/platforms/thrusters/Thruster.hpp>
#include <astro/platforms/vehicles/Spacecraft.hpp>
#include <astro/state/orbital_data_formats/GeneralPerturbations.hpp>
#include <astro/systems/system_utilities.hpp>
#include <astro/time/Date.hpp>

using namespace astrea;
using namespace astro;
using namespace mp_units;

using namespace mp_units;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::kg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::m;
using mp_units::si::unit_symbols::N;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;

class SpacecraftTest : public testing::Test {
  public:
    SpacecraftTest() = default;
    void SetUp() override
    {
        StateHistory history;
        history.insert(State());
        spacecraftWithHistory.set_state_history(history);
    }

    Spacecraft spacecraft;
    Spacecraft spacecraftWithHistory;
    State state;
};

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

TEST_F(SpacecraftTest, DefaultConstructor) { ASSERT_NO_THROW(Spacecraft()); }

TEST_F(SpacecraftTest, CopyConstructor) { ASSERT_NO_THROW(Spacecraft s(spacecraft)); }

TEST_F(SpacecraftTest, GpConstructor)
{
    GeneralPerturbations gp;
    ASSERT_ANY_THROW(Spacecraft s(gp));

    gp.NORAD_CAT_ID   = 25544;
    gp.OBJECT_NAME    = "ISS";
    gp.SEMIMAJOR_AXIS = 6786.0;
    gp.ECCENTRICITY   = 0.001;
    gp.INCLINATION    = 51.6;
    gp.RA_OF_ASC_NODE = 0.0;
    ASSERT_ANY_THROW(Spacecraft s(gp));

    gp.ARG_OF_PERICENTER = 0.0;
    gp.MEAN_ANOMALY      = 0.0;
    ASSERT_NO_THROW(Spacecraft s(gp));
}

TEST_F(SpacecraftTest, GpConstructorTreatsAnomalyAsMeanAnomaly)
{
    GeneralPerturbations gp;
    gp.NORAD_CAT_ID      = 25544;
    gp.OBJECT_NAME       = "ISS";
    gp.SEMIMAJOR_AXIS    = 7000.0;
    gp.ECCENTRICITY      = 0.1;
    gp.INCLINATION       = 51.6;
    gp.RA_OF_ASC_NODE    = 0.0;
    gp.ARG_OF_PERICENTER = 0.0;
    gp.MEAN_ANOMALY      = 90.0;
    gp.EPOCH             = "2025-09-08T00:00:00";
    const Spacecraft gpSpacecraft(gp);

    // Solve Kepler's equation for the radius at a mean anomaly of 90 degrees
    const double ecc = 0.1;
    double eccentricAnomaly = std::numbers::pi / 2.0;
    for (int iter = 0; iter < 20; ++iter) {
        eccentricAnomaly -= (eccentricAnomaly - ecc * std::sin(eccentricAnomaly) - std::numbers::pi / 2.0) / (1.0 - ecc * std::cos(eccentricAnomaly));
    }
    const double expectedRadius = 7000.0 * (1.0 - ecc * std::cos(eccentricAnomaly));

    // Reading the mean anomaly as a true anomaly would put the spacecraft ~140 km closer to the central body
    ASSERT_NEAR(gpSpacecraft.get_initial_state().get_position().norm().numerical_value_in(km), expectedRadius, 5.0);
}

TEST_F(SpacecraftTest, GpConstructorInterpretsElementsInTemeFrame)
{
    GeneralPerturbations gp;
    gp.NORAD_CAT_ID      = 25544;
    gp.OBJECT_NAME       = "ISS";
    gp.SEMIMAJOR_AXIS    = 7000.0;
    gp.ECCENTRICITY      = 0.0;
    gp.INCLINATION       = 51.6;
    gp.RA_OF_ASC_NODE    = 0.0;
    gp.ARG_OF_PERICENTER = 0.0;
    gp.MEAN_ANOMALY      = 30.0;
    gp.EPOCH             = "2025-09-08T00:00:00";
    const Spacecraft gpSpacecraft(gp);

    // For a circular orbit, the height above the TEME equatorial plane is a * sin(i) * sin(u). Treating the elements as
    // if they were in the primary frame would be off by tens of kilometers, because the two frames differ by
    // precession and nutation.
    const Date epoch(gp.EPOCH.value(), "%Y-%m-%dT%H:%M:%S");
    const auto temePosition = gpSpacecraft.get_initial_state().get_position().in_frame<frames::earth::teme>(epoch);
    const double expectedZ  = 7000.0 * std::sin(51.6 * std::numbers::pi / 180.0) * std::sin(30.0 * std::numbers::pi / 180.0);
    ASSERT_NEAR(temePosition.get_z().numerical_value_in(km), expectedZ, 1.0);
}

TEST_F(SpacecraftTest, AssignmentOperator)
{
    Spacecraft other;
    ASSERT_NO_THROW(other = spacecraft);
}

TEST_F(SpacecraftTest, EqualityOperator)
{
    Spacecraft other = spacecraft;
    ASSERT_TRUE(spacecraft == other);
    other.set_name("DifferentName");
    ASSERT_FALSE(spacecraft == other);
}

TEST_F(SpacecraftTest, GetMass) { ASSERT_EQ(spacecraft.get_mass(state), Spacecraft::DEFAULT_MASS); }

TEST_F(SpacecraftTest, GetRamArea) { ASSERT_EQ(spacecraft.get_ram_area(state), Spacecraft::DEFAULT_RAM_AREA); }

TEST_F(SpacecraftTest, GetLiftArea) { ASSERT_EQ(spacecraft.get_lift_area(state), Spacecraft::DEFAULT_LIFT_AREA); }

TEST_F(SpacecraftTest, GetSolarArea) { ASSERT_EQ(spacecraft.get_solar_area(state), Spacecraft::DEFAULT_SOLAR_AREA); }

TEST_F(SpacecraftTest, GetCoefficientOfDrag)
{
    ASSERT_EQ(spacecraft.get_coefficient_of_drag(state), Spacecraft::DEFAULT_COEFFICIENT_OF_DRAG);
}

TEST_F(SpacecraftTest, GetCoefficientOfLift)
{
    ASSERT_EQ(spacecraft.get_coefficient_of_lift(state), Spacecraft::DEFAULT_COEFFICIENT_OF_LIFT);
}

TEST_F(SpacecraftTest, GetCoefficientOfReflectivity)
{
    ASSERT_EQ(spacecraft.get_coefficient_of_reflectivity(state), Spacecraft::DEFAULT_COEFFICIENT_OF_REFLECTIVITY);
}

TEST_F(SpacecraftTest, GetName) { ASSERT_TRUE(spacecraft.get_name().empty()); }

TEST_F(SpacecraftTest, GetId) { ASSERT_NO_THROW(spacecraft.get_id()); }

TEST_F(SpacecraftTest, SetMass)
{
    Mass newMass = 1234.5 * kg;
    spacecraft.set_mass(newMass);
    ASSERT_EQ(spacecraft.get_mass(state), newMass);
}

TEST_F(SpacecraftTest, SetCoefficientOfDrag)
{
    Unitless newCd = 3.3 * one;
    spacecraft.set_coefficient_of_drag(newCd);
    ASSERT_EQ(spacecraft.get_coefficient_of_drag(state), newCd);
}

TEST_F(SpacecraftTest, SetCoefficientOfLift)
{
    Unitless newCl = 2.2 * one;
    spacecraft.set_coefficient_of_lift(newCl);
    ASSERT_EQ(spacecraft.get_coefficient_of_lift(state), newCl);
}

TEST_F(SpacecraftTest, SetCoefficientOfReflectivity)
{
    Unitless newCr = 4.4 * one;
    spacecraft.set_coefficient_of_reflectivity(newCr);
    ASSERT_EQ(spacecraft.get_coefficient_of_reflectivity(state), newCr);
}

TEST_F(SpacecraftTest, SetRamArea)
{
    SurfaceArea newArea = 5.5 * pow<2>(m);
    spacecraft.set_ram_area(newArea);
    ASSERT_EQ(spacecraft.get_ram_area(state), newArea);
}

TEST_F(SpacecraftTest, SetSolarArea)
{
    SurfaceArea newArea = 6.6 * pow<2>(m);
    spacecraft.set_solar_area(newArea);
    ASSERT_EQ(spacecraft.get_solar_area(state), newArea);
}

TEST_F(SpacecraftTest, SetLiftArea)
{
    SurfaceArea newArea = 7.7 * pow<2>(m);
    spacecraft.set_lift_area(newArea);
    ASSERT_EQ(spacecraft.get_lift_area(state), newArea);
}

TEST_F(SpacecraftTest, SetName)
{
    std::string newName = "TestCraft";
    spacecraft.set_name(newName);
    ASSERT_EQ(spacecraft.get_name(), newName);
}

TEST_F(SpacecraftTest, GetStateHistory)
{
    ASSERT_EQ(spacecraftWithHistory.get_state_history().get_state_at(Date(), true), State());
    ASSERT_EQ(static_cast<const Spacecraft&>(spacecraftWithHistory).get_state_history().get_state_at(Date(), true), State());
}

TEST_F(SpacecraftTest, GetInertialPosition)
{
    ASSERT_ANY_THROW(spacecraft.get_position(Date()));
    ASSERT_NO_THROW(spacecraftWithHistory.get_position(Date()));
}

TEST_F(SpacecraftTest, GetInertialVelocity)
{
    ASSERT_ANY_THROW(spacecraft.get_velocity(Date()));
    ASSERT_NO_THROW(spacecraftWithHistory.get_velocity(Date()));
}

TEST_F(SpacecraftTest, AddPayload)
{
    ThrusterParameters thrusterParams(100.0 * N);

    // Test adding a payload
    ASSERT_NO_THROW(spacecraft.attach_payload(thrusterParams));

    // Verify the payload was added
    auto payloads = spacecraft.get_payloads();
    ASSERT_EQ(payloads.size(), 1);
}

TEST_F(SpacecraftTest, GetPayloads)
{
    // Initially should have no payloads
    auto payloads = spacecraft.get_payloads();
    ASSERT_EQ(payloads.size(), 0);

    // Add multiple thrusters
    ThrusterParameters thrusterParams1(100.0 * N);
    ThrusterParameters thrusterParams2(200.0 * N);

    spacecraft.attach_payload(thrusterParams1);
    spacecraft.attach_payload(thrusterParams2);

    // Verify we have 2 payloads
    payloads = spacecraft.get_payloads();
    ASSERT_EQ(payloads.size(), 2);

    // Test const version
    const Spacecraft& constSpacecraft = spacecraft;
    auto constPayloads                = constSpacecraft.get_payloads();
    ASSERT_EQ(constPayloads.size(), 2);
}

TEST_F(SpacecraftTest, ThrusterManagement)
{
    // Add thrusters to spacecraft
    ThrusterParameters thrusterParams1(100.0 * N);
    ThrusterParameters thrusterParams2(200.0 * N);

    spacecraft.attach_payload(thrusterParams1);
    spacecraft.attach_payload(thrusterParams2);

    auto payloads = spacecraft.get_payloads();
    ASSERT_EQ(payloads.size(), 2);

    // Test initial state (should be off)
    for (const auto& thruster : payloads) {
        ASSERT_FALSE(thruster.is_on());
    }

    // Turn all thrusters on
    for (auto& thruster : payloads) {
        thruster.switch_on();
        ASSERT_TRUE(thruster.is_on());
    }

    // Turn all thrusters off
    for (auto& thruster : payloads) {
        thruster.switch_off();
        ASSERT_FALSE(thruster.is_on());
    }
}
