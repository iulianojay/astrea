

# File MeanMotionKeplerian.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**mean\_elements**](dir_5d9152e416ade7e7963a7f26c70cbc13.md) **>** [**MeanMotionKeplerian.hpp**](MeanMotionKeplerian_8hpp.md)

[Go to the documentation of this file](MeanMotionKeplerian_8hpp.md)


```C++

#pragma once

#include <iosfwd>

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/state/framework/MeanElementsInterface.hpp>
#include <astro/state/mean_elements/MeanKeplerian.hpp>
#include <astro/state/mean_elements/mean_element_utilities.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {

template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanMotionKeplerian
    : public MeanElementsInterface<MeanMotionKeplerian<_frame_, _theory_>, _frame_, _theory_, AngularVelocity, Unitless, Angle, Angle, Angle, Angle> {

    using BaseType =
        MeanElementsInterface<MeanMotionKeplerian<_frame_, _theory_>, _frame_, _theory_, AngularVelocity, Unitless, Angle, Angle, Angle, Angle>;

    template <IsFrame auto frame, MeanElementTheory theory>
    friend std::ostream& operator<<(std::ostream&, MeanMotionKeplerian<frame, theory> const&);

  public:
    using BaseType::BaseType; // Inherit constructors from the base class

    MeanMotionKeplerian() = default;

    MeanMotionKeplerian(const MeanMotionKeplerian& other, const GravParam& mu) :
        MeanMotionKeplerian(other)
    {
    }

    MeanMotionKeplerian(const MeanKeplerian<_frame_, _theory_>& elements, const GravParam& mu)
        requires(has_mean_motion_convention(_theory_));

    ~MeanMotionKeplerian() = default;

    AngularVelocity& get_mean_motion() { return this->template get<0>(); }

    Unitless& get_eccentricity() { return this->template get<1>(); }

    Angle& get_inclination() { return this->template get<2>(); }

    Angle& get_right_ascension() { return this->template get<3>(); }

    Angle& get_argument_of_perigee() { return this->template get<4>(); }

    Angle& get_mean_anomaly() { return this->template get<5>(); }

    const AngularVelocity& get_mean_motion() const { return this->template get<0>(); }

    const Unitless& get_eccentricity() const { return this->template get<1>(); }

    const Angle& get_inclination() const { return this->template get<2>(); }

    const Angle& get_right_ascension() const { return this->template get<3>(); }

    const Angle& get_argument_of_perigee() const { return this->template get<4>(); }

    const Angle& get_mean_anomaly() const { return this->template get<5>(); }
};

} // namespace astro
} // namespace astrea

#include <astro/state/mean_elements/MeanMotionKeplerian.ipp>
```


