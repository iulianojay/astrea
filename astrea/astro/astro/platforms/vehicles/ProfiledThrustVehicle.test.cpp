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

#include <units/units.hpp>

#include <astro/platforms/Vehicle.hpp>
#include <astro/platforms/vehicles/ProfiledThrustVehicle.hpp>
#include <astro/platforms/vehicles/Spacecraft.hpp>
#include <astro/propagation/equations_of_motion/TwoBody.hpp>
#include <astro/propagation/force_models/Perturbation.hpp>
#include <astro/propagation/numerical/Integrator.hpp>
#include <astro/state/State.hpp>
#include <astro/state/orbital_elements/Cartesian.hpp>
#include <astro/state/orbital_elements/Keplerian.hpp>
#include <astro/systems/system_utilities.hpp>
#include <astro/time/Date.hpp>

using namespace astrea;
using namespace astro;
using mp_units::one;
using mp_units::si::unit_symbols::h;
using mp_units::si::unit_symbols::kg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::min;
using mp_units::si::unit_symbols::N;
using mp_units::si::unit_symbols::s;

/**
 * @brief Fixture providing a reference epoch, thrust level and helpers for circular-orbit thrust tests
 */
class ProfiledThrustVehicleTest : public testing::Test {
  public:
    const Date epoch                      = J2000;                                    //!< Reference epoch
    const Acceleration thrustAcceleration = 1.0e-6 * km / (s * s);                    //!< Test thrust acceleration
    const Direction<frames::dynamic::ric> inTrack{ 0.0 * one, 1.0 * one, 0.0 * one }; //!< In-track unit direction
    const GravParam mu = get_mu<frames::primary.origin>(); //!< Central body gravitational parameter

    /**
     * @brief Build a circular equatorial orbit state with the position along x and the velocity along y
     *
     * @param radius The orbit radius
     * @return State The circular state at the fixture epoch in the primary frame
     */
    State circular_state(const Distance& radius) const
    {
        const Velocity speed = mp_units::sqrt(mu / radius);
        return State{ Cartesian<frames::primary>{ radius, 0.0 * km, 0.0 * km, 0.0 * km / s, speed, 0.0 * km / s }, epoch };
    }

    /**
     * @brief Build a single-interval in-track thrust profile starting at the fixture epoch
     *
     * @param duration The burn duration
     * @return ThrustProfile A profile thrusting in-track at thrustAcceleration from epoch to epoch + duration
     */
    ThrustProfile in_track_profile(const Time& duration) const
    {
        return ThrustProfile(
            { ThrustInterval{ .start = epoch, .end = epoch + duration, .acceleration = thrustAcceleration, .direction = inTrack } }
        );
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


TEST_F(ProfiledThrustVehicleTest, ThrustProfileSortsValidatesAndLooksUpIntervals)
{
    const ThrustInterval later{ .start = epoch + 2.0 * h, .end = epoch + 3.0 * h, .acceleration = thrustAcceleration, .direction = inTrack };
    const ThrustInterval earlier{ .start = epoch, .end = epoch + 1.0 * h, .acceleration = 2.0 * thrustAcceleration, .direction = inTrack };
    const ThrustProfile profile({ later, earlier });

    ASSERT_EQ(profile.get_intervals().size(), 2);
    EXPECT_EQ(profile.get_intervals().front().acceleration, 2.0 * thrustAcceleration);
    EXPECT_TRUE(profile.find_interval_at_epoch(epoch + 30.0 * min).has_value());
    EXPECT_FALSE(profile.find_interval_at_epoch(epoch + 90.0 * min).has_value());
    EXPECT_EQ(profile.get_acceleration_at_epoch(epoch + 90.0 * min).norm(), 0.0 * km / (s * s));
    // Interval durations come from Date differences, which carry microsecond-level round-off
    EXPECT_LT(mp_units::abs(profile.get_total_delta_v() - 3.0 * thrustAcceleration * (1.0 * h)), 1.0e-9 * km / s);

    const ThrustInterval overlapping{
        .start = epoch + 30.0 * min, .end = epoch + 2.0 * h, .acceleration = thrustAcceleration, .direction = inTrack
    };
    EXPECT_THROW(ThrustProfile({ earlier, overlapping }), std::invalid_argument);
    EXPECT_THROW(
        ThrustProfile({ ThrustInterval{ .start = epoch + 1.0 * h, .end = epoch, .acceleration = thrustAcceleration, .direction = inTrack } }),
        std::invalid_argument
    );
    EXPECT_THROW(
        ThrustProfile({ ThrustInterval{ .start = epoch, .end = epoch + 1.0 * h, .acceleration = -thrustAcceleration, .direction = inTrack } }),
        std::invalid_argument
    );
    EXPECT_THROW(
        ThrustProfile(
            { ThrustInterval{
                .start = epoch, .end = epoch + 1.0 * h, .acceleration = thrustAcceleration, .direction = { 0.0 * one, 2.0 * one, 0.0 * one } } }
        ),
        std::invalid_argument
    );
}

TEST_F(ProfiledThrustVehicleTest, ThrustIsAppliedInTheLocalOrbitalFrameUsingTheSpacecraftMass)
{
    Spacecraft spacecraft;
    spacecraft.set_mass(100.0 * kg);
    const ProfiledThrustVehicle vehicle(spacecraft, in_track_profile(1.0 * h));
    const State state = circular_state(7000.0 * km);

    EXPECT_EQ(vehicle.get_mass(state), 100.0 * kg);

    // In-track is +y for this state, and force = mass * acceleration = 0.1 N
    const Perturbation control = vehicle.get_control_authority(state);
    EXPECT_LT(mp_units::abs(control.force.get_y() - 0.1 * N), 1.0e-12 * N);
    EXPECT_LT(mp_units::abs(control.force.get_x()), 1.0e-12 * N);
    EXPECT_LT(mp_units::abs(control.force.get_z()), 1.0e-12 * N);

    const State later{ state.in_element_set<Cartesian<frames::primary>>(), epoch + 2.0 * h };
    EXPECT_EQ(vehicle.get_control_authority(later).force.norm(), 0.0 * N);
}

TEST_F(ProfiledThrustVehicleTest, InTrackThrustRaisesACircularOrbitAtTheGaussRate)
{
    TwoBody eom;
    Integrator integrator;
    integrator.set_equations_of_motion(eom);
    integrator.set_abs_tol(1.0e-12);
    integrator.set_rel_tol(1.0e-12);

    const Distance radius = 7000.0 * km;
    const Time burnTime   = 1.0 * h;
    const State start     = circular_state(radius);
    const State end =
        integrator.propagate_no_storage(start, burnTime, Vehicle(ProfiledThrustVehicle(Spacecraft(), in_track_profile(burnTime))));

    // da/dt = 2 sqrt(a^3 / mu) a_T for a near-circular orbit
    const Distance expectedRise = 2.0 * mp_units::sqrt(radius * radius * radius / mu) * thrustAcceleration * burnTime;
    const Distance actualRise =
        Keplerian<frames::primary>(end.in_element_set<Cartesian<frames::primary>>(), mu).get_semimajor() - radius;
    EXPECT_LT(mp_units::abs(actualRise - expectedRise), 0.01 * expectedRise);
}
