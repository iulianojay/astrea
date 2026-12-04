

# File MeanKeplerian.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**mean\_elements**](dir_5d9152e416ade7e7963a7f26c70cbc13.md) **>** [**MeanKeplerian.hpp**](MeanKeplerian_8hpp.md)

[Go to the documentation of this file](MeanKeplerian_8hpp.md)


```C++

#pragma once

#include <iosfwd>

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/state/framework/MeanElementsInterface.hpp>
#include <astro/state/mean_elements/mean_element_utilities.hpp>
#include <astro/types/enums.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {

template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanKeplerian
    : public MeanElementsInterface<MeanKeplerian<_frame_, _theory_>, _frame_, _theory_, Distance, Unitless, Angle, Angle, Angle, Angle> {

    using BaseType =
        MeanElementsInterface<MeanKeplerian<_frame_, _theory_>, _frame_, _theory_, Distance, Unitless, Angle, Angle, Angle, Angle>;

    template <IsFrame auto frame, MeanElementTheory theory>
    friend std::ostream& operator<<(std::ostream&, MeanKeplerian<frame, theory> const&);

  public:
    using BaseType::BaseType; // Inherit constructors from the base class

    MeanKeplerian() = default;

    MeanKeplerian(const MeanKeplerian& other, const GravParam& mu) :
        MeanKeplerian(other)
    {
    }

    MeanKeplerian(const MeanEquinoctial<_frame_, _theory_>& elements, const GravParam& mu);

    MeanKeplerian(const MeanMotionKeplerian<_frame_, _theory_>& elements, const GravParam& mu)
        requires(has_mean_motion_convention(_theory_));

    MeanKeplerian(const MeanNonsingular<_frame_, _theory_>& elements, const GravParam& mu);

    MeanKeplerian(const MeanDsstEquinoctial<_frame_, _theory_>& elements, const GravParam& mu);

    MeanKeplerian(const MeanDelaunay<_frame_, _theory_>& elements, const GravParam& mu);

    MeanKeplerian(const MeanPoincare<_frame_, _theory_>& elements, const GravParam& mu);

    MeanKeplerian(const Keplerian<_frame_>& osculating, const GravParam& mu)
        requires(has_osculating_conversion(_theory_));

    ~MeanKeplerian() = default;

    Distance& get_semimajor() { return this->template get<0>(); }

    Unitless& get_eccentricity() { return this->template get<1>(); }

    Angle& get_inclination() { return this->template get<2>(); }

    Angle& get_right_ascension() { return this->template get<3>(); }

    Angle& get_argument_of_perigee() { return this->template get<4>(); }

    Angle& get_mean_anomaly() { return this->template get<5>(); }

    const Distance& get_semimajor() const { return this->template get<0>(); }

    const Unitless& get_eccentricity() const { return this->template get<1>(); }

    const Angle& get_inclination() const { return this->template get<2>(); }

    const Angle& get_right_ascension() const { return this->template get<3>(); }

    const Angle& get_argument_of_perigee() const { return this->template get<4>(); }

    const Angle& get_mean_anomaly() const { return this->template get<5>(); }

    MeanKeplerianPartial<_frame_, _theory_> get_secular_rates(const GravParam& mu) const
        requires(has_secular_rates(_theory_));
};

template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanKeplerianPartial
    : public MeanElementsInterface<MeanKeplerianPartial<_frame_, _theory_>, _frame_, _theory_, Velocity, UnitlessPerTime, AngularVelocity, AngularVelocity, AngularVelocity, AngularVelocity> {

    using BaseType = MeanElementsInterface<
        MeanKeplerianPartial<_frame_, _theory_>,
        _frame_,
        _theory_,
        Velocity,
        UnitlessPerTime,
        AngularVelocity,
        AngularVelocity,
        AngularVelocity,
        AngularVelocity>;

  public:
    using BaseType::BaseType; // Inherit constructors from the base class

    MeanKeplerianPartial() = default;

    const Velocity& get_semimajor_rate() const { return this->template get<0>(); }

    const UnitlessPerTime& get_eccentricity_rate() const { return this->template get<1>(); }

    const AngularVelocity& get_inclination_rate() const { return this->template get<2>(); }

    const AngularVelocity& get_right_ascension_rate() const { return this->template get<3>(); }

    const AngularVelocity& get_argument_of_perigee_rate() const { return this->template get<4>(); }

    const AngularVelocity& get_mean_anomaly_rate() const { return this->template get<5>(); }

    MeanKeplerian<_frame_, _theory_> operator*(const Time& time) const
    {
        return MeanKeplerian<_frame_, _theory_>{ get_semimajor_rate() * time,
                                                 get_eccentricity_rate() * time,
                                                 get_inclination_rate() * time,
                                                 get_right_ascension_rate() * time,
                                                 get_argument_of_perigee_rate() * time,
                                                 get_mean_anomaly_rate() * time };
    }
};

} // namespace astro
} // namespace astrea

#include <astro/state/mean_elements/MeanKeplerian.ipp>
```


