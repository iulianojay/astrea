

# File Date.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**time**](dir_0abd23a91674297917c73da93ecec0fe.md) **>** [**Date.hpp**](Date_8hpp.md)

[Go to the documentation of this file](Date_8hpp.md)


```C++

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

JulianDate epoch_to_julian_date(const std::string& epoch, const std::string format = "%Y-%m-%d %H:%M:%S");

Angle julian_date_to_sidereal_time(const JulianDate& date);

class Date {

    // Stream
    friend std::ostream& operator<<(std::ostream& os, const Date& obj);

  public:
    using DurationSinceJ2000 = std::chrono::duration<std::int64_t, std::nano>;

    constexpr Date(const JulianDate& jdate = J2000) :
        _sinceJ2000(std::chrono::round<DurationSinceJ2000>(jdate - J2000))
    {
    }

    Date(const std::string& epoch, const std::string& format = "%Y-%m-%d %H:%M:%S") :
        _sinceJ2000(parse_epoch_since_j2000(epoch, format))
    {
    }

    ~Date() = default;

    static const Date now() noexcept;

    Date operator+(const Time& time) const;

    Date& operator+=(const Time& time);

    Date operator-(const Time& time) const;

    Date& operator-=(const Time& time);

    Time operator-(const Date& other) const;

    auto operator<=>(const Date& other) const { return _sinceJ2000 <=> other._sinceJ2000; }

    bool operator==(const Date& other) const { return _sinceJ2000 == other._sinceJ2000; }

    constexpr JulianDate jd() const
    {
        return J2000 + std::chrono::duration_cast<JulianDateClock::duration>(_sinceJ2000);
    }

    double jdn() const
    {
        return J2000.time_since_epoch().count() + std::chrono::floor<std::chrono::days>(_sinceJ2000).count();
    }

    Time seconds_in_local_day() const
    {
        // J2000 falls on a Julian day boundary (noon), so the time since the last boundary comes straight from the count
        return std::chrono::duration<double>(_sinceJ2000 - std::chrono::floor<std::chrono::days>(_sinceJ2000));
    }

    std::chrono::year_month_day year_month_day() const
    {
        return std::chrono::year_month_day(std::chrono::sys_days(std::chrono::floor<std::chrono::days>(sys())));
    }

    int day_of_year() const
    {
        using namespace std::chrono;
        const duration<int, days::period> doy =
            duration_cast<duration<int, days::period>>(floor<days>(sys()) - sys_days{ year_month_day().year() / 1 / 1 });
        return doy.count() + 1; // +1 because day of year starts at 1
    };

    std::chrono::duration<double, std::chrono::days::period> mjd() const
    {
        return (J2000 - MJD0) + std::chrono::duration_cast<std::chrono::duration<double, std::chrono::days::period>>(_sinceJ2000);
    }

    std::chrono::time_point<std::chrono::utc_clock> utc() const { return in_clock<std::chrono::utc_clock>(); }

    std::chrono::time_point<std::chrono::gps_clock> gps() const { return in_clock<std::chrono::gps_clock>(); }

    std::chrono::time_point<std::chrono::tai_clock> tai() const { return in_clock<std::chrono::tai_clock>(); }

    TerrestrialTime tt() const { return in_clock<TerrestrialTimeClock>(); }

    UniversalTime ut1() const { return in_clock<UT1Clock>(); }

    GeocentricCoordinateTime tcg() const { return in_clock<GeocentricCoordinateTimeClock>(); }

    BarycentricDynamicalTime tdb() const { return in_clock<BarycentricDynamicalTimeClock>(); }

    BarycentricCoordinateTime tcb() const { return in_clock<BarycentricCoordinateTimeClock>(); }

    std::chrono::time_point<std::chrono::system_clock> sys() const { return in_clock<std::chrono::system_clock>(); }

    std::string epoch() const;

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

    Angle gmst() const;

    template <IsCelestialBody auto _body_>
    Angle body_sidereal_time() const
    {
        return julian_date_to_body_sidereal_time<_body_>(jd());
    }

  private:
    DurationSinceJ2000 _sinceJ2000; 

    std::chrono::sys_time<std::chrono::duration<double>> get_system_time() const;

    static DurationSinceJ2000 parse_epoch_since_j2000(const std::string& epoch, const std::string& format);
};

} // namespace astro
} // namespace astrea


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
```


