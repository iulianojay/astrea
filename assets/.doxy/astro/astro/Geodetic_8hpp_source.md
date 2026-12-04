

# File Geodetic.hpp

[**File List**](files.md) **>** [**angular\_elements**](dir_8f2f7499654791f4fc4240f01fb9baf6.md) **>** [**Geodetic.hpp**](Geodetic_8hpp.md)

[Go to the documentation of this file](Geodetic_8hpp.md)


```C++

#pragma once

#include <iosfwd>

// units
#include <math/operations.hpp>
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

template <IsCelestialBody auto _body_>
class Geodetic : public AngularElementsInterface<Geodetic<_body_>, _body_, Angle, Angle, Distance> {

    using BaseType = AngularElementsInterface<Geodetic<_body_>, _body_, Angle, Angle, Distance>;

    friend inline std::ostream& operator<<(std::ostream& os, Geodetic const& elements)
    {
        using mp_units::si::unit_symbols::deg;
        using mp_units::si::unit_symbols::km;
        os << "[";
        os << elements.get_latitude().in(deg) << ", ";
        os << elements.get_longitude().in(deg);
        if (elements.get_altitude() != 0.0 * km) { os << ", " << elements.get_altitude(); }
        os << "] (Geodetic)";
        return os;
    }

  public:
    template <IsCelestialBody auto B>
    using Self = Geodetic<B>;  // For introspection
    using BaseType::BaseType;  // Inherit constructors from the base class
    using BaseType::operator=; // Inherit assignment operator from the base class

    Geodetic() = default;

    ~Geodetic() = default;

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
    static inline std::tuple<Angle, Angle, Distance> from_body_fixed(const RadiusVector<frame>& rBodyFixed)
    {
        using mp_units::abs;
        using mp_units::sqrt;
        using mp_units::si::atan2;
        using mp_units::si::unit_symbols::km;
        using mp_units::si::unit_symbols::mm;

        static const unsigned MAX_ITER  = 1e4;
        static const Distance MAX_ERROR = 1.0 * mm;

        const Distance& xEcef = rBodyFixed[0];
        const Distance& yEcef = rBodyFixed[1];
        const Distance& zEcef = rBodyFixed[2];

        static const Distance requatorial = get_equatorial_radius<decltype(frame)::origin>();
        static const Distance rPolar      = get_polar_radius<decltype(frame)::origin>();
        static const Unitless f           = (requatorial - rPolar) / requatorial;
        static const Unitless eSq         = (2.0 - f) * f;

        const auto xSqYSq = xEcef * xEcef + yEcef * yEcef;

        Distance dz  = eSq * zEcef;
        Distance err = 1.0 * km;
        Distance N   = 0.0 * km;
        unsigned ii  = 0;
        while (err > MAX_ERROR && ii < MAX_ITER) {
            const Unitless s = (zEcef + dz) / sqrt(xSqYSq + (zEcef + dz) * (zEcef + dz));
            N                = requatorial / sqrt(1 - eSq * s * s);
            err              = abs(dz - N * eSq * s);
            dz               = N * eSq * s;
            ++ii;
        }

        if (ii >= MAX_ITER - 1) { throw std::runtime_error("Conversion from ECEF to LLA failed to converge."); }

        const Angle longitude = atan2(yEcef, xEcef);
        const Angle latitude  = atan2(zEcef + dz, sqrt(xSqYSq));
        Distance altitude     = sqrt(xSqYSq + (zEcef + dz) * (zEcef + dz)) - N;
        if (altitude < 0.0 * km) { altitude = 0.0 * km; }

        return { latitude, longitude, altitude };
    }


    template <IsFrame auto frame>
        requires(equivalent(frame, BaseType::_fixed_frame_))
    static inline constexpr RadiusVector<frame> to_body_fixed(const Angle& lat, const Angle& lon, const Distance& alt)
    {
        using math::cos;
        using math::sin;

        const Unitless sinLat = sin(lat);
        const Unitless cosLat = cos(lat);

        static constexpr Distance requatorial = get_equatorial_radius<decltype(frame)::origin>();
        static constexpr Distance rPolar      = get_polar_radius<decltype(frame)::origin>();
        static constexpr Unitless f           = (requatorial - rPolar) / requatorial;
        static constexpr Unitless eSq         = (2.0 - f) * f;

        const Distance N = requatorial / math::sqrt(1.0 - eSq * sinLat * sinLat);

        // Ecef coordinates
        return { (N + alt) * cosLat * cos(lon), (N + alt) * cosLat * sin(lon), ((1.0 - eSq) * N + alt) * sinLat };
    }
};

} // namespace astro
} // namespace astrea
```


