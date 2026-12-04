

# File MeanDelaunay.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**mean\_elements**](dir_5d9152e416ade7e7963a7f26c70cbc13.md) **>** [**MeanDelaunay.hpp**](MeanDelaunay_8hpp.md)

[Go to the documentation of this file](MeanDelaunay_8hpp.md)


```C++

#pragma once

#include <iosfwd>

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/state/framework/MeanElementsInterface.hpp>
#include <astro/state/mean_elements/MeanKeplerian.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {

template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanDelaunay
    : public MeanElementsInterface<MeanDelaunay<_frame_, _theory_>, _frame_, _theory_, SpecificAngularMomentum, SpecificAngularMomentum, SpecificAngularMomentum, Angle, Angle, Angle> {

    using BaseType = MeanElementsInterface<
        MeanDelaunay<_frame_, _theory_>,
        _frame_,
        _theory_,
        SpecificAngularMomentum,
        SpecificAngularMomentum,
        SpecificAngularMomentum,
        Angle,
        Angle,
        Angle>;

    template <IsFrame auto frame, MeanElementTheory theory>
    friend std::ostream& operator<<(std::ostream&, MeanDelaunay<frame, theory> const&);

  public:
    using BaseType::BaseType; // Inherit constructors from the base class

    MeanDelaunay() = default;

    MeanDelaunay(const MeanDelaunay& other, const GravParam& mu) :
        MeanDelaunay(other)
    {
    }

    MeanDelaunay(const MeanKeplerian<_frame_, _theory_>& elements, const GravParam& mu);

    ~MeanDelaunay() = default;

    SpecificAngularMomentum& get_L() { return this->template get<0>(); }

    SpecificAngularMomentum& get_G() { return this->template get<1>(); }

    SpecificAngularMomentum& get_H() { return this->template get<2>(); }

    Angle& get_mean_anomaly() { return this->template get<3>(); }

    Angle& get_argument_of_perigee() { return this->template get<4>(); }

    Angle& get_right_ascension() { return this->template get<5>(); }

    const SpecificAngularMomentum& get_L() const { return this->template get<0>(); }

    const SpecificAngularMomentum& get_G() const { return this->template get<1>(); }

    const SpecificAngularMomentum& get_H() const { return this->template get<2>(); }

    const Angle& get_mean_anomaly() const { return this->template get<3>(); }

    const Angle& get_argument_of_perigee() const { return this->template get<4>(); }

    const Angle& get_right_ascension() const { return this->template get<5>(); }
};

} // namespace astro
} // namespace astrea

#include <astro/state/mean_elements/MeanDelaunay.ipp>
```


