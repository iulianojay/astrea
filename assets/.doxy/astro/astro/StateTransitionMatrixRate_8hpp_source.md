

# File StateTransitionMatrixRate.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**dynamics**](dir_4e88cb67f7603239f452bda8b6a29bc7.md) **>** [**StateTransitionMatrixRate.hpp**](StateTransitionMatrixRate_8hpp.md)

[Go to the documentation of this file](StateTransitionMatrixRate_8hpp.md)


```C++

#pragma once

#include <iosfwd>
#include <variant>

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/frames/definitions/frame_registry.hpp>
#include <astro/state/framework/StmBase.hpp>
#include <astro/types/type_traits.hpp>
#include <astro/types/variant_util.hpp>

namespace astrea {
namespace astro {

template <IsFrame auto _frame_>
using CartesianStmRate = StmRateBase<Cartesian<_frame_>>;

template <IsFrame auto _frame_>
using KeplerianStmRate = StmRateBase<Keplerian<_frame_>>;

template <IsFrame auto _frame_>
using EquinoctialStmRate = StmRateBase<Equinoctial<_frame_>>;

template <template <auto> class... FrameIndexedTypes>
using StmRateVariant = typename detail::tuple_to_variant<typename detail::multi_tuple_cat<
    typename detail::apply_nttp_template<CartesianStmRate, detail::AllRegisteredFrames>::type,
    typename detail::apply_nttp_template<FrameIndexedTypes, detail::AllRegisteredFrames>::type...>::type>::type;

template <typename T>
concept IsStmRate = requires(T) {
    std::is_same<T, remove_cv_ref<T>>::value;
    std::is_default_constructible<T>::value;
    std::is_copy_constructible<T>::value;
    std::is_move_constructible<T>::value;
    std::is_destructible<T>::value;
    requires !std::is_same<T, StateTransitionMatrixRate>::value;
    requires IsFrameAware<T>;
    typename T::StmRateTag;
};

class StateTransitionMatrixRate {

    using VariantType = StmRateVariant<KeplerianStmRate, EquinoctialStmRate>;

    friend std::ostream& operator<<(std::ostream& os, const StateTransitionMatrixRate& stmRate);

  public:
    StateTransitionMatrixRate() :
        _stmRate(CartesianStmRate<frames::primary>())
    {
    }

    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    StateTransitionMatrixRate(CartesianStmRate<frame> stmRate) :
        _stmRate(stmRate)
    {
    }

    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    StateTransitionMatrixRate(KeplerianStmRate<frame> stmRate) :
        _stmRate(stmRate)
    {
    }

    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    StateTransitionMatrixRate(EquinoctialStmRate<frame> stmRate) :
        _stmRate(stmRate)
    {
    }

    ~StateTransitionMatrixRate() = default;

    bool operator==(const StateTransitionMatrixRate& other) const;
    StateTransitionMatrixRate operator+(const StateTransitionMatrixRate& other) const;
    StateTransitionMatrixRate& operator+=(const StateTransitionMatrixRate& other);
    StateTransitionMatrixRate operator-(const StateTransitionMatrixRate& other) const;
    StateTransitionMatrixRate& operator-=(const StateTransitionMatrixRate& other);

    StateTransitionMatrixRate operator*(const Unitless& multiplier) const;
    StateTransitionMatrixRate& operator*=(const Unitless& multiplier);
    StateTransitionMatrixRate operator/(const Unitless& divisor) const;
    StateTransitionMatrixRate& operator/=(const Unitless& divisor);

    StateTransitionMatrix operator*(const Time& dt) const;

    std::vector<double> force_to_double_vector() const;

    const VariantType& extract() const;
    VariantType& extract();

    constexpr std::size_t index() const { return _stmRate.index(); }

  private:
    VariantType _stmRate;
};

StateTransitionMatrix operator*(const Time& dt, const StateTransitionMatrixRate& stmRate);

} // namespace astro
} // namespace astrea
```


