/**
 * @file sims_flanagan_fixture.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Shared fixture and helpers for the Sims-Flanagan tests
 * @date 2026-12-28
 *
 * @copyright Copyright (c) 2026 Jay Iuliano
 *
 * The GNU Lesser General Public License (LGPL)
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 *
 */
#pragma once

#include <cmath>

#include <gtest/gtest.h>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/hermes.hpp>
#include <hermes/trajectory/Trajectory.hpp>

namespace astrea {
namespace hermes {
namespace test_helpers {

using sims_flanagan::State;

/**
 * @brief Build an inclined circular orbit state in the primary frame
 *
 * @param radius The orbit radius
 * @param inclination The orbit inclination in radians
 * @return astro::Cartesian<astro::frames::primary> The state at the ascending node
 */
inline astro::Cartesian<astro::frames::primary> build_circular_orbit(const Distance& radius, double inclination)
{
    using mp_units::si::unit_symbols::km;
    using mp_units::si::unit_symbols::s;

    const GravParam mu   = astro::get_mu<astro::frames::primary.origin>();
    const Velocity speed = mp_units::sqrt(mu / radius);
    return { radius, 0.0 * km, 0.0 * km, 0.0 * km / s, speed * std::cos(inclination), speed * std::sin(inclination) };
}

/**
 * @brief Get the position mismatch between two states
 *
 * @param lhs The first state to compare
 * @param rhs The second state to compare
 * @return Distance The magnitude of the position difference
 */
inline Distance compute_position_error(const State& lhs, const State& rhs)
{
    return (lhs.get_cartesian().get_position() - rhs.get_cartesian().get_position()).norm();
}

/**
 * @brief Get the velocity mismatch between two states
 *
 * @param lhs The first state to compare
 * @param rhs The second state to compare
 * @return Velocity The magnitude of the velocity difference
 */
inline Velocity compute_velocity_error(const State& lhs, const State& rhs)
{
    return (lhs.get_cartesian().get_velocity() - rhs.get_cartesian().get_velocity()).norm();
}

/**
 * @brief Get the absolute epoch mismatch between two states
 *
 * @param lhs The first state to compare
 * @param rhs The second state to compare
 * @return Time The absolute difference between the two epochs
 */
inline Time compute_epoch_error(const State& lhs, const State& rhs)
{
    return mp_units::abs(lhs.get_state().get_epoch() - rhs.get_state().get_epoch());
}

/**
 * @brief Fixture with a tight two-body integrator and a LEO seed state, shared by the Sims-Flanagan tests
 */
class SimsFlanaganFixture : public ::testing::Test {
  public:
    /**
     * @brief Configure the integrator for two-body dynamics with tight tolerances
     */
    SimsFlanaganFixture()
    {
        integrator.set_equations_of_motion(eom);
        integrator.set_abs_tol(1.0e-12);
        integrator.set_rel_tol(1.0e-12);
    }

    //! Position tolerance for state comparisons
    const Distance POSITION_TOL = 1.0e-3 * mp_units::si::unit_symbols::km;
    //! Velocity tolerance for state comparisons
    const Velocity VELOCITY_TOL = 1.0e-6 * mp_units::si::unit_symbols::km / mp_units::si::unit_symbols::s;
    //! Epoch tolerance for state comparisons
    const Time EPOCH_TOL = 1.0e-3 * mp_units::si::unit_symbols::s;

    astro::TwoBody eom;                   //!< Two-body equations of motion
    astro::Integrator integrator;         //!< Integrator configured in the constructor
    astro::Spacecraft spacecraft;         //!< Default spacecraft
    astro::Vehicle vehicle{ spacecraft }; //!< Ballistic vehicle wrapping the spacecraft
    astro::Date epoch = astro::J2000;     //!< Reference epoch for every test state

    //! Inclined circular LEO state at the reference epoch
    astro::Cartesian<astro::frames::primary> leoCartesian = build_circular_orbit(7000.0 * mp_units::si::unit_symbols::km, 0.5);

    /**
     * @brief Get the LEO reference state
     *
     * @return State The LEO Cartesian state at the reference epoch
     */
    State leo() const { return State(astro::State{ leoCartesian, epoch }); }

    /**
     * @brief Build a single thrusting arc flown in one pass with the whole profile, as an independent reference
     *
     * @param start The state at the start of the arc
     * @param duration The duration of the arc
     * @param profile The thrust profile to fly over the arc
     * @return hermes::Arc A forward, piecewise-constant-thrust arc for segment 0
     */
    hermes::Arc build_thrusting_arc(const astro::State& start, const Time& duration, const astro::ThrustProfile& profile)
    {
        const astro::State end =
            integrator.propagate_no_storage(start, duration, astro::Vehicle(astro::ProfiledThrustVehicle(spacecraft, profile)));
        return hermes::Arc{ .initialState  = start,
                            .finalState    = end,
                            .control       = hermes::ArcControl::PIECEWISE_CONSTANT_THRUST,
                            .segment       = 0,
                            .direction     = hermes::PropagationDirection::FORWARD,
                            .thrustProfile = profile };
    }

    /**
     * @brief Expect two states to match in position, velocity and epoch within the fixture tolerances
     *
     * @param actual The state under test
     * @param expected The reference state
     */
    void expect_states_near(const State& actual, const State& expected) const
    {
        EXPECT_LT(compute_position_error(actual, expected), POSITION_TOL);
        EXPECT_LT(compute_velocity_error(actual, expected), VELOCITY_TOL);
        EXPECT_LT(compute_epoch_error(actual, expected), EPOCH_TOL);
    }
};

} // namespace test_helpers
} // namespace hermes
} // namespace astrea
