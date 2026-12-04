

# File frame\_registry.fwd.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**frames**](dir_45ba6462728f0c3fdeb841915d341ea3.md) **>** [**definitions**](dir_0fbce91be2e6463cb25c5b2d70c0c29c.md) **>** [**frame\_registry.fwd.hpp**](frame__registry_8fwd_8hpp.md)

[Go to the documentation of this file](frame__registry_8fwd_8hpp.md)


```C++

#pragma once

#include <astro/frames/definitions/axes.hpp>
#include <astro/systems/celestial_bodies_impl.hpp>

#include <tuple>

namespace astrea {
namespace astro {

template <typename = void>
struct ExtraRegisteredFrames {
    using type = std::tuple<>;
};

template <typename = void>
struct PrimaryFrameSelection {
    static constexpr auto body = planets::Earth;
    static constexpr auto axis = axes::icrf;
};

} // namespace astro
} // namespace astrea
```


