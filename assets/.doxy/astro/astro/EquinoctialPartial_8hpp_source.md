

# File EquinoctialPartial.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**orbital\_elements**](dir_6eb62f1e639545772a8b9a71f7b1d0b7.md) **>** [**partials**](dir_6f6b40a278ff4f9abf28192f767d3b6f.md) **>** [**EquinoctialPartial.hpp**](EquinoctialPartial_8hpp.md)

[Go to the documentation of this file](EquinoctialPartial_8hpp.md)


```C++

#pragma once

#include <iostream>

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/state/framework/OrbitalElementsInterface.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {


template <IsFrame auto _frame_>
class EquinoctialPartial
    : public OrbitalElementsInterface<EquinoctialPartial<_frame_>, Velocity, UnitlessPerTime, UnitlessPerTime, UnitlessPerTime, UnitlessPerTime, AngularVelocity> {

    using BaseType =
        OrbitalElementsInterface<EquinoctialPartial<_frame_>, Velocity, UnitlessPerTime, UnitlessPerTime, UnitlessPerTime, UnitlessPerTime, AngularVelocity>;

    friend std::ostream& operator<<(std::ostream& os, EquinoctialPartial const& elements)
    {
        os << "[";
        os << elements.template get<0>() << ", ";
        os << elements.template get<1>() << ", ";
        os << elements.template get<2>() << ", ";
        os << elements.template get<3>() << ", ";
        os << elements.template get<4>() << ", ";
        os << elements.template get<5>();
        os << "] (EquinoctialPartial)";
        return os;
    }

  public:
    static constexpr auto frame = _frame_; 
    using BaseType::BaseType;

    EquinoctialPartial() = default;
};

} // namespace astro
} // namespace astrea
```


