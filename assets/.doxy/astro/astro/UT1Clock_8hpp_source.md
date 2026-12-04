

# File UT1Clock.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**time**](dir_0abd23a91674297917c73da93ecec0fe.md) **>** [**clocks**](dir_9416058a812a1f6f42b7c1308c0ab22d.md) **>** [**UT1Clock.hpp**](UT1Clock_8hpp.md)

[Go to the documentation of this file](UT1Clock_8hpp.md)


```C++

#pragma once

#include <chrono>
#include <ratio>

namespace astrea {
namespace astro {

struct UT1Clock; // Forward declaration

template <class Duration>
using UniversalDateTime = std::chrono::time_point<UT1Clock, Duration>;

struct UT1Clock {
    using rep        = double;        
    using period     = std::ratio<1>; 
    using duration   = std::chrono::duration<rep, period>; 
    using time_point = std::chrono::time_point<UT1Clock>;  

    static constexpr bool is_steady = false; 

    static duration ut1_minus_utc(const std::chrono::sys_time<duration>& utc);

    template <class Duration>
    static auto from_sys(std::chrono::sys_time<Duration> const& timePoint) noexcept
    {
        using namespace std::chrono;
        const auto utc = time_point_cast<UT1Clock::duration>(timePoint);
        return UniversalDateTime<UT1Clock::duration>{ utc.time_since_epoch() + ut1_minus_utc(utc) };
    }

    template <class Duration>
    static auto to_sys(UniversalDateTime<Duration> const& timePoint) noexcept
    {
        using namespace std::chrono;
        const sys_time<UT1Clock::duration> ut1{ duration_cast<UT1Clock::duration>(timePoint.time_since_epoch()) };
        const auto utcEstimate = ut1 - ut1_minus_utc(ut1);
        return ut1 - ut1_minus_utc(utcEstimate);
    }

    static time_point now() noexcept
    {
        using namespace std::chrono;
        return from_sys(system_clock::now());
    }
};

using UniversalTime = UT1Clock::time_point;

} // namespace astro
} // namespace astrea
```


