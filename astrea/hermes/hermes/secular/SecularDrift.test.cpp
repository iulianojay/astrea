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

#include <hermes/secular/CalibratedSecularDrift.hpp>
#include <hermes/secular/SecularDrift.hpp>
#include <hermes/secular/node_crossings.hpp>

using namespace astrea;
using namespace hermes::secular;

using mp_units::one;
using mp_units::non_si::day;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::m;
using mp_units::si::unit_symbols::min;
using mp_units::si::unit_symbols::mm;
using mp_units::si::unit_symbols::s;

/**
 * @brief Fixture with a J2-only Cowell integrator and a near-sun-synchronous LEO
 */
class SecularDriftTest : public ::testing::Test {
  public:
    /**
     * @brief Set up the J2 force model and a tight integrator
     */
    SecularDriftTest()
    {
        forces.add<astro::OblatenessForce<astro::planets::Earth, 2, 0>>();
        eom = astro::CowellsMethod(forces);
        integrator.set_equations_of_motion(eom);
        integrator.set_abs_tol(1.0e-11);
        integrator.set_rel_tol(1.0e-11);
    }

    /**
     * @brief Build a circular orbit state at a given argument of latitude
     *
     * @param semimajorAxis The orbit size
     * @param inclination The inclination
     * @param argumentOfLatitude Where on the orbit to start
     * @return astro::State The state at the J2000 epoch
     */
    astro::State build_circular_state(const Distance& semimajorAxis, const Angle& inclination, const Angle& argumentOfLatitude) const
    {
        const astro::Keplerian<astro::frames::primary> elements{ semimajorAxis, 0.0 * one, inclination,
                                                                 30.0 * deg,    0.0 * deg, argumentOfLatitude };
        return astro::State{ astro::Cartesian<astro::frames::primary>(elements, mu), astro::J2000 };
    }

    const GravParam mu = astro::get_mu<astro::frames::primary.origin>();
    astro::ForceModel forces;
    astro::CowellsMethod eom;
    astro::Integrator integrator;
    astro::Spacecraft spacecraft;
};

TEST_F(SecularDriftTest, J2DriftMatchesTheSunSynchronousCondition)
{
    // A sun-synchronous orbit precesses about 360 deg per year
    const J2SecularDrift drift;
    const SecularRates rates = drift.compute_rates(7078.0 * km, 98.19 * deg);
    EXPECT_NEAR(rates.rightAscensionRate.numerical_value_in(deg / day), 360.0 / 365.2422, 0.01);
    EXPECT_EQ(rates.semimajorAxisRate, Velocity::zero());

    // The nodal period is close to the Keplerian one
    const Time keplerian = 2.0 * std::numbers::pi * mp_units::sqrt(mp_units::pow<3>(7078.0 * km) / mu);
    EXPECT_LT(mp_units::abs(rates.nodalPeriod - keplerian), 30.0 * s);
}

TEST_F(SecularDriftTest, NextAscendingNodeLiesOnTheEquatorHeadingNorth)
{
    const NodeCrossing crossing =
        find_next_ascending_node(build_circular_state(7078.0 * km, 98.19 * deg, 200.0 * deg), integrator, spacecraft, mu);
    const auto cartesian = crossing.state.in_element_set<astro::Cartesian<astro::frames::primary>>();

    EXPECT_LT(mp_units::abs(cartesian.get_position()[2]), 1.0 * mm);
    EXPECT_GT(cartesian.get_velocity()[2], Velocity::zero());
    EXPECT_GT(crossing.state.get_epoch() - astro::J2000, 20.0 * min);
    EXPECT_LT(mp_units::abs(crossing.meanSemimajorAxis - 7078.0 * km), 20.0 * km);
}

TEST_F(SecularDriftTest, CalibrationWithJ2DynamicsMatchesTheJ2Model)
{
    const NodeCrossing reference =
        find_next_ascending_node(build_circular_state(7078.0 * km, 98.19 * deg, 0.0 * deg), integrator, spacecraft, mu);
    const CalibratedSecularDrift calibrated =
        CalibratedSecularDrift::calibrate(reference, { 7000.0 * km, 7200.0 * km }, integrator, spacecraft, mu, 4);

    // Between and beyond the samples, J2-only dynamics agree with the analytic J2 model
    const J2SecularDrift analytic;
    for (const Distance semimajorAxis : { 7050.0 * km, 7150.0 * km, 7300.0 * km }) {
        const SecularRates measured = calibrated.compute_rates(semimajorAxis, reference.meanInclination);
        const SecularRates expected = analytic.compute_rates(semimajorAxis, reference.meanInclination);
        EXPECT_NEAR((measured.rightAscensionRate / expected.rightAscensionRate).numerical_value_in(one), 1.0, 0.02);
        EXPECT_LT(mp_units::abs(measured.nodalPeriod - expected.nodalPeriod), 2.0 * s);
        EXPECT_LT(mp_units::abs(measured.semimajorAxisRate), 1.0 * m / day);
    }
}

TEST_F(SecularDriftTest, InvalidCalibrationsThrow)
{
    const NodeCrossing reference = describe_node_crossing(build_circular_state(7078.0 * km, 98.19 * deg, 0.0 * deg), mu);
    EXPECT_THROW(CalibratedSecularDrift::calibrate(reference, {}, integrator, spacecraft, mu), std::invalid_argument);
    EXPECT_THROW(CalibratedSecularDrift::calibrate(reference, { 7000.0 * km }, integrator, spacecraft, mu, 1), std::invalid_argument);
}
