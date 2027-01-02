/**
 * @file Date.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Date class for handling time in the astrea astro library.
 * @details This class provides functionality for handling dates, including conversions to and from Julian dates,
 *          sidereal time calculations, and various clock conversions.
 * @date 2025-08-02
 *
 * @copyright Copyright (c) 2025-2026 Jay Iuliano
 *
 * The GNU Lesser General Public License (LGPL)
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 *
 */
#pragma once

#include <chrono>
#include <cstdint>
#include <iosfwd>
#include <string>

#include <mp-units/systems/si/chrono.h>

#include <units/units.hpp>

#include <astro/systems/system_concepts.hpp>
#include <astro/time/clocks.hpp>

namespace astrea {
namespace astro {

/**
 * @brief Convert a string representation of a date to a JulianDate object.
 *
 * @param epoch The date string to convert.
 * @param format The format of the date string, default is "%Y-%m-%d %H:%M:%S".
 * @return JulianDate The JulianDate representation of the input date.
 * @throws std::invalid_argument If the epoch does not match the format or contains unparsed trailing characters.
 */
JulianDate epoch_to_julian_date(const std::string& epoch, const std::string format = "%Y-%m-%d %H:%M:%S");

/**
 * @brief Convert a JulianDate to a string representation.
 *
 * @param date The JulianDate to convert.
 * @param format The format of the output string, default is "%Y-%m-%d %H:%M:%S".
 * @return std::string The string representation of the JulianDate.
 *
 * @note: This function uses an expantion that only works for Earth-centric sideral times.
 */
Angle julian_date_to_sidereal_time(const JulianDate& date);

/**
 * @brief Class representing a date in the astrea astro library.
 *
 * This class provides functionality for handling dates, including conversions to and from Julian dates,
 * sidereal time calculations, and various clock conversions.
 *
 * The date is stored as an integer count of nanoseconds since J2000 (on the Julian date scale), so adding, subtracting
 * and comparing dates is exact to the nanosecond. A double Julian date only resolves about 40 microseconds near J2000,
 * which accumulates into metres of drift for solvers that step dates hundreds of times. The integer count covers
 * J2000 +/- 292 years.
 */
class Date {

    // Stream
    friend std::ostream& operator<<(std::ostream& os, const Date& obj);

  public:
    /**
     * @brief The exact storage of a date: integer nanoseconds since J2000
     */
    using DurationSinceJ2000 = std::chrono::duration<std::int64_t, std::nano>;

    /**
     * @brief Construct a Date object from a JulianDate.
     *
     * @param jdate The JulianDate to initialize the Date object.
     */
    constexpr Date(const JulianDate& jdate = J2000) :
        _sinceJ2000(std::chrono::round<DurationSinceJ2000>(jdate - J2000))
    {
    }

    /**
     * @brief Construct a Date object from a JulianDate.
     *
     * @param epoch The JulianDate to initialize the Date object.
     * @param format The format of the date string, default is "%Y-%m-%d %H:%M:%S".
     * @throws std::invalid_argument If the epoch does not match the format or contains unparsed trailing characters.
     */
    Date(const std::string& epoch, const std::string& format = "%Y-%m-%d %H:%M:%S") :
        _sinceJ2000(parse_epoch_since_j2000(epoch, format))
    {
    }

    /**
     * @brief Destructor for Date.
     */
    ~Date() = default;

    /**
     * @brief Get the current date and time as a Date object.
     *
     * @return const Date The current date and time.
     */
    static const Date now() noexcept;

    /**
     * @brief Add a Time object to this Date object.
     *
     * @param time The Time object to add.
     * @return Date A new Date object representing the result of the addition.
     */
    Date operator+(const Time& time) const;

    /**
     * @brief Add a Time object to this Date object in place.
     *
     * @param time The Time object to add.
     * @return Date& A reference to this Date object after the addition.
     */
    Date& operator+=(const Time& time);

    /**
     * @brief Subtract a Time object from this Date object.
     *
     * @param time The Time object to subtract.
     * @return Date A new Date object representing the result of the subtraction.
     */
    Date operator-(const Time& time) const;

    /**
     * @brief Subtract a Time object from this Date object in place.
     *
     * @param time The Time object to subtract.
     * @return Date& A reference to this Date object after the subtraction.
     */
    Date& operator-=(const Time& time);

    /**
     * @brief Subtract another Date object from this Date object.
     *
     * @param other The Date object to subtract.
     * @return Time A Time object representing the difference between the two dates.
     */
    Time operator-(const Date& other) const;

    /**
     * @brief Compare this Date object with another Date object.
     *
     * @param other The Date object to compare with.
     * @return std::strong_ordering A strong ordering result indicating the comparison.
     */
    auto operator<=>(const Date& other) const { return _sinceJ2000 <=> other._sinceJ2000; }

    /**
     * @brief Check if this Date object is equal to another Date object.
     *
     * @param other The Date object to compare with.
     * @return bool True if the two Date objects are equal, false otherwise.
     */
    bool operator==(const Date& other) const { return _sinceJ2000 == other._sinceJ2000; }

    /**
     * @brief Get the Julian date representation of this Date object.
     *
     * @return JulianDate The Julian date representation of this Date object.
     */
    constexpr JulianDate jd() const
    {
        return J2000 + std::chrono::duration_cast<JulianDateClock::duration>(_sinceJ2000);
    }

    /**
     * @brief Get the Julian date in days since the epoch.
     *
     * @return double The Julian date in days since the epoch.
     */
    double jdn() const
    {
        return J2000.time_since_epoch().count() + std::chrono::floor<std::chrono::days>(_sinceJ2000).count();
    }

    /**
     * @brief Get the seconds in the local day for this Date object.
     *
     * @return Time The seconds in the local day for this Date object.
     */
    Time seconds_in_local_day() const
    {
        // J2000 falls on a Julian day boundary (noon), so the time since the last boundary comes straight from the count
        return std::chrono::duration<double>(_sinceJ2000 - std::chrono::floor<std::chrono::days>(_sinceJ2000));
    }

    /**
     * @brief Get the year, month, and day representation of this Date object.
     *
     * @return std::chrono::year_month_day The year, month, and day representation of this Date object.
     */
    std::chrono::year_month_day year_month_day() const
    {
        return std::chrono::year_month_day(std::chrono::sys_days(std::chrono::floor<std::chrono::days>(sys())));
    }

    /**
     * @brief Get the day of the year for this Date object.
     *
     * @return int The day of the year for this Date object, starting from 1.
     */
    int day_of_year() const
    {
        using namespace std::chrono;
        const duration<int, days::period> doy =
            duration_cast<duration<int, days::period>>(floor<days>(sys()) - sys_days{ year_month_day().year() / 1 / 1 });
        return doy.count() + 1; // +1 because day of year starts at 1
    };

    /**
     * @brief Get the Modified Julian Date (MJD) representation of this Date object.
     *
     * @return std::chrono::duration<double, std::chrono::days::period> The Modified Julian Date representation of this Date object.
     */
    std::chrono::duration<double, std::chrono::days::period> mjd() const
    {
        return (J2000 - MJD0) + std::chrono::duration_cast<std::chrono::duration<double, std::chrono::days::period>>(_sinceJ2000);
    }

    /**
     * @brief Get the Date in UTC clock format.
     *
     * @return std::chrono::time_point<std::chrono::utc_clock>
     */
    std::chrono::time_point<std::chrono::utc_clock> utc() const { return in_clock<std::chrono::utc_clock>(); }

    /**
     * @brief Get the Date in GPS clock format.
     *
     * @return std::chrono::time_point<std::chrono::gps_clock>
     */
    std::chrono::time_point<std::chrono::gps_clock> gps() const { return in_clock<std::chrono::gps_clock>(); }

    /**
     * @brief Get the Date in TAI clock format.
     *
     * @return std::chrono::time_point<std::chrono::tai_clock>
     */
    std::chrono::time_point<std::chrono::tai_clock> tai() const { return in_clock<std::chrono::tai_clock>(); }

    /**
     * @brief Get the Date in Terrestrial Time (TT) clock format.
     *
     * @return TerrestrialTime The Date in TT clock format.
     */
    TerrestrialTime tt() const { return in_clock<TerrestrialTimeClock>(); }

    /**
     * @brief Get the Date in Universal Time (UT1) clock format.
     *
     * @return UniversalTime The Date in UT1 clock format.
     */
    UniversalTime ut1() const { return in_clock<UT1Clock>(); }

    /**
     * @brief Get the Date in Geocentric Coordinate Time (TCG) clock format.
     *
     * @return GeocentricCoordinateTime The Date in TCG clock format.
     */
    GeocentricCoordinateTime tcg() const { return in_clock<GeocentricCoordinateTimeClock>(); }

    /**
     * @brief Get the Date in Barycentric Dynamical Time (TDB) clock format.
     *
     * @return BarycentricDynamicalTime The Date in TDB clock format.
     */
    BarycentricDynamicalTime tdb() const { return in_clock<BarycentricDynamicalTimeClock>(); }

    /**
     * @brief Get the Date in Barycentric Coordinate Time (TCB) clock format.
     *
     * @return BarycentricCoordinateTime The Date in TCB clock format.
     */
    BarycentricCoordinateTime tcb() const { return in_clock<BarycentricCoordinateTimeClock>(); }

    /**
     * @brief Get the Date in sys clock format.
     *
     * @return std::chrono::time_point<std::chrono::system_clock>
     */
    std::chrono::time_point<std::chrono::system_clock> sys() const { return in_clock<std::chrono::system_clock>(); }

    /**
     * @brief Get the epoch of this Date object as a string.
     *
     * @return std::string The epoch of this Date object formatted as a string.
     */
    std::string epoch() const;

    /**
     * @brief Get the Date in a specified clock format.
     *
     * Clocks with floating-point durations receive the full-precision value. Clocks with integer durations are
     * rounded to their own resolution.
     *
     * @tparam Clock_T The clock type to convert to.
     * @return std::chrono::time_point<Clock_T> The Date in the specified clock format.
     */
    template <typename Clock_T>
    std::chrono::time_point<Clock_T> in_clock() const
    {
        using namespace std::chrono;
        using Duration       = typename Clock_T::duration;
        const auto timePoint = clock_cast<Clock_T>(get_system_time());
        if constexpr (treat_as_floating_point_v<typename Duration::rep>) {
            return time_point_cast<Duration>(timePoint);
        }
        else {
            return round<Duration>(timePoint);
        }
    }

    /**
     * @brief Get the Greenwich Mean Sidereal Time (GMST) for this Date around Earth.
     *
     * @return Angle The Greenwich Mean Sidereal Time for this Date around Earth.
     */
    Angle gmst() const;

    /**
     * @brief Get the equivalent of GMST for an arbitrary celestial body.
     *
     * Computes the accumulated rotation angle of the body's prime meridian relative to its
     * inertial reference direction since J2000, using the body's rotation rate.
     *
     * @param body The celestial body whose prime meridian angle is desired.
     * @return Angle The body's prime meridian rotation angle, wrapped to [0, 2π).
     */
    template <IsCelestialBody auto _body_>
    Angle body_sidereal_time() const
    {
        return julian_date_to_body_sidereal_time<_body_>(jd());
    }

  private:
    DurationSinceJ2000 _sinceJ2000; //!< Integer nanoseconds since J2000, on the Julian date scale

    /**
     * @brief Get the date on the system clock, in double seconds
     *
     * Double seconds since 1970 resolve about 0.1 microseconds today, and unlike integer nanoseconds on the system
     * clock they do not overflow for dates after 2262.
     *
     * @return std::chrono::sys_time<std::chrono::duration<double>> The date on the system clock
     */
    std::chrono::sys_time<std::chrono::duration<double>> get_system_time() const;

    /**
     * @brief Parse an epoch string into nanoseconds since J2000, without passing through a double Julian date
     *
     * @param epoch The epoch string
     * @param format The format of the epoch string
     * @return DurationSinceJ2000 The time since J2000 of the epoch
     * @throws std::invalid_argument If the epoch does not match the format or contains unparsed trailing characters
     */
    static DurationSinceJ2000 parse_epoch_since_j2000(const std::string& epoch, const std::string& format);
};

} // namespace astro
} // namespace astrea


/**
 * @brief Specialization of mp_units::quantity_point_like_traits for the Date class.
 *
 * This specialization provides the necessary traits for using Date with mp-units.
 */
template <>
struct mp_units::quantity_point_like_traits<astrea::astro::Date> {
    static constexpr auto reference       = non_si::day;
    static constexpr auto point_origin    = astrea::astro::J2K;
    static constexpr bool explicit_import = false;
    static constexpr bool explicit_export = true;
    using rep                             = long double;
    static constexpr rep to_numerical_value(astrea::astro::Date date) { return date.jd().time_since_epoch().count(); }
    static constexpr astrea::astro::Date from_numerical_value(rep v)
    {
        using namespace astrea;
        using namespace astro;
        return Date(JulianDate(JulianDateClock::duration{ v }));
    }
};