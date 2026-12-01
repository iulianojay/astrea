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
#include <astro/state/mean_elements/MeanMotionKeplerian.hpp>
#include <astro/systems/system_utilities.hpp>

using namespace astrea;
using namespace astro;
using namespace mp_units;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::m;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;

namespace {

constexpr auto icrf = frames::earth::icrf;
using Sgp4MeanMotion  = MeanMotionKeplerian<icrf, MeanElementTheory::SGP4>;
using Sgp4Mean        = MeanKeplerian<icrf, MeanElementTheory::SGP4>;
using DsstMeanMotion  = MeanMotionKeplerian<icrf, MeanElementTheory::DSST>;
using DsstMean        = MeanKeplerian<icrf, MeanElementTheory::DSST>;
using KozaiMeanMotion = MeanMotionKeplerian<icrf, MeanElementTheory::KOZAI>;

template <typename T, typename U>
concept CanAdd = requires(T a, U b) { a + b; };

static_assert(Sgp4MeanMotion::theory == MeanElementTheory::SGP4);
static_assert(equivalent(Sgp4MeanMotion::frame, icrf));
static_assert(CanAdd<Sgp4MeanMotion, Sgp4MeanMotion>);
static_assert(!CanAdd<Sgp4MeanMotion, KozaiMeanMotion>);
static_assert(!CanAdd<Sgp4MeanMotion, Sgp4Mean>);
// The mean motion relation is only defined for theories that have a convention for it
static_assert(std::is_constructible_v<Sgp4MeanMotion, Sgp4Mean, GravParam>);
static_assert(std::is_constructible_v<Sgp4Mean, Sgp4MeanMotion, GravParam>);
static_assert(!std::is_constructible_v<DsstMeanMotion, DsstMean, GravParam>);
static_assert(!std::is_constructible_v<DsstMean, DsstMeanMotion, GravParam>);

} // namespace

class MeanMotionKeplerianTest : public testing::Test {
  public:
    const GravParam mu = get_mu<icrf.origin>();

    Sgp4Mean mean{ 7000.0 * km, 0.01 * one, 45.0 * deg, 40.0 * deg, 80.0 * deg, 30.0 * deg };
};

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

TEST_F(MeanMotionKeplerianTest, Stream)
{
    const AngularVelocity n = 0.001 * rad / s;
    const Unitless ecc      = 0.01 * one;
    const Angle inc         = 45.0 * deg;
    const Angle raan        = 40.0 * deg;
    const Angle w           = 80.0 * deg;
    const Angle M           = 30.0 * deg;
    const Sgp4MeanMotion elements{ n, ecc, inc, raan, w, M };
    std::stringstream ss;
    ss << elements;
    std::stringstream expected;
    expected << "[" << n << ", " << ecc << ", " << inc << ", " << raan << ", " << w << ", " << M << "] (MeanMotionKeplerian, SGP4)";
    ASSERT_EQ(ss.str(), expected.str());
}

TEST_F(MeanMotionKeplerianTest, MeanMotionIncludesJ2Correction)
{
    const Sgp4MeanMotion elements(mean, mu);

    // The two-body mean motion is off by the first-order J2 term, which is ~3e-4 for this orbit
    const AngularVelocity twoBody = sqrt(mu / pow<3>(mean.get_semimajor())) * (1.0 * rad);
    const Unitless relativeOffset = abs(elements.get_mean_motion() / twoBody - 1.0 * one);
    ASSERT_GT(relativeOffset, 1.0e-4 * one);
    ASSERT_LT(relativeOffset, 1.0e-3 * one);
}

TEST_F(MeanMotionKeplerianTest, PassesThroughRemainingElements)
{
    const Sgp4MeanMotion elements(mean, mu);
    ASSERT_EQ(elements.get_eccentricity(), mean.get_eccentricity());
    ASSERT_EQ(elements.get_inclination(), mean.get_inclination());
    ASSERT_EQ(elements.get_right_ascension(), mean.get_right_ascension());
    ASSERT_EQ(elements.get_argument_of_perigee(), mean.get_argument_of_perigee());
    ASSERT_EQ(elements.get_mean_anomaly(), mean.get_mean_anomaly());
}

TEST_F(MeanMotionKeplerianTest, RoundTrip)
{
    const Sgp4MeanMotion elements(mean, mu);
    const Sgp4Mean back(elements, mu);
    ASSERT_LT(abs(back.get_semimajor() - mean.get_semimajor()), 1.0e-6 * m);
}

TEST_F(MeanMotionKeplerianTest, RoundTripFromMeanMotion)
{
    // A typical LEO TLE mean motion of 15.5 revolutions per day
    const AngularVelocity n = 15.5 * 2.0 * std::numbers::pi * rad / (86400.0 * s);
    const Sgp4MeanMotion elements{ n, 0.001 * one, 51.6 * deg, 10.0 * deg, 20.0 * deg, 30.0 * deg };
    const Sgp4Mean asMean(elements, mu);
    const Sgp4MeanMotion back(asMean, mu);

    ASSERT_GT(asMean.get_semimajor(), 6700.0 * km);
    ASSERT_LT(asMean.get_semimajor(), 6900.0 * km);
    ASSERT_LT(abs(back.get_mean_motion() - n), 1.0e-15 * rad / s);
}

TEST_F(MeanMotionKeplerianTest, NonPositiveMeanMotionThrows)
{
    const Sgp4MeanMotion elements{ 0.0 * rad / s, 0.001 * one, 51.6 * deg, 10.0 * deg, 20.0 * deg, 30.0 * deg };
    ASSERT_THROW(Sgp4Mean(elements, mu), std::invalid_argument);
}
