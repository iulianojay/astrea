

# File Cartesian.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**orbital\_elements**](dir_6eb62f1e639545772a8b9a71f7b1d0b7.md) **>** [**Cartesian.hpp**](Cartesian_8hpp.md)

[Go to the documentation of this file](Cartesian_8hpp.md)


```C++

#pragma once

#include <iosfwd>

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/frames/framework/CartesianVector.hpp>
#include <astro/state/framework/OrbitalElementsInterface.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {

template <IsFrame auto _frame_>
class Cartesian
    : public OrbitalElementsInterface<Cartesian<_frame_>, Distance, Distance, Distance, Velocity, Velocity, Velocity> {

    using BaseType = OrbitalElementsInterface<Cartesian<_frame_>, Distance, Distance, Distance, Velocity, Velocity, Velocity>;

    template <IsFrame auto frame>
    friend std::ostream& operator<<(std::ostream&, Cartesian<frame> const&);

  public:
    static constexpr auto frame = _frame_; 
    template <IsFrame auto F>
    using Self = Cartesian<F>; // For introspection
    using BaseType::BaseType;  // Inherit constructors from the base class
    using BaseType::operator=; // Inherit assignment operator from the base class
    using BaseType::operator+; // Keep base element-wise arithmetic visible alongside vector overloads
    using BaseType::operator-;
    using BaseType::operator*;
    using BaseType::operator/;
    using BaseType::operator+=;
    using BaseType::operator-=;
    using BaseType::operator*=;
    using BaseType::operator/=;

    Cartesian() = default;

    Cartesian(const RadiusVector<_frame_>& r, const VelocityVector<_frame_>& v) :
        BaseType(r[0], r[1], r[2], v[0], v[1], v[2])
    {
    }

    Cartesian(const Cartesian& elements, const GravParam& mu) :
        Cartesian(elements)
    {
    }

    Cartesian(const Keplerian<_frame_>& elements, const GravParam& mu);

    Cartesian(const Equinoctial<_frame_>& elements, const GravParam& mu);

    ~Cartesian() = default;

    Cartesian operator+(const RadiusVector<_frame_>& r) const;

    Cartesian operator+(const VelocityVector<_frame_>& v) const;

    Cartesian& operator+=(const RadiusVector<_frame_>& r);

    Cartesian& operator+=(const VelocityVector<_frame_>& v);

    Cartesian operator-(const RadiusVector<_frame_>& r) const;

    Cartesian operator-(const VelocityVector<_frame_>& v) const;

    Cartesian& operator-=(const RadiusVector<_frame_>& r);

    Cartesian& operator-=(const VelocityVector<_frame_>& v);

    template <IsFrame auto target_frame>
    Cartesian<target_frame> in_frame(const Date& epoch, const GravParam& mu = {}) const
    {
        if constexpr (equivalent(frame, target_frame)) { return *this; }

        const auto r = get_position();
        const auto v = get_velocity();

        const CartesianVector<Distance, target_frame> rTarget = r.template in_frame<target_frame>(epoch);
        const CartesianVector<Velocity, target_frame> vTarget = v.template in_frame<target_frame>(epoch, r);

        return Cartesian<target_frame>(rTarget, vTarget);
    }

    RadiusVector<_frame_> get_position() const { return { get_x(), get_y(), get_z() }; }

    VelocityVector<_frame_> get_velocity() const { return { get_vx(), get_vy(), get_vz() }; }

    Distance& get_x() { return this->template get<0>(); }

    Distance& get_y() { return this->template get<1>(); }

    Distance& get_z() { return this->template get<2>(); }

    const Distance& get_x() const { return this->template get<0>(); }

    const Distance& get_y() const { return this->template get<1>(); }

    const Distance& get_z() const { return this->template get<2>(); }

    Velocity& get_vx() { return this->template get<3>(); }

    Velocity& get_vy() { return this->template get<4>(); }

    Velocity& get_vz() { return this->template get<5>(); }

    const Velocity& get_vx() const { return this->template get<3>(); }

    const Velocity& get_vy() const { return this->template get<4>(); }

    const Velocity& get_vz() const { return this->template get<5>(); }
};

template <IsFrame auto _frame_>
class CartesianPartial
    : public OrbitalElementsInterface<CartesianPartial<_frame_>, Velocity, Velocity, Velocity, Acceleration, Acceleration, Acceleration> {

    using BaseType =
        OrbitalElementsInterface<CartesianPartial<_frame_>, Velocity, Velocity, Velocity, Acceleration, Acceleration, Acceleration>;

    template <IsFrame auto frame>
    friend std::ostream& operator<<(std::ostream&, CartesianPartial<frame> const&);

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

#include <astro/state/orbital_elements/Cartesian.ipp>
```


