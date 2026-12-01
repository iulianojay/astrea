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
#include <astro/state/mean_elements/MeanKeplerian.hpp>
#include <astro/state/mean_elements/MeanNonsingular.hpp>
#include <astro/systems/system_utilities.hpp>

using namespace astrea;
using namespace astro;
using namespace mp_units;
using mp_units::si::cos;
using mp_units::si::sin;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::rad;

namespace {

constexpr auto icrf = frames::earth::icrf;
using BrouwerNonsingular = MeanNonsingular<icrf, MeanElementTheory::BROUWER>;
using KozaiNonsingular   = MeanNonsingular<icrf, MeanElementTheory::KOZAI>;
using BrouwerMean        = MeanKeplerian<icrf, MeanElementTheory::BROUWER>;

template <typename T, typename U>
concept CanAdd = requires(T a, U b) { a + b; };

static_assert(BrouwerNonsingular::theory == MeanElementTheory::BROUWER);
static_assert(CanAdd<BrouwerNonsingular, BrouwerNonsingular>);
static_assert(!CanAdd<BrouwerNonsingular, KozaiNonsingular>);
static_assert(!CanAdd<BrouwerNonsingular, BrouwerMean>);
static_assert(std::is_constructible_v<BrouwerNonsingular, BrouwerMean, GravParam>);
static_assert(std::is_constructible_v<BrouwerMean, BrouwerNonsingular, GravParam>);

} // namespace

class MeanNonsingularTest : public testing::Test {
  public:
    const GravParam mu = get_mu<icrf.origin>();

    BrouwerMean mean{ 7000.0 * km, 0.01 * one, 45.0 * deg, 40.0 * deg, 80.0 * deg, 30.0 * deg };
};

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

TEST_F(MeanNonsingularTest, Stream)
{
    const Distance a    = 7000.0 * km;
    const Angle theta   = 110.0 * deg;
    const Angle inc     = 45.0 * deg;
    const Unitless q1   = 0.001 * one;
    const Unitless q2   = 0.002 * one;
    const Angle raan    = 40.0 * deg;
    const BrouwerNonsingular elements{ a, theta, inc, q1, q2, raan };
    std::stringstream ss;
    ss << elements;
    std::stringstream expected;
    expected << "[" << a << ", " << theta << ", " << inc << ", " << q1 << ", " << q2 << ", " << raan << "] (MeanNonsingular, Brouwer)";
    ASSERT_EQ(ss.str(), expected.str());
}

TEST_F(MeanNonsingularTest, FromMeanKeplerianMatchesDefinition)
{
    const BrouwerNonsingular elements(mean, mu);

    ASSERT_EQ(elements.get_semimajor(), 7000.0 * km);
    ASSERT_EQ(elements.get_inclination(), 45.0 * deg);
    ASSERT_EQ(elements.get_right_ascension(), 40.0 * deg);
    ASSERT_LT(abs(elements.get_argument_of_latitude() - 110.0 * deg), 1.0e-12 * rad);
    ASSERT_LT(abs(elements.get_q1() - 0.01 * cos(80.0 * deg)), 1.0e-14 * one);
    ASSERT_LT(abs(elements.get_q2() - 0.01 * sin(80.0 * deg)), 1.0e-14 * one);
}

TEST_F(MeanNonsingularTest, RoundTrip)
{
    const BrouwerMean back(BrouwerNonsingular(mean, mu), mu);

    ASSERT_LT(abs(back.get_semimajor() - mean.get_semimajor()), 1.0e-9 * km);
    ASSERT_LT(abs(back.get_eccentricity() - mean.get_eccentricity()), 1.0e-12 * one);
    ASSERT_LT(abs(back.get_inclination() - mean.get_inclination()), 1.0e-12 * rad);
    ASSERT_LT(abs(back.get_right_ascension() - mean.get_right_ascension()), 1.0e-12 * rad);
    ASSERT_LT(abs(back.get_argument_of_perigee() - mean.get_argument_of_perigee()), 1.0e-12 * rad);
    ASSERT_LT(abs(back.get_mean_anomaly() - mean.get_mean_anomaly()), 1.0e-12 * rad);
}

TEST_F(MeanNonsingularTest, RegularForCircularOrbit)
{
    const BrouwerMean circular{ 7000.0 * km, 0.0 * one, 45.0 * deg, 40.0 * deg, 0.0 * deg, 30.0 * deg };
    const BrouwerNonsingular elements(circular, mu);
    ASSERT_EQ(elements.get_q1(), 0.0 * one);
    ASSERT_EQ(elements.get_q2(), 0.0 * one);
    ASSERT_LT(abs(elements.get_argument_of_latitude() - 30.0 * deg), 1.0e-12 * rad);
}

TEST_F(MeanNonsingularTest, Arithmetic)
{
    const BrouwerNonsingular a(mean, mu);
    const BrouwerNonsingular b{ 1.0 * km, 1.0 * deg, 1.0 * deg, 0.001 * one, 0.001 * one, 1.0 * deg };

    const BrouwerNonsingular sum = a + b;
    ASSERT_LT(abs(sum.get_semimajor() - (a.get_semimajor() + 1.0 * km)), 1.0e-9 * km);
    ASSERT_LT(abs((sum - b).get_q1() - a.get_q1()), 1.0e-14 * one);
}

TEST_F(MeanNonsingularTest, MatchesDefinition)
{
    // The mean nonsingular elements (a, theta, i, q1, q2, Omega), with theta = omega + M, q1 = e cos(omega) and
    // q2 = e sin(omega), of H. Schaub, S.R. Vadali, J.L. Junkins, K.T. Alfriend, "Spacecraft Formation Flying Control
    // Using Mean Orbit Elements", Journal of the Astronautical Sciences 48(1), 2000, pp. 69-87. I found no published
    // numerical example, so the expected values were evaluated from those definitions with a separate (Python double
    // precision) implementation, for a = 7000 km, e = 0.01, i = 45, Omega = 40, omega = 80 and M = 30 degrees.
    const BrouwerNonsingular elements(mean, mu);

    constexpr Unitless TOL = 1.0e-14 * one;
    ASSERT_EQ(elements.get_semimajor(), 7000.0 * km);
    ASSERT_LT(abs(elements.get_argument_of_latitude() - 1.9198621771937625 * rad), TOL * rad);
    ASSERT_LT(abs(elements.get_q1() - 0.0017364817766693042 * one), TOL);
    ASSERT_LT(abs(elements.get_q2() - 0.00984807753012208 * one), TOL);
}

TEST_F(MeanNonsingularTest, MatchesPublishedMeanLongitude)
{
    // The mean argument of latitude is the mean longitude less the node, theta = l - Omega. Basilisk's clElem2eqElem unit
    // test (src/tests/test_orbitalMotion.py, https://github.com/AVSLab/basilisk, ISC licence) publishes the mean
    // longitude l = 0.78093005232114087732 rad for a = 1000 km, e = 0.2, i = 0.2 rad, Omega = 0.15 rad, omega = 0.5 rad and
    // f = 0.2 rad, so theta = 0.63093005232114087732 rad. q1 and q2 follow from e and omega.
    const BrouwerMean keplerian{ 1000.0 * km, 0.2 * one, 0.2 * rad, 0.15 * rad, 0.5 * rad, 0.13093005232114087732 * rad };
    const BrouwerNonsingular elements(keplerian, mu);

    constexpr Unitless TOL = 1.0e-14 * one;
    ASSERT_LT(abs(elements.get_argument_of_latitude() - 0.63093005232114087732 * rad), TOL * rad);
    ASSERT_LT(abs(elements.get_q1() - 0.17551651237807456 * one), TOL);
    ASSERT_LT(abs(elements.get_q2() - 0.0958851077208406 * one), TOL);
}

