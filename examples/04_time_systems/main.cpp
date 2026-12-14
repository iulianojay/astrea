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

#include <iostream>

#include <units/units.hpp>

#include <astro/astro.hpp>

using namespace astrea;
using namespace astro;
using namespace mp_units;

using mp_units::non_si::day;
using mp_units::si::unit_symbols::s;

int main()
{
    // Astrea handles time by piggybacking on top of mp-units time systems
    // combined with a slightly modified version of Howard Hinnant's julian date clock.

    // The default Date is J2000
    const Date date;

    // But users can create Date objects from any supported clock type
    // or from calendar date strings
    Date now = Date::now();
    Date fromString{ "2024-01-01 00:00:00" };                               // UTC by default
    Date fromFormattedString{ "2024-01-01 00:00:00", "%Y-%m-%d %H:%M:%S" }; // Users can use custom formats

    // Under the hood, the Date class stores time values as a Julian date, and
    // uses std::chrono to handle precision and duration arithmetic.
    std::cout << "Default Date (J2000): " << date << std::endl;
    std::cout << "Calendar Date: " << date.epoch() << std::endl;
    std::cout << "Julian Day Number: " << date.jdn() << std::endl;
    std::cout << "Modified Julian Date: " << date.mjd() << std::endl;
    std::cout << "GMST: " << date.gmst() << std::endl;
    std::cout << "UT1: " << date.ut1() << std::endl;

    // Convert to various clock types
    const auto julianDate = date.jd();
    const auto utc        = date.utc();
    const auto gps        = date.gps();
    const auto sys        = date.sys();
    const auto tai        = date.tai();
    const auto tt         = date.tt();

    // Users can also convert to other clock types manually
    auto highResClockTime = date.in_clock<std::chrono::high_resolution_clock>();

    // The Date class also seamlessly integrates with mp-units time quantities and std::chrono duration shortcuts.
    std::cout << "One day after J2000: " << date + 1.0 * day << std::endl;
    std::cout << "3 minutes and 7 seconds before J2000: " << date - 7.0 * s - minutes(3.0) << std::endl;

    Date oneDayLater = date + 1.0 * day;
    std::cout << "Time between J2000 and 1 day after: " << (oneDayLater - date) << std::endl;

    return 0;
}