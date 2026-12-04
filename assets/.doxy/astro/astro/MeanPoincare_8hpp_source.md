

# File MeanPoincare.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**mean\_elements**](dir_5d9152e416ade7e7963a7f26c70cbc13.md) **>** [**MeanPoincare.hpp**](MeanPoincare_8hpp.md)

[Go to the documentation of this file](MeanPoincare_8hpp.md)


```C++

#pragma once

#include <iosfwd>
#include <utility>

#include <mp-units/math.h>

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/state/framework/MeanElementsInterface.hpp>
#include <astro/state/mean_elements/MeanKeplerian.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {

using PoincareMomentum = decltype(mp_units::sqrt(std::declval<SpecificAngularMomentum>()));

template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanPoincare
    : public MeanElementsInterface<MeanPoincare<_frame_, _theory_>, _frame_, _theory_, SpecificAngularMomentum, Angle, PoincareMomentum, PoincareMomentum, PoincareMomentum, PoincareMomentum> {

    using BaseType = MeanElementsInterface<
        MeanPoincare<_frame_, _theory_>,
        _frame_,
        _theory_,
        SpecificAngularMomentum,
        Angle,
        PoincareMomentum,
        PoincareMomentum,
        PoincareMomentum,
        PoincareMomentum>;

    template <IsFrame auto frame, MeanElementTheory theory>
    friend std::ostream& operator<<(std::ostream&, MeanPoincare<frame, theory> const&);

  public:
    using BaseType::BaseType; // Inherit constructors from the base class

    MeanPoincare() = default;

    MeanPoincare(const MeanPoincare& other, const GravParam& mu) :
        MeanPoincare(other)
    {
    }

    MeanPoincare(const MeanKeplerian<_frame_, _theory_>& elements, const GravParam& mu);

    ~MeanPoincare() = default;

    SpecificAngularMomentum& get_lambda_momentum() { return this->template get<0>(); }

    Angle& get_mean_longitude() { return this->template get<1>(); }

    PoincareMomentum& get_xi() { return this->template get<2>(); }

    PoincareMomentum& get_eta() { return this->template get<3>(); }

    PoincareMomentum& get_p() { return this->template get<4>(); }

    PoincareMomentum& get_q() { return this->template get<5>(); }

    const SpecificAngularMomentum& get_lambda_momentum() const { return this->template get<0>(); }

    const Angle& get_mean_longitude() const { return this->template get<1>(); }

    const PoincareMomentum& get_xi() const { return this->template get<2>(); }

    const PoincareMomentum& get_eta() const { return this->template get<3>(); }

    const PoincareMomentum& get_p() const { return this->template get<4>(); }

    const PoincareMomentum& get_q() const { return this->template get<5>(); }
};

} // namespace astro
} // namespace astrea

#include <astro/state/mean_elements/MeanPoincare.ipp>
```


