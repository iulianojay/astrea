

# File Date.cpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**time**](dir_0abd23a91674297917c73da93ecec0fe.md) **>** [**Date.cpp**](Date_8cpp.md)

[Go to the documentation of this file](Date_8cpp.md)


```C++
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

#include <astro/time/Date.hpp>

#include <chrono>
#include <format>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

#include <mp-units/math.h>

#include <astro/systems/celestial_bodies/Earth/Earth.hpp>
#include <astro/utilities/conversions.hpp>

using namespace mp_units;

namespace astrea {
namespace astro {

namespace {

// J2000 on the system clock: the Julian date scale, like the system clock, has no leap seconds
constexpr std::chrono::sys_time<Date::DurationSinceJ2000> J2000_SYSTEM_TIME =
    std::chrono::sys_days{ std::chrono::January / 1 / 2000 } + std::chrono::hours{ 12 };

Date::DurationSinceJ2000 round_to_date_resolution(const Time& time)
{
    return std::chrono::round<Date::DurationSinceJ2000>(std::chrono::duration<double>(time));
}

} // namespace

// Stream
std::ostream& operator<<(std::ostream& os, const Date& obj)
{
    os << obj.epoch();
    return os;
}

// Utility operators
Date Date::operator+(const Time& time) const
{
    Date result = *this;
    result += time;
    return result;
}
Date& Date::operator+=(const Time& time)
{
    _sinceJ2000 += round_to_date_resolution(time);
    return *this;
}
Date Date::operator-(const Time& time) const
{
    Date result = *this;
    result -= time;
    return result;
}
Date& Date::operator-=(const Time& time)
{
    _sinceJ2000 -= round_to_date_resolution(time);
    return *this;
}

Time Date::operator-(const Date& other) const { return std::chrono::duration<double>(_sinceJ2000 - other._sinceJ2000); }

// Conversions
std::string Date::epoch() const
{
    using namespace std::chrono;

    // Integer milliseconds on the system clock cover any date a Date can hold
    const auto sysTime = time_point_cast<std::chrono::milliseconds>(J2000_SYSTEM_TIME) + round<std::chrono::milliseconds>(_sinceJ2000);
    std::stringstream ss;
    ss << sysTime;
    return ss.str();
}

Angle Date::gmst() const
{
    using namespace std::chrono;

    // Sidereal time is a function of UT1. UT1Clock shares the system clock epoch, so reading the UT1 count on the
    // system clock gives the Julian date on the UT1 scale. Not rounded like in_clock, since 1 ms is ~0.5 m at the equator.
    const auto ut1 = clock_cast<UT1Clock>(get_system_time());
    return julian_date_to_sidereal_time(clock_cast<JulianDateClock>(sys_time<UT1Clock::duration>{ ut1.time_since_epoch() }));
}

std::chrono::sys_time<std::chrono::duration<double>> Date::get_system_time() const
{
    using namespace std::chrono;
    return time_point_cast<duration<double>>(J2000_SYSTEM_TIME) + duration<double>(_sinceJ2000);
}

Date::DurationSinceJ2000 Date::parse_epoch_since_j2000(const std::string& epoch, const std::string& format)
{
    using namespace std::chrono;

    // Stream date string into time point. Microseconds lets %S read up to 6 fractional digits without the
    // narrow year range of nanoseconds.
    std::istringstream epochStream{ epoch };
    sys_time<std::chrono::microseconds> systemTime;
    epochStream >> std::chrono::parse(format, systemTime);
    if (epochStream.fail() || !(epochStream >> std::ws).eof()) {
        throw std::invalid_argument(std::format("Failed to parse epoch \"{}\" with format \"{}\".", epoch, format));
    }

    // Both sides are integer counts, so the offset from J2000 is exact
    return systemTime - J2000_SYSTEM_TIME;
}

// General conversions
JulianDate epoch_to_julian_date(const std::string& epoch, const std::string format) { return Date(epoch, format).jd(); }


const Date Date::now() noexcept { return JulianDateClock::now(); }


Angle julian_date_to_sidereal_time(const JulianDate& julianDate)
{
    using astrea::units::unit_symbols::jc;
    using mp_units::non_si::day;
    using mp_units::si::unit_symbols::deg;

    const Time julianDay = julianDate.time_since_epoch().count() * day;

    // UT = (fraction of current Julian Day since 00:00:00 in days) / (body rotation rate in deg/day ratioed to Earth's)
    static const Time halfDay = 0.5 * day;
    const Time universalTime  = (julianDay - (floor<day>(julianDay + halfDay) - halfDay));

    // Greenwich Universal Time
    const Time julianDay0 = julianDay - universalTime; // julian day number on this julian date

    // TODO: This difference can be done, somehow, with mp_units mechanisms
    const auto T0JulianCenturies = julianDay0 - J2000.time_since_epoch().count() * day;
    const auto T0                = T0JulianCenturies / jc;

    const Angle greenwichUniversalTime =
        (100.4606184 * one + 36000.77005361 * T0 + 0.00038793 * T0 * T0 - 2.583e-8 * T0 * T0 * T0) * deg;

    // GST
    static const AngularVelocity earthRotRate = get_rotation_rate<planets::Earth>();
    const Angle greenwichSiderealTime         = wrap_angle(greenwichUniversalTime + earthRotRate * universalTime);

    return greenwichSiderealTime;
}

} // namespace astro
} // namespace astrea
```


