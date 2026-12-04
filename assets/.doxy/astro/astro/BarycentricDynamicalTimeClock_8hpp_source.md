

# File BarycentricDynamicalTimeClock.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**time**](dir_0abd23a91674297917c73da93ecec0fe.md) **>** [**clocks**](dir_9416058a812a1f6f42b7c1308c0ab22d.md) **>** [**BarycentricDynamicalTimeClock.hpp**](BarycentricDynamicalTimeClock_8hpp.md)

[Go to the documentation of this file](BarycentricDynamicalTimeClock_8hpp.md)


```C++

#pragma once

#include <chrono>
#include <cmath>
#include <numbers>
#include <ratio>

#include <astro/time/clocks/TerrestrialTimeClock.hpp>

namespace astrea {
namespace astro {

struct BarycentricDynamicalTimeClock; // Forward declaration

template <class Duration>
using BarycentricDynamicalTimePoint = std::chrono::time_point<BarycentricDynamicalTimeClock, Duration>;

struct BarycentricDynamicalTimeClock {
    using rep      = double;        
    using period   = std::ratio<1>; 
    using duration = std::chrono::duration<rep, period>; 
    using time_point = std::chrono::time_point<BarycentricDynamicalTimeClock>; 

    static constexpr bool is_steady = false; 

    template <class Duration>
    static auto from_sys(std::chrono::sys_time<Duration> const& timePoint) noexcept
    {
        const auto tt = TerrestrialTimeClock::from_sys(timePoint).time_since_epoch();
        return BarycentricDynamicalTimePoint<duration>{ tt + tdb_minus_tt(tt) };
    }

    template <class Duration>
    static auto to_sys(BarycentricDynamicalTimePoint<Duration> const& timePoint) noexcept
    {
        const auto tdb = std::chrono::duration_cast<duration>(timePoint.time_since_epoch());
        return TerrestrialTimeClock::to_sys(TerrestrialTimeClock::time_point{ tdb - tdb_minus_tt(tdb) });
    }

    static time_point now() noexcept
    {
        using namespace std::chrono;
        return from_sys(system_clock::now());
    }

  private:
    static duration tdb_minus_tt(const TerrestrialTimeClock::duration& time) noexcept
    {
        using days_d  = std::chrono::duration<rep, std::chrono::days::period>;
        const auto dt = std::chrono::duration_cast<days_d>(time - TerrestrialTimeClock::j2000.time_since_epoch());
        const auto mEarth = (357.53 + 0.9856003 * dt.count()) * (std::numbers::pi / 180.0); // Mean anomaly of the Earth in rad
        return duration{ 0.001658 * std::sin(mEarth) + 0.00001385 * std::sin(2.0 * mEarth) };
    }
};

using BarycentricDynamicalTime = BarycentricDynamicalTimeClock::time_point;

} // namespace astro
} // namespace astrea
```


