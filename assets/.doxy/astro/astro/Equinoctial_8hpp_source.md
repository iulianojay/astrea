

# File Equinoctial.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**orbital\_elements**](dir_6eb62f1e639545772a8b9a71f7b1d0b7.md) **>** [**Equinoctial.hpp**](Equinoctial_8hpp.md)

[Go to the documentation of this file](Equinoctial_8hpp.md)


```C++

#pragma once

#include <iosfwd>

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/state/framework/OrbitalElementsInterface.hpp>
#include <astro/state/mean_elements/mean_element_utilities.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {

template <IsFrame auto _frame_>
class Equinoctial
    : public OrbitalElementsInterface<Equinoctial<_frame_>, Distance, Unitless, Unitless, Unitless, Unitless, Angle> {

    using BaseType = OrbitalElementsInterface<Equinoctial<_frame_>, Distance, Unitless, Unitless, Unitless, Unitless, Angle>;

    template <IsFrame auto frame>
    friend std::ostream& operator<<(std::ostream&, Equinoctial<frame> const&);

  public:
    static constexpr auto frame = _frame_; 
    template <IsFrame auto F>
    using Self = Equinoctial<F>; // For introspection
    using BaseType::BaseType;    // Inherit constructors from the base class
    using BaseType::operator=;   // Inherit assignment operator from the base class

    Equinoctial() = default;

    Equinoctial(const Equinoctial<_frame_>& elements, const GravParam& mu) :
        Equinoctial(elements)
    {
    }

    Equinoctial(const Keplerian<_frame_>& elements, const GravParam& mu);

    template <MeanElementTheory theory>
        requires(has_osculating_conversion(theory))
    Equinoctial(const MeanEquinoctial<_frame_, theory>& elements, const GravParam& mu);

    Equinoctial(const Cartesian<_frame_>& elements, const GravParam& mu) :
        Equinoctial(Keplerian<_frame_>(elements, mu), mu)
    {
    }

    ~Equinoctial() = default;

    Distance& get_semilatus() { return this->template get<0>(); }

    Unitless& get_f() { return this->template get<1>(); }

    Unitless& get_g() { return this->template get<2>(); }

    Unitless& get_h() { return this->template get<3>(); }

    Unitless& get_k() { return this->template get<4>(); }

    Angle& get_true_longitude() { return this->template get<5>(); }

    const Distance& get_semilatus() const { return this->template get<0>(); }

    const Unitless& get_f() const { return this->template get<1>(); }

    const Unitless& get_g() const { return this->template get<2>(); }

    const Unitless& get_h() const { return this->template get<3>(); }

    const Unitless& get_k() const { return this->template get<4>(); }

    const Angle& get_true_longitude() const { return this->template get<5>(); }

    template <IsFrame auto target_frame>
    Equinoctial<target_frame> in_frame(const Date& epoch, const GravParam& mu) const
    {
        if constexpr (equivalent(frame, target_frame)) { return *this; }

        const Cartesian<frame> cartInThisFrame(*this, mu);
        const Cartesian<target_frame> cartInTargetFrame = cartInThisFrame.template in_frame<target_frame>(epoch);
        return Equinoctial<target_frame>(cartInTargetFrame, mu);
    }
};

template <IsFrame auto _frame_>
class EquinoctialPartial
    : public OrbitalElementsInterface<EquinoctialPartial<_frame_>, Velocity, UnitlessPerTime, UnitlessPerTime, UnitlessPerTime, UnitlessPerTime, AngularVelocity> {

    using BaseType =
        OrbitalElementsInterface<EquinoctialPartial<_frame_>, Velocity, UnitlessPerTime, UnitlessPerTime, UnitlessPerTime, UnitlessPerTime, AngularVelocity>;

    template <IsFrame auto frame>
    friend std::ostream& operator<<(std::ostream&, EquinoctialPartial<frame> const&);

  public:
    static constexpr auto frame = _frame_; 
    using BaseType::BaseType;

    EquinoctialPartial() = default;
};

} // namespace astro
} // namespace astrea

#include <astro/state/orbital_elements/Equinoctial.ipp>
```


