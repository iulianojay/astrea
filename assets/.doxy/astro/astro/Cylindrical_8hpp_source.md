

# File Cylindrical.hpp

[**File List**](files.md) **>** [**angular\_elements**](dir_8f2f7499654791f4fc4240f01fb9baf6.md) **>** [**Cylindrical.hpp**](Cylindrical_8hpp.md)

[Go to the documentation of this file](Cylindrical_8hpp.md)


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
class Cylindrical : public AngularElementsInterface<Cylindrical<_body_>, _body_, Distance, Angle, Distance> {

    using BaseType = AngularElementsInterface<Cylindrical<_body_>, _body_, Distance, Angle, Distance>;

    friend std::ostream& operator<<(std::ostream& os, Cylindrical const& elements)
    {
        os << "[";
        os << elements.get_range() << ", ";
        os << elements.get_azimuth() << ", ";
        os << elements.get_elevation();
        os << "] (Cylindrical)";
        return os;
    }

  public:
    template <IsCelestialBody auto B>
    using Self = Cylindrical<B>; // For introspection
    using BaseType::BaseType;    // Inherit constructors from the base class
    using BaseType::operator=;   // Inherit assignment operator from the base class

    Cylindrical() = default;

    inline constexpr const Distance& get_range() const { return this->template get<0>(); }

    inline constexpr const Angle& get_azimuth() const { return this->template get<1>(); }

    inline constexpr const Distance& get_elevation() const { return this->template get<2>(); }

    inline constexpr Distance& get_range() { return this->template get<0>(); }

    inline constexpr Angle& get_azimuth() { return this->template get<1>(); }

    inline constexpr Distance& get_elevation() { return this->template get<2>(); }

    inline void set_range(const Distance& range) { this->template get<0>() = range; }

    inline void set_azimuth(const Angle& azimuth) { this->template get<1>() = azimuth; }

    inline void set_elevation(const Distance& elevation) { this->template get<2>() = elevation; }

    template <IsFrame auto frame>
        requires(equivalent(frame, BaseType::_fixed_frame_))
    static inline constexpr std::tuple<Distance, Angle, Distance> from_body_fixed(const RadiusVector<frame>& rFixed)
    {
        using mp_units::si::acos;

        const Distance range     = rFixed.norm();
        const Distance elevation = rFixed.get_z();
        Angle azimuth = acos(rFixed.get_x() / sqrt(rFixed.get_x() * rFixed.get_x() + rFixed.get_y() * rFixed.get_y()));
        if (rFixed.get_y() < 0.0) { azimuth = -azimuth; }
        return { range, azimuth, elevation };
    }

    template <IsFrame auto frame>
        requires(equivalent(frame, BaseType::_fixed_frame_))
    static inline constexpr RadiusVector<frame> to_body_fixed(const Distance& range, const Angle& azimuth, const Distance& elevation)
    {
        using mp_units::si::cos;
        using mp_units::si::sin;

        return RadiusVector<frame>(range * cos(azimuth), range * sin(azimuth), elevation);
    }
};

} // namespace astro
} // namespace astrea
```


