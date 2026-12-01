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

#include <gtest/gtest.h>

#include <sstream>
#include <type_traits>

#include <mp-units/math.h>
#include <mp-units/systems/si.h>
#include <mp-units/systems/si/math.h>

#include <units/units.hpp>

#include <astro/frames.hpp>
#include <astro/state/mean_elements/MeanEquinoctial.hpp>
#include <astro/state/mean_elements/MeanKeplerian.hpp>
#include <astro/state/orbital_elements/Equinoctial.hpp>
#include <astro/state/orbital_elements/Keplerian.hpp>
#include <astro/systems/system_utilities.hpp>

using namespace astrea;
using namespace astro;
using namespace mp_units;
using mp_units::si::cos;
using mp_units::si::sin;
using mp_units::si::tan;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::m;
using mp_units::si::unit_symbols::rad;

namespace {

constexpr auto icrf    = frames::earth::icrf;
using BrouwerMeanEqui  = MeanEquinoctial<icrf, MeanElementTheory::BROUWER>;
using KozaiMeanEqui    = MeanEquinoctial<icrf, MeanElementTheory::KOZAI>;
using Sgp4MeanEqui     = MeanEquinoctial<icrf, MeanElementTheory::SGP4>;
using BrouwerMeanKepl  = MeanKeplerian<icrf, MeanElementTheory::BROUWER>;
using Sgp4MeanKepl     = MeanKeplerian<icrf, MeanElementTheory::SGP4>;

template <typename T, typename U>
concept CanAdd = requires(T a, U b) { a + b; };

static_assert(BrouwerMeanEqui::theory == MeanElementTheory::BROUWER);
static_assert(equivalent(BrouwerMeanEqui::frame, icrf));
static_assert(CanAdd<BrouwerMeanEqui, BrouwerMeanEqui>);
static_assert(!CanAdd<BrouwerMeanEqui, KozaiMeanEqui>);
static_assert(!CanAdd<BrouwerMeanEqui, Equinoctial<icrf>>);
static_assert(!CanAdd<BrouwerMeanEqui, BrouwerMeanKepl>);
// Algebraic conversions exist for every theory; osculating conversions only for theories that define them
static_assert(std::is_constructible_v<Sgp4MeanEqui, Sgp4MeanKepl, GravParam>);
static_assert(std::is_constructible_v<Sgp4MeanKepl, Sgp4MeanEqui, GravParam>);
static_assert(std::is_constructible_v<BrouwerMeanEqui, Equinoctial<icrf>, GravParam>);
static_assert(!std::is_constructible_v<Sgp4MeanEqui, Equinoctial<icrf>, GravParam>);
static_assert(std::is_constructible_v<Equinoctial<icrf>, BrouwerMeanEqui, GravParam>);
static_assert(!std::is_constructible_v<Equinoctial<icrf>, Sgp4MeanEqui, GravParam>);
static_assert(!std::is_constructible_v<BrouwerMeanEqui, KozaiMeanEqui, GravParam>);

} // namespace

class MeanEquinoctialTest : public testing::Test {
  public:
    const GravParam mu = get_mu<icrf.origin>();

    BrouwerMeanKepl meanKeplerian{ 7000.0 * km, 0.01 * one, 45.0 * deg, 40.0 * deg, 80.0 * deg, 30.0 * deg };
};

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

TEST_F(MeanEquinoctialTest, Stream)
{
    const Distance p = 7000.0 * km;
    const Unitless f = 0.001 * one;
    const Unitless g = 0.002 * one;
    const Unitless h = 0.003 * one;
    const Unitless k = 0.004 * one;
    const Angle lon  = 30.0 * deg;
    const BrouwerMeanEqui mean{ p, f, g, h, k, lon };
    std::stringstream ss;
    ss << mean;
    std::stringstream expected;
    expected << "[" << p << ", " << f << ", " << g << ", " << h << ", " << k << ", " << lon << "] (MeanEquinoctial, Brouwer)";
    ASSERT_EQ(ss.str(), expected.str());
}

TEST_F(MeanEquinoctialTest, FromMeanKeplerianMatchesDefinition)
{
    const BrouwerMeanEqui mean(meanKeplerian, mu);

    const Unitless ecc = 0.01 * one;
    const Angle raan   = 40.0 * deg;
    const Angle w      = 80.0 * deg;
    ASSERT_LT(abs(mean.get_semilatus() - 7000.0 * km * (1.0 - 0.0001)), 1.0e-9 * km);
    ASSERT_LT(abs(mean.get_f() - ecc * cos(raan + w)), 1.0e-12 * one);
    ASSERT_LT(abs(mean.get_g() - ecc * sin(raan + w)), 1.0e-12 * one);
    ASSERT_LT(abs(mean.get_h() - tan(22.5 * deg) * cos(raan)), 1.0e-12 * one);
    ASSERT_LT(abs(mean.get_k() - tan(22.5 * deg) * sin(raan)), 1.0e-12 * one);
    ASSERT_LT(abs(mean.get_mean_longitude() - 150.0 * deg), 1.0e-12 * rad);
}

TEST_F(MeanEquinoctialTest, MeanKeplerianRoundTrip)
{
    const BrouwerMeanEqui mean(meanKeplerian, mu);
    const BrouwerMeanKepl back(mean, mu);

    ASSERT_LT(abs(back.get_semimajor() - meanKeplerian.get_semimajor()), 1.0e-9 * km);
    ASSERT_LT(abs(back.get_eccentricity() - meanKeplerian.get_eccentricity()), 1.0e-12 * one);
    ASSERT_LT(abs(back.get_inclination() - meanKeplerian.get_inclination()), 1.0e-12 * rad);
    ASSERT_LT(abs(back.get_right_ascension() - meanKeplerian.get_right_ascension()), 1.0e-12 * rad);
    ASSERT_LT(abs(back.get_argument_of_perigee() - meanKeplerian.get_argument_of_perigee()), 1.0e-12 * rad);
    ASSERT_LT(abs(back.get_mean_anomaly() - meanKeplerian.get_mean_anomaly()), 1.0e-12 * rad);
}

TEST_F(MeanEquinoctialTest, OsculatingEquinoctialAgreesWithKeplerianPath)
{
    const Keplerian<icrf> osculating{ 7000.0 * km, 0.01 * one, 45.0 * deg, 40.0 * deg, 80.0 * deg, 30.0 * deg };
    const Equinoctial<icrf> osculatingEqui(osculating, mu);

    const BrouwerMeanEqui viaEquinoctial(osculatingEqui, mu);
    const BrouwerMeanEqui viaKeplerian(BrouwerMeanKepl(osculating, mu), mu);

    ASSERT_LT(abs(viaEquinoctial.get_semilatus() - viaKeplerian.get_semilatus()), 1.0e-6 * km);
    ASSERT_LT(abs(viaEquinoctial.get_f() - viaKeplerian.get_f()), 1.0e-9 * one);
    ASSERT_LT(abs(viaEquinoctial.get_g() - viaKeplerian.get_g()), 1.0e-9 * one);
    ASSERT_LT(abs(viaEquinoctial.get_mean_longitude() - viaKeplerian.get_mean_longitude()), 1.0e-9 * rad);
}

TEST_F(MeanEquinoctialTest, OsculatingRoundTrip)
{
    const Equinoctial<icrf> osculating(Keplerian<icrf>{ 7000.0 * km, 0.01 * one, 45.0 * deg, 40.0 * deg, 80.0 * deg, 30.0 * deg }, mu);
    const BrouwerMeanEqui mean(osculating, mu);
    const Equinoctial<icrf> roundTrip(mean, mu);

    // The inverse is first-order, so the round trip closes to O(J2^2)
    ASSERT_LT(abs(roundTrip.get_semilatus() - osculating.get_semilatus()), 50.0 * m);
    ASSERT_LT(abs(roundTrip.get_f() - osculating.get_f()), 1.0e-4 * one);
    ASSERT_LT(abs(roundTrip.get_g() - osculating.get_g()), 1.0e-4 * one);
    ASSERT_LT(abs(roundTrip.get_h() - osculating.get_h()), 1.0e-4 * one);
    ASSERT_LT(abs(roundTrip.get_k() - osculating.get_k()), 1.0e-4 * one);
    ASSERT_LT(abs(roundTrip.get_true_longitude() - osculating.get_true_longitude()), 0.05 * deg);
}

TEST_F(MeanEquinoctialTest, Arithmetic)
{
    const BrouwerMeanEqui a(meanKeplerian, mu);
    const BrouwerMeanEqui b{ 1.0 * km, 0.001 * one, 0.001 * one, 0.001 * one, 0.001 * one, 1.0 * deg };

    const BrouwerMeanEqui sum = a + b;
    ASSERT_LT(abs(sum.get_semilatus() - (a.get_semilatus() + 1.0 * km)), 1.0e-9 * km);
    ASSERT_LT(abs((sum - b).get_f() - a.get_f()), 1.0e-12 * one);
    ASSERT_LT(abs((a * 2.0).get_semilatus() - 2.0 * a.get_semilatus()), 1.0e-9 * km);
}

TEST_F(MeanEquinoctialTest, SecularRatesMatchMeanKeplerianRates)
{
    const BrouwerMeanEqui start(meanKeplerian, mu);
    const Time interval = 10.0 * si::second;

    // Advancing in either element set must agree, to second order in the (tiny) angle change over the interval
    const BrouwerMeanEqui viaKeplerian(meanKeplerian + meanKeplerian.get_secular_rates(mu) * interval, mu);
    const BrouwerMeanEqui viaEquinoctial = start + start.get_secular_rates(mu) * interval;

    ASSERT_LT(abs(viaEquinoctial.get_semilatus() - viaKeplerian.get_semilatus()), 1.0e-9 * km);
    ASSERT_LT(abs(viaEquinoctial.get_f() - viaKeplerian.get_f()), 1.0e-9 * one);
    ASSERT_LT(abs(viaEquinoctial.get_g() - viaKeplerian.get_g()), 1.0e-9 * one);
    ASSERT_LT(abs(viaEquinoctial.get_h() - viaKeplerian.get_h()), 1.0e-9 * one);
    ASSERT_LT(abs(viaEquinoctial.get_k() - viaKeplerian.get_k()), 1.0e-9 * one);
    ASSERT_LT(abs(viaEquinoctial.get_mean_longitude() - viaKeplerian.get_mean_longitude()), 1.0e-9 * rad);
}

TEST_F(MeanEquinoctialTest, MatchesPublishedEquinoctialReference)
{
    // Reference from the Basilisk unit test for clElem2eqElem (src/tests/test_orbitalMotion.py,
    // https://github.com/AVSLab/basilisk, ISC licence), which converts the classical elements a = 1000 km, e = 0.2,
    // i = 0.2 rad, Omega = 0.15 rad, omega = 0.5 rad, f = 0.2 rad to equinoctial elements (a, P1, P2, Q1, Q2, l) with
    // P1 = e sin(Omega + omega), P2 = e cos(Omega + omega), Q1 = tan(i/2) sin(Omega), Q2 = tan(i/2) cos(Omega), and
    // publishes P1 = 0.12103728114720790909, P2 = 0.15921675970981119530, Q1 = 0.01499382601880069714,
    // Q2 = 0.09920802187229026126 and the mean longitude l = 0.78093005232114087732 rad. The mean anomaly for f = 0.2 rad
    // follows as l - Omega - omega.
    // The set here is astrea's, so f = P2, g = P1, h = Q2, k = Q1, and the semilatus rectum is a (1 - e^2) = 960 km.
    const BrouwerMeanKepl keplerian{ 1000.0 * km, 0.2 * one, 0.2 * rad, 0.15 * rad, 0.5 * rad, 0.13093005232114087732 * rad };
    const BrouwerMeanEqui elements(keplerian, mu);

    constexpr Unitless TOL = 1.0e-14 * one;
    ASSERT_LT(abs(elements.get_semilatus() - 960.0 * km), 1.0e-11 * km);
    ASSERT_LT(abs(elements.get_f() - 0.15921675970981119530 * one), TOL);
    ASSERT_LT(abs(elements.get_g() - 0.12103728114720790909 * one), TOL);
    ASSERT_LT(abs(elements.get_h() - 0.09920802187229026126 * one), TOL);
    ASSERT_LT(abs(elements.get_k() - 0.01499382601880069714 * one), TOL);
    ASSERT_LT(abs(elements.get_mean_longitude() - 0.78093005232114087732 * rad), TOL * rad);
}

