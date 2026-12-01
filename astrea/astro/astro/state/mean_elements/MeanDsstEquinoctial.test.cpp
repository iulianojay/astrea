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
#include <astro/state/mean_elements/MeanDsstEquinoctial.hpp>
#include <astro/state/mean_elements/MeanKeplerian.hpp>
#include <astro/systems/system_utilities.hpp>

using namespace astrea;
using namespace astro;
using namespace mp_units;
using mp_units::si::cos;
using mp_units::si::sin;
using mp_units::si::tan;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::rad;

namespace {

constexpr auto icrf = frames::earth::icrf;
using DsstBrouwer = MeanDsstEquinoctial<icrf, MeanElementTheory::BROUWER>;
using DsstKozai   = MeanDsstEquinoctial<icrf, MeanElementTheory::KOZAI>;
using BrouwerMean = MeanKeplerian<icrf, MeanElementTheory::BROUWER>;

template <typename T, typename U>
concept CanAdd = requires(T a, U b) { a + b; };

static_assert(DsstBrouwer::theory == MeanElementTheory::BROUWER);
static_assert(CanAdd<DsstBrouwer, DsstBrouwer>);
static_assert(!CanAdd<DsstBrouwer, DsstKozai>);
static_assert(!CanAdd<DsstBrouwer, BrouwerMean>);
static_assert(std::is_constructible_v<DsstBrouwer, BrouwerMean, GravParam>);
static_assert(std::is_constructible_v<BrouwerMean, DsstBrouwer, GravParam>);

} // namespace

class MeanDsstEquinoctialTest : public testing::Test {
  public:
    const GravParam mu = get_mu<icrf.origin>();

    BrouwerMean mean{ 7000.0 * km, 0.01 * one, 45.0 * deg, 40.0 * deg, 80.0 * deg, 30.0 * deg };
};

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

TEST_F(MeanDsstEquinoctialTest, Stream)
{
    const Distance a = 7000.0 * km;
    const Unitless h = 0.001 * one;
    const Unitless k = 0.002 * one;
    const Unitless p = 0.003 * one;
    const Unitless q = 0.004 * one;
    const Angle lon  = 30.0 * deg;
    const DsstBrouwer elements{ a, h, k, p, q, lon };
    std::stringstream ss;
    ss << elements;
    std::stringstream expected;
    expected << "[" << a << ", " << h << ", " << k << ", " << p << ", " << q << ", " << lon << "] (MeanDsstEquinoctial, Brouwer)";
    ASSERT_EQ(ss.str(), expected.str());
}

TEST_F(MeanDsstEquinoctialTest, FromMeanKeplerianMatchesDefinition)
{
    const DsstBrouwer elements(mean, mu);

    const Unitless ecc = 0.01 * one;
    const Angle raan   = 40.0 * deg;
    const Angle w      = 80.0 * deg;
    ASSERT_EQ(elements.get_semimajor(), 7000.0 * km);
    ASSERT_LT(abs(elements.get_h() - ecc * sin(raan + w)), 1.0e-14 * one);
    ASSERT_LT(abs(elements.get_k() - ecc * cos(raan + w)), 1.0e-14 * one);
    ASSERT_LT(abs(elements.get_p() - tan(22.5 * deg) * sin(raan)), 1.0e-14 * one);
    ASSERT_LT(abs(elements.get_q() - tan(22.5 * deg) * cos(raan)), 1.0e-14 * one);
    ASSERT_LT(abs(elements.get_mean_longitude() - 150.0 * deg), 1.0e-12 * rad);
}

TEST_F(MeanDsstEquinoctialTest, RoundTrip)
{
    const BrouwerMean back(DsstBrouwer(mean, mu), mu);

    ASSERT_LT(abs(back.get_semimajor() - mean.get_semimajor()), 1.0e-9 * km);
    ASSERT_LT(abs(back.get_eccentricity() - mean.get_eccentricity()), 1.0e-12 * one);
    ASSERT_LT(abs(back.get_inclination() - mean.get_inclination()), 1.0e-12 * rad);
    ASSERT_LT(abs(back.get_right_ascension() - mean.get_right_ascension()), 1.0e-12 * rad);
    ASSERT_LT(abs(back.get_argument_of_perigee() - mean.get_argument_of_perigee()), 1.0e-12 * rad);
    ASSERT_LT(abs(back.get_mean_anomaly() - mean.get_mean_anomaly()), 1.0e-12 * rad);
}

TEST_F(MeanDsstEquinoctialTest, Arithmetic)
{
    const DsstBrouwer a(mean, mu);
    const DsstBrouwer b{ 1.0 * km, 0.001 * one, 0.001 * one, 0.001 * one, 0.001 * one, 1.0 * deg };

    const DsstBrouwer sum = a + b;
    ASSERT_LT(abs(sum.get_semimajor() - (a.get_semimajor() + 1.0 * km)), 1.0e-9 * km);
    ASSERT_LT(abs((sum - b).get_h() - a.get_h()), 1.0e-14 * one);
}

TEST_F(MeanDsstEquinoctialTest, MatchesPublishedEquinoctialReference)
{
    // Reference from the Basilisk unit test for clElem2eqElem (src/tests/test_orbitalMotion.py,
    // https://github.com/AVSLab/basilisk, ISC licence), which converts the classical elements a = 1000 km, e = 0.2,
    // i = 0.2 rad, Omega = 0.15 rad, omega = 0.5 rad, f = 0.2 rad to equinoctial elements (a, P1, P2, Q1, Q2, l) with
    // P1 = e sin(Omega + omega), P2 = e cos(Omega + omega), Q1 = tan(i/2) sin(Omega), Q2 = tan(i/2) cos(Omega), and
    // publishes P1 = 0.12103728114720790909, P2 = 0.15921675970981119530, Q1 = 0.01499382601880069714,
    // Q2 = 0.09920802187229026126 and the mean longitude l = 0.78093005232114087732 rad. The mean anomaly for f = 0.2 rad
    // follows as l - Omega - omega.
    // The convention of Basilisk's equinoctial set is that of the Draper Semianalytical Satellite Theory: h = P1, k = P2,
    // p = Q1, q = Q2 and the mean longitude lambda = l (Broucke and Cefola, "On the Equinoctial Orbit Elements",
    // Celestial Mechanics 5, 1972).
    const BrouwerMean keplerian{ 1000.0 * km, 0.2 * one, 0.2 * rad, 0.15 * rad, 0.5 * rad, 0.13093005232114087732 * rad };
    const DsstBrouwer elements(keplerian, mu);

    constexpr Unitless TOL = 1.0e-14 * one;
    ASSERT_EQ(elements.get_semimajor(), 1000.0 * km);
    ASSERT_LT(abs(elements.get_h() - 0.12103728114720790909 * one), TOL);
    ASSERT_LT(abs(elements.get_k() - 0.15921675970981119530 * one), TOL);
    ASSERT_LT(abs(elements.get_p() - 0.01499382601880069714 * one), TOL);
    ASSERT_LT(abs(elements.get_q() - 0.09920802187229026126 * one), TOL);
    ASSERT_LT(abs(elements.get_mean_longitude() - 0.78093005232114087732 * rad), TOL * rad);

    // And back
    const BrouwerMean back(elements, mu);
    ASSERT_LT(abs(back.get_eccentricity() - 0.2 * one), TOL);
    ASSERT_LT(abs(back.get_inclination() - 0.2 * rad), TOL * rad);
    ASSERT_LT(abs(back.get_mean_anomaly() - 0.13093005232114087732 * rad), TOL * rad);
}

