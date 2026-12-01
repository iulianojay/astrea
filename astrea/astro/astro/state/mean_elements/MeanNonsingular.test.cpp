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
