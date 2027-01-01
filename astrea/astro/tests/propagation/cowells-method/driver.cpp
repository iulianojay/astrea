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

#include <astro/platforms/vehicles/Spacecraft.hpp>
#include <astro/propagation/equations_of_motion/CowellsMethod.hpp>
#include <astro/propagation/force_models/ForceModel.hpp>
#include <astro/propagation/numerical/Integrator.hpp>
#include <astro/state/dynamics/Covariance.hpp>
#include <astro/state/dynamics/StateTransitionMatrix.hpp>
#include <astro/state/orbital_elements/OrbitalElements.hpp>
#include <astro/systems/system_utilities.hpp>
#include <astro/time/Date.hpp>
#include <astro/time/Interval.hpp>
#include <tests/utilities/comparisons.hpp>
#include <tests/utilities/orbit_presets.hpp>

using namespace astrea;
using namespace astro;
using namespace mp_units;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::m;
using mp_units::si::unit_symbols::s;
using mp_units::si::unit_symbols::W;

class CowellsMethodPropagationTest : public testing::Test {
  public:
    CowellsMethodPropagationTest() :
        mu(get_mu<frames::primary.origin>()),
        eom(forces),
        propTime(weeks(1)),
        epoch(J2000)
    {
        integrator.set_equations_of_motion(eom);
    }

    void SetUp() override {}

    const Unitless REL_TOL = 1.0e-6;
    const Unitless ABS_TOL = 1.0e-2;

    GravParam mu;
    CowellsMethod eom;
    ForceModel forces;
    Integrator integrator;
    Time propTime;
    Date epoch;
};


int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}


TEST_F(CowellsMethodPropagationTest, GEONoForces)
{
    // Build constellation
    Keplerian<frames::earth::icrf> kep0 = make_orbit_preset<Keplerian<frames::earth::icrf>>(OrbitPreset::GEO);
    State state{ Cartesian<frames::earth::icrf>(kep0, mu), epoch };
    Spacecraft geo;
    Vehicle vehicle{ geo };

    // Propagate
    const auto stateHistory = integrator.propagate(state, propTime, vehicle);

    // Validate
    for (const auto& state : stateHistory) {
        const Keplerian<frames::earth::icrf> kep = state.in_element_set<Keplerian<frames::earth::icrf>>();
        ASSERT_NO_FATAL_FAILURE(ASSERT_TRUE(nearly_equal(kep, kep0, true, REL_TOL)));
    }
}


TEST_F(CowellsMethodPropagationTest, GPSNoForces)
{
    // Build constellation
    Keplerian<frames::earth::icrf> kep0 = make_orbit_preset<Keplerian<frames::earth::icrf>>(OrbitPreset::GPS);
    State state{ Cartesian<frames::earth::icrf>(kep0, mu), epoch };
    Spacecraft meo;
    Vehicle vehicle{ meo };

    // Propagate
    const auto stateHistory = integrator.propagate(state, propTime, vehicle);

    // Validate
    for (const auto& state : stateHistory) {
        const Keplerian<frames::earth::icrf> kep = state.in_element_set<Keplerian<frames::earth::icrf>>();
        ASSERT_NO_FATAL_FAILURE(ASSERT_TRUE(nearly_equal(kep, kep0, true, REL_TOL)));
    }
}


TEST_F(CowellsMethodPropagationTest, LEONoForces)
{
    // Build constellation
    Keplerian<frames::earth::icrf> kep0 = make_orbit_preset<Keplerian<frames::earth::icrf>>(OrbitPreset::LEO);
    State state{ Cartesian<frames::earth::icrf>(kep0, mu), epoch };
    Spacecraft leo;
    Vehicle vehicle{ leo };

    // Propagate
    const auto stateHistory = integrator.propagate(state, propTime, vehicle);

    // Validate
    for (const auto& state : stateHistory) {
        const Keplerian<frames::earth::icrf> kep = state.in_element_set<Keplerian<frames::earth::icrf>>();
        ASSERT_NO_FATAL_FAILURE(ASSERT_TRUE(nearly_equal(kep, kep0, true, REL_TOL)));
    }
}

TEST_F(CowellsMethodPropagationTest, LEONoForcesWithStmAndCovariance)
{
    Keplerian<frames::earth::icrf> kep0 = make_orbit_preset<Keplerian<frames::earth::icrf>>(OrbitPreset::LEO);
    State state{ Cartesian<frames::earth::icrf>(kep0, mu), epoch };
    state.set_stm(StateTransitionMatrix::identity(state));
    state.set_covariance(Covariance(CartesianCovariance<frames::earth::icrf>::identity()));

    Spacecraft leo;
    Vehicle vehicle{ leo };

    const auto stateHistory = integrator.propagate(state, hours(6), vehicle);

    ASSERT_FALSE(stateHistory.empty());

    for (const auto& propagatedState : stateHistory) {
        ASSERT_TRUE(propagatedState.has_stm());
        ASSERT_TRUE(propagatedState.has_covariance());

        const auto& stm = propagatedState.get_stm().value();
        const auto& cov = propagatedState.get_covariance().value();

        EXPECT_EQ(stm.index(), state.get_stm().value().index());
        EXPECT_EQ(cov.index(), state.get_covariance().value().index());

        EXPECT_FALSE(stm == StateTransitionMatrix());
        EXPECT_FALSE(cov == Covariance());
    }
}