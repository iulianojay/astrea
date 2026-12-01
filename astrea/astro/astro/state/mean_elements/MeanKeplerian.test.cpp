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
#include <astro/state/orbital_elements/Keplerian.hpp>
#include <astro/state/mean_elements/MeanKeplerian.hpp>
#include <astro/systems/system_utilities.hpp>
#include <tests/utilities/comparisons.hpp>

using namespace astrea;
using namespace astro;
using namespace mp_units;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::m;
using mp_units::si::unit_symbols::rad;

namespace {

constexpr auto icrf = frames::earth::icrf;
using BrouwerMean   = MeanKeplerian<icrf, MeanElementTheory::BROUWER>;
using KozaiMean     = MeanKeplerian<icrf, MeanElementTheory::KOZAI>;
using Sgp4Mean      = MeanKeplerian<icrf, MeanElementTheory::SGP4>;

template <typename T, typename U>
concept CanAdd = requires(T a, U b) { a + b; };

static_assert(BrouwerMean::theory == MeanElementTheory::BROUWER);
static_assert(equivalent(BrouwerMean::frame, icrf));
static_assert(CanAdd<BrouwerMean, BrouwerMean>);
static_assert(!CanAdd<BrouwerMean, KozaiMean>);
static_assert(!CanAdd<BrouwerMean, Keplerian<icrf>>);
static_assert(!CanAdd<Keplerian<icrf>, BrouwerMean>);
static_assert(std::is_constructible_v<BrouwerMean, Keplerian<icrf>, GravParam>);
static_assert(!std::is_constructible_v<Sgp4Mean, Keplerian<icrf>, GravParam>);
static_assert(std::is_constructible_v<Keplerian<icrf>, BrouwerMean, GravParam>);
static_assert(!std::is_constructible_v<Keplerian<icrf>, Sgp4Mean, GravParam>);

} // namespace

class MeanKeplerianTest : public testing::Test {
  public:
    const GravParam mu = get_mu<icrf.origin>();

    Keplerian<icrf> osculating{ 7000.0 * km, 0.01 * one, 45.0 * deg, 40.0 * deg, 80.0 * deg, 30.0 * deg };
};

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

TEST_F(MeanKeplerianTest, Stream)
{
    const Distance a   = 7000.0 * km;
    const Unitless ecc = 0.01 * one;
    const Angle inc    = 45.0 * deg;
    const Angle raan   = 40.0 * deg;
    const Angle w      = 80.0 * deg;
    const Angle M      = 30.0 * deg;
    const BrouwerMean mean{ a, ecc, inc, raan, w, M };
    std::stringstream ss;
    ss << mean;
    std::stringstream expected;
    expected << "[" << a << ", " << ecc << ", " << inc << ", " << raan << ", " << w << ", " << M << "] (MeanKeplerian, Brouwer)";
    ASSERT_EQ(ss.str(), expected.str());
}

TEST_F(MeanKeplerianTest, Accessors)
{
    const BrouwerMean mean{ 7000.0 * km, 0.01 * one, 45.0 * deg, 40.0 * deg, 80.0 * deg, 30.0 * deg };
    ASSERT_EQ(mean.get_semimajor(), 7000.0 * km);
    ASSERT_EQ(mean.get_eccentricity(), 0.01 * one);
    ASSERT_EQ(mean.get_inclination(), 45.0 * deg);
    ASSERT_EQ(mean.get_right_ascension(), 40.0 * deg);
    ASSERT_EQ(mean.get_argument_of_perigee(), 80.0 * deg);
    ASSERT_EQ(mean.get_mean_anomaly(), 30.0 * deg);
}

TEST_F(MeanKeplerianTest, Arithmetic)
{
    const BrouwerMean a{ 7000.0 * km, 0.01 * one, 45.0 * deg, 40.0 * deg, 80.0 * deg, 30.0 * deg };
    const BrouwerMean b{ 1.0 * km, 0.001 * one, 1.0 * deg, 2.0 * deg, 3.0 * deg, 4.0 * deg };

    const BrouwerMean sum = a + b;
    ASSERT_EQ(sum.get_semimajor(), 7001.0 * km);
    ASSERT_LT(abs(sum.get_mean_anomaly() - 34.0 * deg), 1.0e-12 * rad);
    ASSERT_LT(abs((sum - b).get_semimajor() - a.get_semimajor()), 1.0e-9 * km);
    ASSERT_EQ((a * 2.0).get_semimajor(), 14000.0 * km);
}

TEST_F(MeanKeplerianTest, OsculatingToMeanShortPeriodMagnitude)
{
    const BrouwerMean mean(osculating, mu);

    // Short-period variations of J2 order: kilometers in semimajor axis, but not arbitrarily large
    const Distance deltaA = abs(osculating.get_semimajor() - mean.get_semimajor());
    ASSERT_GT(deltaA, 1.0 * m);
    ASSERT_LT(deltaA, 10.0 * km);
    ASSERT_LT(abs(osculating.get_inclination() - mean.get_inclination()), 0.5 * deg);
}

TEST_F(MeanKeplerianTest, RoundTrip)
{
    const BrouwerMean mean(osculating, mu);
    const Keplerian<icrf> roundTrip(mean, mu);

    // The inverse is first-order, so the round trip closes to O(J2^2)
    ASSERT_LT(abs(roundTrip.get_semimajor() - osculating.get_semimajor()), 50.0 * m);
    ASSERT_LT(abs(roundTrip.get_eccentricity() - osculating.get_eccentricity()), 1.0e-4 * one);
    ASSERT_LT(abs(roundTrip.get_inclination() - osculating.get_inclination()), 0.01 * deg);
    ASSERT_LT(abs(roundTrip.get_right_ascension() - osculating.get_right_ascension()), 0.01 * deg);
    ASSERT_LT(abs(roundTrip.get_argument_of_perigee() - osculating.get_argument_of_perigee()), 0.05 * deg);
    ASSERT_LT(abs(roundTrip.get_true_anomaly() - osculating.get_true_anomaly()), 0.05 * deg);
}

TEST_F(MeanKeplerianTest, RoundTripRetrograde)
{
    const Keplerian<icrf> sunSync{ 7000.0 * km, 0.001 * one, 98.0 * deg, 40.0 * deg, 80.0 * deg, 200.0 * deg };
    const BrouwerMean mean(sunSync, mu);
    const Keplerian<icrf> roundTrip(mean, mu);

    ASSERT_GT(mean.get_inclination(), 90.0 * deg);
    ASSERT_LT(abs(roundTrip.get_semimajor() - sunSync.get_semimajor()), 50.0 * m);
    ASSERT_LT(abs(roundTrip.get_inclination() - sunSync.get_inclination()), 0.01 * deg);
    ASSERT_LT(abs(roundTrip.get_right_ascension() - sunSync.get_right_ascension()), 0.01 * deg);
}

TEST_F(MeanKeplerianTest, CriticalInclinationThrows)
{
    const Keplerian<icrf> critical{ 7000.0 * km, 0.01 * one, 63.4349488229 * deg, 40.0 * deg, 80.0 * deg, 30.0 * deg };
    ASSERT_THROW(BrouwerMean(critical, mu), std::domain_error);
}

TEST_F(MeanKeplerianTest, NonEllipticThrows)
{
    const Keplerian<icrf> hyperbolic{ 7000.0 * km, 1.5 * one, 45.0 * deg, 40.0 * deg, 80.0 * deg, 30.0 * deg };
    ASSERT_THROW(BrouwerMean(hyperbolic, mu), std::invalid_argument);
}

TEST_F(MeanKeplerianTest, SecularRatesSunSynchronousNodalPrecession)
{
    const BrouwerMean sunSync{ 7000.0 * km, 0.0 * one, 97.88 * deg, 0.0 * deg, 0.0 * deg, 0.0 * deg };
    const auto rates = sunSync.get_secular_rates(mu);

    // Sun-synchronous orbits precess one revolution per tropical year
    const AngularVelocity sunRate = 360.0 * deg / (365.2422 * si::day);
    ASSERT_LT(abs(rates.get_right_ascension_rate() - sunRate), 0.02 * sunRate);
    ASSERT_EQ(rates.get_semimajor_rate(), Velocity::zero());
    ASSERT_EQ(rates.get_eccentricity_rate(), UnitlessPerTime::zero());
    ASSERT_EQ(rates.get_inclination_rate(), AngularVelocity::zero());
}

TEST_F(MeanKeplerianTest, SecularRatesCriticalInclinationFreezesPerigee)
{
    const BrouwerMean critical{ 7000.0 * km, 0.01 * one, 63.4349488229 * deg, 40.0 * deg, 80.0 * deg, 30.0 * deg };
    ASSERT_LT(abs(critical.get_secular_rates(mu).get_argument_of_perigee_rate()), 1.0e-12 * rad / si::second);
}

TEST_F(MeanKeplerianTest, SecularRatesAdvanceMeanElements)
{
    const BrouwerMean start{ 7000.0 * km, 0.01 * one, 45.0 * deg, 40.0 * deg, 80.0 * deg, 30.0 * deg };
    const auto rates     = start.get_secular_rates(mu);
    const Time interval  = 600.0 * si::second;
    const BrouwerMean later = start + rates * interval;

    // The mean anomaly advances at the J2-corrected mean motion, a little faster than the two-body rate here
    const AngularVelocity twoBody = sqrt(mu / pow<3>(start.get_semimajor())) * (1.0 * rad);
    ASSERT_NEAR(
        (later.get_mean_anomaly() - start.get_mean_anomaly()).numerical_value_in(rad),
        (rates.get_mean_anomaly_rate() * interval).numerical_value_in(rad),
        1.0e-12
    );
    ASSERT_GT(rates.get_mean_anomaly_rate(), twoBody);
    ASSERT_EQ(later.get_semimajor(), start.get_semimajor());
    ASSERT_EQ(later.get_eccentricity(), start.get_eccentricity());
    ASSERT_EQ(later.get_inclination(), start.get_inclination());
}
