

# File Geocentric.hpp

[**File List**](files.md) **>** [**angular\_elements**](dir_8f2f7499654791f4fc4240f01fb9baf6.md) **>** [**Geocentric.hpp**](Geocentric_8hpp.md)

[Go to the documentation of this file](Geocentric_8hpp.md)


```C++

#pragma once

#include <iosfwd>

// units
#include <math/trig.hpp>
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

template <IsCelestialBody auto body>
inline constexpr Distance calculate_geocentric_radius(const Angle& lat)
{
    using math::cos;
    using math::sin;
    using mp_units::pow;

    static constexpr Distance a = get_equatorial_radius<body>();
    static constexpr Distance b = get_polar_radius<body>();
    const Unitless cosLatSq     = pow<2>(cos(lat));
    const Unitless sinLatSq     = pow<2>(sin(lat));
    return sqrt((pow<4>(a) * cosLatSq + pow<4>(b) * sinLatSq) / (pow<2>(a) * cosLatSq + pow<2>(b) * sinLatSq));
}

template <IsCelestialBody auto _body_>
class Geocentric : public AngularElementsInterface<Geocentric<_body_>, _body_, Angle, Angle, Distance> {

    using BaseType = AngularElementsInterface<Geocentric<_body_>, _body_, Angle, Angle, Distance>;

    friend std::ostream& operator<<(std::ostream& os, Geocentric const& elements)
    {
        using mp_units::si::unit_symbols::deg;

        os << "[";
        os << elements.get_latitude().in(deg) << ", ";
        os << elements.get_longitude().in(deg);
        if (elements.get_altitude() != 0.0) { os << ", " << elements.get_altitude(); }
        os << "] (Geocentric)";
        return os;
    }

  public:
    template <IsCelestialBody auto B>
    using Self = Geocentric<B>; // For introspection
    using BaseType::BaseType;   // Inherit constructors from the base class
    using BaseType::operator=;  // Inherit assignment operator from the base class

    Geocentric() = default;

    ~Geocentric() = default;

    inline constexpr const Angle& get_latitude() const { return this->template get<0>(); }

    inline constexpr const Angle& get_longitude() const { return this->template get<1>(); }

    inline constexpr const Distance& get_altitude() const { return this->template get<2>(); }

    inline constexpr Angle& get_latitude() { return this->template get<0>(); }

    inline constexpr Angle& get_longitude() { return this->template get<1>(); }

    inline constexpr Distance& get_altitude() { return this->template get<2>(); }

    inline void set_latitude(const Angle& latitude) { this->template get<0>() = latitude; }

    inline void set_longitude(const Angle& longitude) { this->template get<1>() = longitude; }

    inline void set_altitude(const Distance& altitude) { this->template get<2>() = altitude; }

    template <IsFrame auto frame>
        requires(equivalent(frame, BaseType::_fixed_frame_))
    static inline constexpr std::tuple<Angle, Angle, Distance> from_body_fixed(const RadiusVector<frame>& rEcef)
    {
        using math::atan2;
        using mp_units::sqrt;

        const Distance& x = rEcef[0];
        const Distance& y = rEcef[1];
        const Distance& z = rEcef[2];
        const Distance R  = rEcef.norm();

        const Distance rho = sqrt(x * x + y * y);

        const Angle longitude = atan2(y, x);
        const Angle latitude  = atan2(z, rho);

        const Distance rGeocentric = calculate_geocentric_radius<_body_>(latitude);
        const Distance altitude    = R - rGeocentric;

        return { latitude, longitude, altitude };
    }

    template <IsFrame auto frame>
        requires(equivalent(frame, BaseType::_fixed_frame_))
    inline constexpr RadiusVector<frame> convert_geocentric_to_body_fixed(const Angle& lat, const Angle& lon, const Distance& alt)
    {
        using math::cos;
        using math::sin;

        const Distance rGeocentric = calculate_geocentric_radius<_body_>(lat);
        const Distance R           = rGeocentric + alt;

        // Ecef coordinates
        return { R * cos(lat) * cos(lon), R * cos(lat) * sin(lon), R * sin(lat) };
    }
};

} // namespace astro
} // namespace astrea
```


