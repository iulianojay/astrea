

# File CovarianceRate.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**dynamics**](dir_4e88cb67f7603239f452bda8b6a29bc7.md) **>** [**CovarianceRate.hpp**](CovarianceRate_8hpp.md)

[Go to the documentation of this file](CovarianceRate_8hpp.md)


```C++

#pragma once

#include <iosfwd>
#include <variant>

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/frames/definitions/frame_registry.hpp>
#include <astro/frames/framework/frame_concepts.hpp>
#include <astro/state/framework/CovarianceBase.hpp>
#include <astro/state/orbital_elements/Cartesian.hpp>
#include <astro/state/orbital_elements/Equinoctial.hpp>
#include <astro/state/orbital_elements/Keplerian.hpp>
#include <astro/types/concepts.hpp>
#include <astro/types/type_traits.hpp>
#include <astro/types/variant_util.hpp>

namespace astrea {
namespace astro {

template <IsFrame auto _frame_>
using CartesianCovarianceRate = CovarianceRateBase<Cartesian<_frame_>>;

template <IsFrame auto _frame_>
using KeplerianCovarianceRate = CovarianceRateBase<Keplerian<_frame_>>;

template <IsFrame auto _frame_>
using EquinoctialCovarianceRate = CovarianceRateBase<Equinoctial<_frame_>>;

template <template <auto> class... FrameIndexedTypes>
using CovarianceRateVariant = typename detail::tuple_to_variant<typename detail::multi_tuple_cat<
    typename detail::apply_nttp_template<CartesianCovarianceRate, detail::AllRegisteredFrames>::type,
    typename detail::apply_nttp_template<FrameIndexedTypes, detail::AllRegisteredFrames>::type...>::type>::type;

template <typename T>
concept IsCovarianceRate = requires(T) {
    std::is_same<T, remove_cv_ref<T>>::value;
    std::is_default_constructible<T>::value;
    std::is_copy_constructible<T>::value;
    std::is_move_constructible<T>::value;
    std::is_destructible<T>::value;
    requires !std::is_same<T, CovarianceRate>::value;
    requires IsFrameAware<T>;
    typename T::CovarianceRateTag;
};

class CovarianceRate {

    using VariantType = CovarianceRateVariant<KeplerianCovarianceRate, EquinoctialCovarianceRate>;

    friend std::ostream& operator<<(std::ostream& os, const CovarianceRate& covariance);

  public:
    CovarianceRate() :
        _covarianceRate(CartesianCovarianceRate<frames::primary>())
    {
    }

    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    CovarianceRate(CartesianCovarianceRate<frame> covariance) :
        _covarianceRate(covariance)
    {
    }

    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    CovarianceRate(KeplerianCovarianceRate<frame> covariance) :
        _covarianceRate(covariance)
    {
    }

    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    CovarianceRate(EquinoctialCovarianceRate<frame> covariance) :
        _covarianceRate(covariance)
    {
    }

    ~CovarianceRate() = default;

    bool operator==(const CovarianceRate& other) const;

    CovarianceRate operator+(const CovarianceRate& other) const;

    CovarianceRate& operator+=(const CovarianceRate& other);

    CovarianceRate operator-(const CovarianceRate& other) const;

    CovarianceRate& operator-=(const CovarianceRate& other);

    CovarianceRate operator*(const Unitless& multiplier) const;

    CovarianceRate& operator*=(const Unitless& multiplier);

    CovarianceRate operator/(const Unitless& divisor) const;

    CovarianceRate& operator/=(const Unitless& divisor);

    std::vector<double> force_to_double_vector() const;

    const VariantType& extract() const;

    VariantType& extract();

    constexpr std::size_t index() const { return _covarianceRate.index(); }

    template <typename T>
    static constexpr std::size_t get_set_id()
    {
        return get_variant_index<VariantType, T, 0>();
    }

  private:
    VariantType _covarianceRate; 
};

} // namespace astro
} // namespace astrea
```


