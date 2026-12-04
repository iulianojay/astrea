

# File MeanNonsingular.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**mean\_elements**](dir_5d9152e416ade7e7963a7f26c70cbc13.md) **>** [**MeanNonsingular.hpp**](MeanNonsingular_8hpp.md)

[Go to the documentation of this file](MeanNonsingular_8hpp.md)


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
class MeanNonsingular
    : public MeanElementsInterface<MeanNonsingular<_frame_, _theory_>, _frame_, _theory_, Distance, Angle, Angle, Unitless, Unitless, Angle> {

    using BaseType =
        MeanElementsInterface<MeanNonsingular<_frame_, _theory_>, _frame_, _theory_, Distance, Angle, Angle, Unitless, Unitless, Angle>;

    template <IsFrame auto frame, MeanElementTheory theory>
    friend std::ostream& operator<<(std::ostream&, MeanNonsingular<frame, theory> const&);

  public:
    using BaseType::BaseType; // Inherit constructors from the base class

    MeanNonsingular() = default;

    MeanNonsingular(const MeanNonsingular& other, const GravParam& mu) :
        MeanNonsingular(other)
    {
    }

    MeanNonsingular(const MeanKeplerian<_frame_, _theory_>& elements, const GravParam& mu);

    ~MeanNonsingular() = default;

    Distance& get_semimajor() { return this->template get<0>(); }

    Angle& get_argument_of_latitude() { return this->template get<1>(); }

    Angle& get_inclination() { return this->template get<2>(); }

    Unitless& get_q1() { return this->template get<3>(); }

    Unitless& get_q2() { return this->template get<4>(); }

    Angle& get_right_ascension() { return this->template get<5>(); }

    const Distance& get_semimajor() const { return this->template get<0>(); }

    const Angle& get_argument_of_latitude() const { return this->template get<1>(); }

    const Angle& get_inclination() const { return this->template get<2>(); }

    const Unitless& get_q1() const { return this->template get<3>(); }

    const Unitless& get_q2() const { return this->template get<4>(); }

    const Angle& get_right_ascension() const { return this->template get<5>(); }
};

} // namespace astro
} // namespace astrea

#include <astro/state/mean_elements/MeanNonsingular.ipp>
```


