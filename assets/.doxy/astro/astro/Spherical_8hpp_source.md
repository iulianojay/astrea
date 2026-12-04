

# File Spherical.hpp

[**File List**](files.md) **>** [**angular\_elements**](dir_8f2f7499654791f4fc4240f01fb9baf6.md) **>** [**Spherical.hpp**](Spherical_8hpp.md)

[Go to the documentation of this file](Spherical_8hpp.md)


```C++

#pragma once

#include <iosfwd>

#include <mp-units/math.h>
#include <mp-units/systems/si/math.h>

// units
#include <units/units.hpp>

// astro
#include <astro/astro.fwd.hpp>
#include <astro/frames/definitions.hpp>
#include <astro/frames/framework.hpp>
#include <astro/state/framework/AngularElementsInterface.hpp>
#include <astro/state/orbital_elements/OrbitalElements.hpp>
#include <astro/systems/system_concepts.hpp>
#include <astro/systems/system_utilities.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {

template <IsCelestialBody auto _body_>
class Spherical : public AngularElementsInterface<Spherical<_body_>, _body_, Distance, Angle, Angle> {

    using BaseType = AngularElementsInterface<Spherical<_body_>, _body_, Distance, Angle, Angle>;

    friend std::ostream& operator<<(std::ostream& os, Spherical const& elements)
    {
        os << "[";
        os << elements.get_range() << ", ";
        os << elements.get_inclination() << ", ";
        os << elements.get_azimuth();
        os << "] (Spherical)";
        return os;
    }

  public:
    template <IsCelestialBody auto B>
    using Self = Spherical<B>; // For introspection
    using BaseType::BaseType;  // Inherit constructors from the base class
    using BaseType::operator=; // Inherit assignment operator from the base class

    Spherical() = default;

    inline constexpr const Distance& get_range() const { return this->template get<0>(); }

    inline constexpr const Angle& get_inclination() const { return this->template get<1>(); }

    inline constexpr const Angle& get_azimuth() const { return this->template get<2>(); }

    inline constexpr Distance& get_range() { return this->template get<0>(); }

    inline constexpr Angle& get_inclination() { return this->template get<1>(); }

    inline constexpr Angle& get_azimuth() { return this->template get<2>(); }

    inline constexpr void set_range(const Distance& range) { this->template get<0>() = range; }

    inline constexpr void set_inclination(const Angle& inclination) { this->template get<1>() = inclination; }

    inline constexpr void set_azimuth(const Angle& azimuth) { this->template get<2>() = azimuth; }


    template <IsFrame auto _frame_>
        requires(IsBodyFixedFrame<decltype(_frame_)>)
    static inline constexpr std::tuple<Distance, Angle, Angle> from_body_fixed(const RadiusVector<_frame_>& rFixed)
    {
        using mp_units::sqrt;
        using mp_units::si::acos;
        using mp_units::si::unit_symbols::rad;

        const Distance range    = rFixed.norm();
        const Angle inclination = acos(rFixed.get_z() / range);

        const Distance& x = rFixed.get_x();
        const Distance& y = rFixed.get_y();

        Angle azimuth;
        if (x == 0.0 && y == 0.0) { azimuth = 0.0 * rad; }
        else {
            azimuth = acos(x / sqrt(x * x + y * y));
            if (y < 0.0) { azimuth = -azimuth; }
        }
        return std::make_tuple(range, inclination, azimuth);
    }


    template <IsFrame auto _frame_>
        requires(IsBodyFixedFrame<decltype(_frame_)>)
    static inline constexpr RadiusVector<_frame_> to_body_fixed(const Distance& range, const Angle& inclination, const Angle& azimuth)
    {
        using mp_units::si::cos;
        using mp_units::si::sin;

        return RadiusVector<_frame_>(range * sin(inclination) * cos(azimuth), range * sin(inclination) * sin(azimuth), range * cos(inclination));
    }
};

} // namespace astro
} // namespace astrea
```


