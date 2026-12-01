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
#include <astro/state/mean_elements/MeanDelaunay.hpp>
#include <astro/state/mean_elements/MeanKeplerian.hpp>
#include <astro/systems/system_utilities.hpp>

using namespace astrea;
using namespace astro;
using namespace mp_units;
using mp_units::si::cos;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::rad;

namespace {

constexpr auto icrf = frames::earth::icrf;
using BrouwerDelaunay = MeanDelaunay<icrf, MeanElementTheory::BROUWER>;
using KozaiDelaunay   = MeanDelaunay<icrf, MeanElementTheory::KOZAI>;
using BrouwerMean     = MeanKeplerian<icrf, MeanElementTheory::BROUWER>;

template <typename T, typename U>
concept CanAdd = requires(T a, U b) { a + b; };

static_assert(BrouwerDelaunay::theory == MeanElementTheory::BROUWER);
static_assert(CanAdd<BrouwerDelaunay, BrouwerDelaunay>);
static_assert(!CanAdd<BrouwerDelaunay, KozaiDelaunay>);
static_assert(!CanAdd<BrouwerDelaunay, BrouwerMean>);
static_assert(std::is_constructible_v<BrouwerDelaunay, BrouwerMean, GravParam>);
static_assert(std::is_constructible_v<BrouwerMean, BrouwerDelaunay, GravParam>);

} // namespace

class MeanDelaunayTest : public testing::Test {
  public:
    const GravParam mu = get_mu<icrf.origin>();

    BrouwerMean mean{ 7000.0 * km, 0.01 * one, 45.0 * deg, 40.0 * deg, 80.0 * deg, 30.0 * deg };
};

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

TEST_F(MeanDelaunayTest, Stream)
{
    const SpecificAngularMomentum L = 51000.0 * km * km / si::second;
    const SpecificAngularMomentum G = 50000.0 * km * km / si::second;
    const SpecificAngularMomentum H = 40000.0 * km * km / si::second;
    const Angle l                   = 30.0 * deg;
    const Angle g                   = 80.0 * deg;
    const Angle h                   = 40.0 * deg;
    const BrouwerDelaunay elements{ L, G, H, l, g, h };
    std::stringstream ss;
    ss << elements;
    std::stringstream expected;
    expected << "[" << L << ", " << G << ", " << H << ", " << l << ", " << g << ", " << h << "] (MeanDelaunay, Brouwer)";
    ASSERT_EQ(ss.str(), expected.str());
}

TEST_F(MeanDelaunayTest, FromMeanKeplerianMatchesDefinition)
{
    const BrouwerDelaunay elements(mean, mu);

    const SpecificAngularMomentum L = sqrt(mu * 7000.0 * km);
    const SpecificAngularMomentum G = L * sqrt(1.0 * one - 0.01 * one * 0.01 * one);
    ASSERT_LT(abs(elements.get_L() - L), 1.0e-9 * km * km / si::second);
    ASSERT_LT(abs(elements.get_G() - G), 1.0e-9 * km * km / si::second);
    ASSERT_LT(abs(elements.get_H() - G * cos(45.0 * deg)), 1.0e-9 * km * km / si::second);
    ASSERT_EQ(elements.get_mean_anomaly(), 30.0 * deg);
    ASSERT_EQ(elements.get_argument_of_perigee(), 80.0 * deg);
    ASSERT_EQ(elements.get_right_ascension(), 40.0 * deg);
}

TEST_F(MeanDelaunayTest, RoundTrip)
{
    const BrouwerMean back(BrouwerDelaunay(mean, mu), mu);

    ASSERT_LT(abs(back.get_semimajor() - mean.get_semimajor()), 1.0e-9 * km);
    ASSERT_LT(abs(back.get_eccentricity() - mean.get_eccentricity()), 1.0e-10 * one);
    ASSERT_LT(abs(back.get_inclination() - mean.get_inclination()), 1.0e-12 * rad);
    ASSERT_LT(abs(back.get_right_ascension() - mean.get_right_ascension()), 1.0e-12 * rad);
    ASSERT_LT(abs(back.get_argument_of_perigee() - mean.get_argument_of_perigee()), 1.0e-12 * rad);
    ASSERT_LT(abs(back.get_mean_anomaly() - mean.get_mean_anomaly()), 1.0e-12 * rad);
}

TEST_F(MeanDelaunayTest, CircularEquatorialDoesNotProduceNaN)
{
    const BrouwerMean circular{ 7000.0 * km, 0.0 * one, 0.0 * deg, 0.0 * deg, 0.0 * deg, 30.0 * deg };
    const BrouwerMean back(BrouwerDelaunay(circular, mu), mu);

    ASSERT_EQ(back.get_eccentricity(), 0.0 * one);
    ASSERT_LT(abs(back.get_inclination()), 1.0e-12 * rad);
}

TEST_F(MeanDelaunayTest, Arithmetic)
{
    const BrouwerDelaunay a(mean, mu);
    const BrouwerDelaunay b(BrouwerMean{ 100.0 * km, 0.001 * one, 1.0 * deg, 1.0 * deg, 1.0 * deg, 1.0 * deg }, mu);

    const BrouwerDelaunay sum = a + b;
    ASSERT_LT(abs(sum.get_L() - (a.get_L() + b.get_L())), 1.0e-9 * km * km / si::second);
    ASSERT_LT(abs((sum - b).get_G() - a.get_G()), 1.0e-6 * km * km / si::second);
}
