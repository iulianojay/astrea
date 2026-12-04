

# File MeanDsstEquinoctial.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**mean\_elements**](dir_5d9152e416ade7e7963a7f26c70cbc13.md) **>** [**MeanDsstEquinoctial.hpp**](MeanDsstEquinoctial_8hpp.md)

[Go to the documentation of this file](MeanDsstEquinoctial_8hpp.md)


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
class MeanDsstEquinoctial
    : public MeanElementsInterface<MeanDsstEquinoctial<_frame_, _theory_>, _frame_, _theory_, Distance, Unitless, Unitless, Unitless, Unitless, Angle> {

    using BaseType =
        MeanElementsInterface<MeanDsstEquinoctial<_frame_, _theory_>, _frame_, _theory_, Distance, Unitless, Unitless, Unitless, Unitless, Angle>;

    template <IsFrame auto frame, MeanElementTheory theory>
    friend std::ostream& operator<<(std::ostream&, MeanDsstEquinoctial<frame, theory> const&);

  public:
    using BaseType::BaseType; // Inherit constructors from the base class

    MeanDsstEquinoctial() = default;

    MeanDsstEquinoctial(const MeanDsstEquinoctial& other, const GravParam& mu) :
        MeanDsstEquinoctial(other)
    {
    }

    MeanDsstEquinoctial(const MeanKeplerian<_frame_, _theory_>& elements, const GravParam& mu);

    ~MeanDsstEquinoctial() = default;

    Distance& get_semimajor() { return this->template get<0>(); }

    Unitless& get_h() { return this->template get<1>(); }

    Unitless& get_k() { return this->template get<2>(); }

    Unitless& get_p() { return this->template get<3>(); }

    Unitless& get_q() { return this->template get<4>(); }

    Angle& get_mean_longitude() { return this->template get<5>(); }

    const Distance& get_semimajor() const { return this->template get<0>(); }

    const Unitless& get_h() const { return this->template get<1>(); }

    const Unitless& get_k() const { return this->template get<2>(); }

    const Unitless& get_p() const { return this->template get<3>(); }

    const Unitless& get_q() const { return this->template get<4>(); }

    const Angle& get_mean_longitude() const { return this->template get<5>(); }
};

} // namespace astro
} // namespace astrea

#include <astro/state/mean_elements/MeanDsstEquinoctial.ipp>
```


