

# File MeanEquinoctial.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**mean\_elements**](dir_5d9152e416ade7e7963a7f26c70cbc13.md) **>** [**MeanEquinoctial.hpp**](MeanEquinoctial_8hpp.md)

[Go to the documentation of this file](MeanEquinoctial_8hpp.md)


```C++

#pragma once

#include <iosfwd>

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/state/framework/MeanElementsInterface.hpp>
#include <astro/state/mean_elements/mean_element_utilities.hpp>
#include <astro/state/mean_elements/MeanKeplerian.hpp>
#include <astro/types/enums.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {

template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanEquinoctial
    : public MeanElementsInterface<MeanEquinoctial<_frame_, _theory_>, _frame_, _theory_, Distance, Unitless, Unitless, Unitless, Unitless, Angle> {

    using BaseType =
        MeanElementsInterface<MeanEquinoctial<_frame_, _theory_>, _frame_, _theory_, Distance, Unitless, Unitless, Unitless, Unitless, Angle>;

    template <IsFrame auto frame, MeanElementTheory theory>
    friend std::ostream& operator<<(std::ostream&, MeanEquinoctial<frame, theory> const&);

  public:
    using BaseType::BaseType; // Inherit constructors from the base class

    MeanEquinoctial() = default;

    MeanEquinoctial(const MeanEquinoctial& other, const GravParam& mu) :
        MeanEquinoctial(other)
    {
    }

    MeanEquinoctial(const MeanKeplerian<_frame_, _theory_>& elements, const GravParam& mu);

    MeanEquinoctial(const Equinoctial<_frame_>& osculating, const GravParam& mu)
        requires(has_osculating_conversion(_theory_));

    ~MeanEquinoctial() = default;

    Distance& get_semilatus() { return this->template get<0>(); }

    Unitless& get_f() { return this->template get<1>(); }

    Unitless& get_g() { return this->template get<2>(); }

    Unitless& get_h() { return this->template get<3>(); }

    Unitless& get_k() { return this->template get<4>(); }

    Angle& get_mean_longitude() { return this->template get<5>(); }

    const Distance& get_semilatus() const { return this->template get<0>(); }

    const Unitless& get_f() const { return this->template get<1>(); }

    const Unitless& get_g() const { return this->template get<2>(); }

    const Unitless& get_h() const { return this->template get<3>(); }

    const Unitless& get_k() const { return this->template get<4>(); }

    const Angle& get_mean_longitude() const { return this->template get<5>(); }

    MeanEquinoctialPartial<_frame_, _theory_> get_secular_rates(const GravParam& mu) const
        requires(has_secular_rates(_theory_));
};

template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanEquinoctialPartial
    : public MeanElementsInterface<MeanEquinoctialPartial<_frame_, _theory_>, _frame_, _theory_, Velocity, UnitlessPerTime, UnitlessPerTime, UnitlessPerTime, UnitlessPerTime, AngularVelocity> {

    using BaseType = MeanElementsInterface<
        MeanEquinoctialPartial<_frame_, _theory_>,
        _frame_,
        _theory_,
        Velocity,
        UnitlessPerTime,
        UnitlessPerTime,
        UnitlessPerTime,
        UnitlessPerTime,
        AngularVelocity>;

  public:
    using BaseType::BaseType; // Inherit constructors from the base class

    MeanEquinoctialPartial() = default;

    const Velocity& get_semilatus_rate() const { return this->template get<0>(); }

    const UnitlessPerTime& get_f_rate() const { return this->template get<1>(); }

    const UnitlessPerTime& get_g_rate() const { return this->template get<2>(); }

    const UnitlessPerTime& get_h_rate() const { return this->template get<3>(); }

    const UnitlessPerTime& get_k_rate() const { return this->template get<4>(); }

    const AngularVelocity& get_mean_longitude_rate() const { return this->template get<5>(); }

    MeanEquinoctial<_frame_, _theory_> operator*(const Time& time) const
    {
        return MeanEquinoctial<_frame_, _theory_>{ get_semilatus_rate() * time,
                                                   get_f_rate() * time,
                                                   get_g_rate() * time,
                                                   get_h_rate() * time,
                                                   get_k_rate() * time,
                                                   get_mean_longitude_rate() * time };
    }
};

} // namespace astro
} // namespace astrea

#include <astro/state/mean_elements/MeanEquinoctial.ipp>
```


