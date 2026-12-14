

# File CartesianPartial.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**orbital\_elements**](dir_6eb62f1e639545772a8b9a71f7b1d0b7.md) **>** [**partials**](dir_6f6b40a278ff4f9abf28192f767d3b6f.md) **>** [**CartesianPartial.hpp**](CartesianPartial_8hpp.md)

[Go to the documentation of this file](CartesianPartial_8hpp.md)


```C++

#pragma once

#include <iostream>

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/frames/framework/CartesianVector.hpp>
#include <astro/state/framework/OrbitalElementsInterface.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {

template <IsFrame auto _frame_>
class CartesianPartial
    : public OrbitalElementsInterface<CartesianPartial<_frame_>, Velocity, Velocity, Velocity, Acceleration, Acceleration, Acceleration> {

    using BaseType =
        OrbitalElementsInterface<CartesianPartial<_frame_>, Velocity, Velocity, Velocity, Acceleration, Acceleration, Acceleration>;

    friend std::ostream& operator<<(std::ostream& os, CartesianPartial const& elements)
    {
        os << "[";
        os << elements.get_vx() << ", ";
        os << elements.get_vy() << ", ";
        os << elements.get_vz() << ", ";
        os << elements.get_ax() << ", ";
        os << elements.get_ay() << ", ";
        os << elements.get_az();
        os << "] (CartesianPartial)";
        return os;
    }

  public:
    static constexpr auto frame = _frame_; 
    using BaseType::BaseType;

    CartesianPartial() = default;

    CartesianPartial(const VelocityVector<_frame_>& v, const AccelerationVector<_frame_>& a) :
        BaseType(v[0], v[1], v[2], a[0], a[1], a[2])
    {
    }

    Velocity get_vx() const { return this->template get<0>(); }

    Velocity get_vy() const { return this->template get<1>(); }

    Velocity get_vz() const { return this->template get<2>(); }

    const Acceleration& get_ax() const { return this->template get<3>(); }

    const Acceleration& get_ay() const { return this->template get<4>(); }

    const Acceleration& get_az() const { return this->template get<5>(); }

    Acceleration& get_ax() { return this->template get<3>(); }

    Acceleration& get_ay() { return this->template get<4>(); }

    Acceleration& get_az() { return this->template get<5>(); }
};

} // namespace astro
} // namespace astrea
```


