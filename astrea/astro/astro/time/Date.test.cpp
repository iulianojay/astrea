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

#include <astro/time/Date.hpp>

using namespace astrea;
using namespace astro;

using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;

class DateTest : public testing::Test {
  public:
    DateTest() {}

    void SetUp() override { now = Date::now(); }

    Date now;
    const Unitless REL_TOL = 1.0e-4;
};


int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}


TEST_F(DateTest, ArithmeticIsExactToTheNanosecond)
{
    // A double Julian date near 2020 only resolves ~40 us, so this round trip used to miss by tens of microseconds
    const Date date("2020-06-15 03:17:42.123456");
    const Time step = 81.0123456789 * s;
    EXPECT_NEAR(((date + step) - date).numerical_value_in(s), step.numerical_value_in(s), 1.0e-9);

    // One nanosecond is enough to order and distinguish two dates
    const Date later = date + 1.0e-9 * s;
    EXPECT_LT(date, later);
    EXPECT_NE(date, later);
    EXPECT_EQ(later - 1.0e-9 * s, date);
}

TEST_F(DateTest, RepeatedSteppingDoesNotDrift)
{
    // Each step rounds to the nearest nanosecond, so a thousand steps drift by at most half a microsecond
    const Date start("2020-06-15 03:17:42");
    const Time step = 81.0123456789 * s;
    Date date       = start;
    for (int ii = 0; ii < 1000; ++ii) {
        date += step;
    }
    EXPECT_NEAR((date - start).numerical_value_in(s), 1000.0 * step.numerical_value_in(s), 5.0e-7);
}

TEST_F(DateTest, EpochToJulianDate) { ASSERT_EQ(epoch_to_julian_date("2000-01-01 12:00:00.0"), J2000); }

TEST_F(DateTest, EpochToJulianDateCustomFormat)
{
    ASSERT_EQ(epoch_to_julian_date("2000-01-01T12:00:00.000Z", "%Y-%m-%dT%H:%M:%SZ"), J2000);
}

TEST_F(DateTest, EpochToJulianDateSubMillisecondDigits)
{
    // Double-precision Julian dates resolve ~40 us near J2000; millisecond rounding would be off by 470 us.
    const Date start("2000-01-01 12:00:00");
    ASSERT_NEAR((Date("2000-01-01 12:00:00.23847") - start).numerical_value_in(s), 0.23847, 1.0e-4);
}

TEST_F(DateTest, EpochToJulianDateRejectsInvalidEpoch)
{
    ASSERT_THROW(epoch_to_julian_date("not a date"), std::invalid_argument);
    ASSERT_THROW(epoch_to_julian_date("2000-01-01T12:00:00Z"), std::invalid_argument);
    ASSERT_THROW(epoch_to_julian_date("2000-13-01 12:00:00"), std::invalid_argument);
    ASSERT_THROW(epoch_to_julian_date("2000-01-01 12:00:00Z"), std::invalid_argument);
    ASSERT_THROW(Date("2000-01-01"), std::invalid_argument);
}

TEST_F(DateTest, JulianDateToSiderealTime)
{
    // Vallado, Ex. 3-5
    Date date("1992-08-20 12:14:00.0");
    ASSERT_TRUE(math::nearly_equal(julian_date_to_sidereal_time(date.jd()), Angle(152.57878 * deg), REL_TOL));
}

TEST_F(DateTest, DefaultConstructor) { ASSERT_NO_THROW(Date()); }

TEST_F(DateTest, StringConstructor) { ASSERT_NO_THROW(Date("2000-01-01 12:00:00.0")); }

TEST_F(DateTest, JulianDateConstructor) { ASSERT_NO_THROW(Date(J2000)); }

TEST_F(DateTest, Now) { ASSERT_LE(Date::now(), Date(JulianDateClock::now())); }

TEST_F(DateTest, Addition) { ASSERT_LE(now, now + seconds(10.0)); }

TEST_F(DateTest, InPlaceAddition)
{
    const auto nowCopy = now;
    now += seconds(10.0);
    ASSERT_LE(nowCopy, now);
}

TEST_F(DateTest, TimeSubtraction) { ASSERT_LE(now - seconds(10.0), now); }

TEST_F(DateTest, InPlaceTimeSubtraction)
{
    const auto nowCopy = now;
    now -= seconds(10.0);
    ASSERT_LE(now, nowCopy);
}

TEST_F(DateTest, DateSubtraction)
{
    const Date nowPlusTen = now + seconds(10.0);
    const Time diff       = nowPlusTen - now;
    ASSERT_TRUE(math::nearly_equal(diff, 10.0 * s, REL_TOL));
}

TEST_F(DateTest, SpaceshipOperator)
{
    ASSERT_LT(now, Date::now() + seconds(10.0));
    ASSERT_GT(Date::now() + seconds(10.0), now);
}

TEST_F(DateTest, Equality) { ASSERT_EQ(now, now + seconds(10.0) - seconds(10.0)); }

TEST_F(DateTest, JulianDate) { ASSERT_EQ(Date(J2000).jd(), J2000); }

TEST_F(DateTest, JulianDayNumber)
{
    ASSERT_EQ(Date(J2000).jdn(), std::chrono::floor<std::chrono::days>(J2000).time_since_epoch().count());
}

TEST_F(DateTest, MeanJulianDate) { ASSERT_EQ(Date(J2000).mjd(), J2000 - MJD0); }

TEST_F(DateTest, UTC)
{
    ASSERT_LE(std::chrono::round<std::chrono::seconds>(now.utc()), std::chrono::round<std::chrono::seconds>(std::chrono::utc_clock::now()));
}

TEST_F(DateTest, GPS)
{
    ASSERT_LE(std::chrono::round<std::chrono::seconds>(now.gps()), std::chrono::round<std::chrono::seconds>(std::chrono::gps_clock::now()));
}

TEST_F(DateTest, TAI)
{
    ASSERT_LE(std::chrono::round<std::chrono::seconds>(now.tai()), std::chrono::round<std::chrono::seconds>(std::chrono::tai_clock::now()));
}

TEST_F(DateTest, SYS)
{
    ASSERT_LE(std::chrono::round<std::chrono::seconds>(now.sys()), std::chrono::round<std::chrono::seconds>(std::chrono::system_clock::now()));
}

TEST_F(DateTest, TT)
{
    // TT = TAI + 32.184 s
    const double tt_secs  = std::chrono::duration<double>(now.tt().time_since_epoch()).count();
    const double tai_secs = std::chrono::duration<double>(now.tai().time_since_epoch()).count();
    ASSERT_NEAR(tt_secs - tai_secs, astro::TerrestrialTimeClock::tt_tai_offset.count(), 1e-3);
}

TEST_F(DateTest, Epoch) { ASSERT_EQ(Date(J2000).epoch(), "2000-01-01 12:00:00.000"); }

TEST_F(DateTest, ClockConversionsKeepSubMillisecondPrecision)
{
    // Millisecond rounding would put the 0.23847 s offset 470 us off; double Julian dates resolve ~40 us.
    const Date start("2000-01-01 12:00:00");
    const Date later("2000-01-01 12:00:00.23847");
    ASSERT_NEAR(std::chrono::duration<double>(later.tt() - start.tt()).count(), 0.23847, 1.0e-4);
    ASSERT_NEAR(std::chrono::duration<double>(later.sys() - start.sys()).count(), 0.23847, 1.0e-4);
}

TEST_F(DateTest, GMST)
{
    ASSERT_TRUE(math::nearly_equal(Date(J2000).gmst(), Angle(4.89496 * rad), REL_TOL)); // Is this right? Who knows
}

TEST_F(DateTest, GmstMatchesNasa6DofOrbit03AEpoch)
{
    // Source: NASA 6DOF Orbit_03A checkcase row at t=0.
    const Date date("2007/324:00:00:00", "%Y/%j:%H:%M:%S");
    const Angle expectedGmst = 1.02331933954551 * rad;

    ASSERT_TRUE(math::nearly_equal(date.gmst(), expectedGmst, REL_TOL));
}
