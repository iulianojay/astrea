

# File StateSpec.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**framework**](dir_ea9aed3cba2b3a23cdf23ac27b695596.md) **>** [**StateSpec.hpp**](StateSpec_8hpp.md)

[Go to the documentation of this file](StateSpec_8hpp.md)


```C++

#pragma once

#include <atomic>

namespace astrea {
namespace astro {

consteval unsigned assign_id()
{
    static std::atomic<unsigned> counter{ 0 };
    return ++counter;
}

template <typename OrbitalElements_T, typename Attitude_T = void, typename UserDefinedElements_T = void>
struct StateSpec {
    using OrbitalElements     = OrbitalElements_T;
    using Attitude            = Attitude_T;
    using UserDefinedElements = UserDefinedElements_T;

    static constexpr unsigned id = assign_id();
    static constexpr auto frame  = OrbitalElements::frame;

    // ... validate input types ... //

    consteval std::size_t orbital_elements_size() const { return OrbitalElements::size(); }
    consteval std::size_t attitude_size() const { return std::is_same_v<Attitude, void> ? 0 : Attitude::size(); }
    consteval std::size_t user_defined_elements_size() const
    {
        return std::is_same_v<UserDefinedElements, void> ? 0 : UserDefinedElements::size();
    }
    consteval std::size_t size() const
    {
        return orbital_elements_size() + attitude_size() + user_defined_elements_size();
    }
    consteval bool has_attitude() const { return !std::is_same_v<Attitude, void>; }
    consteval bool has_user_defined_elements() const { return !std::is_same_v<UserDefinedElements, void>; }
};

} // namespace astro
} // namespace astrea
```


