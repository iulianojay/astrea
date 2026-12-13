/**
 * @file StateTransitionMatrixRate.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Header file for the StateTransitionMatrixRate class.
 * @date 2026-12-02
 *
 * @copyright Copyright (c) 2025-2026 Jay Iuliano
 *
 * The GNU Lesser General Public License (LGPL)
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 *
 */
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

/**
 * @brief Type alias for a Cartesian state transition matrix in a given frame.
 *
 * @tparam _frame_ The frame in which the state transition matrix is defined.
 */
template <IsFrame auto _frame_>
using CartesianStmRate = StmRateBase<Cartesian<_frame_>>;

/**
 * @brief Type alias for a Keplerian state transition matrix in a given frame.
 *
 * @tparam _frame_ The frame in which the state transition matrix is defined.
 */
template <IsFrame auto _frame_>
using KeplerianStmRate = StmRateBase<Keplerian<_frame_>>;

/**
 * @brief Type alias for an Equinoctial state transition matrix in a given frame.
 *
 * @tparam _frame_ The frame in which the state transition matrix is defined.
 */
template <IsFrame auto _frame_>
using EquinoctialStmRate = StmRateBase<Equinoctial<_frame_>>;

/**
 * @brief Variant type for the StateTransitionMatrixRate class.
 */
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
