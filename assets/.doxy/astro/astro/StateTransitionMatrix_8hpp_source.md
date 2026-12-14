

# File StateTransitionMatrix.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**dynamics**](dir_4e88cb67f7603239f452bda8b6a29bc7.md) **>** [**StateTransitionMatrix.hpp**](StateTransitionMatrix_8hpp.md)

[Go to the documentation of this file](StateTransitionMatrix_8hpp.md)


```C++

#pragma once

#include <iosfwd>
#include <variant>

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/frames/definitions/frame_registry.hpp>
#include <astro/frames/framework/frame_concepts.hpp>
#include <astro/state/framework/StmBase.hpp>
#include <astro/state/orbital_elements/Cartesian.hpp>
#include <astro/state/orbital_elements/Equinoctial.hpp>
#include <astro/state/orbital_elements/Keplerian.hpp>
#include <astro/types/concepts.hpp>
#include <astro/types/type_traits.hpp>
#include <astro/types/variant_util.hpp>

namespace astrea {
namespace astro {

template <IsFrame auto _frame_>
using CartesianStm = StmBase<Cartesian<_frame_>>;

template <IsFrame auto _frame_>
using KeplerianStm = StmBase<Keplerian<_frame_>>;

template <IsFrame auto _frame_>
using EquinoctialStm = StmBase<Equinoctial<_frame_>>;

template <template <auto> class... FrameIndexedTypes>
using StmVariant = typename detail::tuple_to_variant<typename detail::multi_tuple_cat<
    typename astrea::astro::detail::apply_nttp_template<CartesianStm, astrea::astro::detail::AllRegisteredFrames>::type,
    typename astrea::astro::detail::apply_nttp_template<FrameIndexedTypes, astrea::astro::detail::AllRegisteredFrames>::type...>::type>::type;

template <typename T>
concept IsStm = requires(T) {
    std::is_same<T, remove_cv_ref<T>>::value;
    std::is_default_constructible<T>::value;
    std::is_copy_constructible<T>::value;
    std::is_move_constructible<T>::value;
    std::is_destructible<T>::value;
    requires !std::is_same<T, StateTransitionMatrix>::value;
    requires IsFrameAware<T>;
    typename T::StmTag;
};

class StateTransitionMatrix {

    using VariantType = StmVariant<KeplerianStm, EquinoctialStm>;

    friend std::ostream& operator<<(std::ostream& os, const StateTransitionMatrix& stm);

  public:
    StateTransitionMatrix() :
        _stm(CartesianStm<frames::primary>())
    {
    }

    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    StateTransitionMatrix(CartesianStm<frame> stm) :
        _stm(stm)
    {
    }

    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    StateTransitionMatrix(KeplerianStm<frame> stm) :
        _stm(stm)
    {
    }

    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    StateTransitionMatrix(EquinoctialStm<frame> stm) :
        _stm(stm)
    {
    }

    ~StateTransitionMatrix() = default;

    static StateTransitionMatrix identity(const State& state);

    bool operator==(const StateTransitionMatrix& other) const;

    StateTransitionMatrix operator+(const StateTransitionMatrix& other) const;

    StateTransitionMatrix& operator+=(const StateTransitionMatrix& other);

    StateTransitionMatrix operator-(const StateTransitionMatrix& other) const;

    StateTransitionMatrix& operator-=(const StateTransitionMatrix& other);

    StateTransitionMatrix operator*(const Unitless& multiplier) const;

    StateTransitionMatrix& operator*=(const Unitless& multiplier);

    StateTransitionMatrix operator/(const Unitless& divisor) const;

    StateTransitionMatrix& operator/=(const Unitless& divisor);

    OrbitalElements operator*(const OrbitalElements& deltaState) const;

    std::vector<double> force_to_double_vector() const;

    const VariantType& extract() const;

    VariantType& extract();

    constexpr std::size_t index() const { return _stm.index(); }

    template <typename T>
    static constexpr std::size_t get_set_id()
    {
        return get_variant_index<VariantType, T, 0>();
    }

  private:
    VariantType _stm; 
};

} // namespace astro
} // namespace astrea
```


