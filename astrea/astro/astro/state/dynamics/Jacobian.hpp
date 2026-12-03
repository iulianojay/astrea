/**
 * @file Jacobian.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Header file for the Jacobian class.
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
#include <astro/frames/framework/frame_concepts.hpp>
#include <astro/state/framework/JacobianBase.hpp>
#include <astro/state/orbital_elements/Cartesian.hpp>
#include <astro/state/orbital_elements/Equinoctial.hpp>
#include <astro/state/orbital_elements/Keplerian.hpp>
#include <astro/types/type_traits.hpp>
#include <astro/types/variant_util.hpp>

namespace astrea {
namespace astro {

template <IsFrame auto _frame_>
using CartesianJacobian = JacobianBase<Cartesian<_frame_>, _frame_>;

template <IsFrame auto _frame_>
using KeplerianJacobian = JacobianBase<Keplerian<_frame_>, _frame_>;

template <IsFrame auto _frame_>
using EquinoctialJacobian = JacobianBase<Equinoctial<_frame_>, _frame_>;

template <template <auto> class... FrameIndexedTypes>
using JacobianVariant = typename detail::tuple_to_variant<typename detail::multi_tuple_cat<
    typename detail::apply_nttp_template<CartesianJacobian, detail::AllRegisteredFrames>::type,
    typename detail::apply_nttp_template<FrameIndexedTypes, detail::AllRegisteredFrames>::type...>::type>::type;

template <typename T>
concept IsFrameAwareJacobian = requires { T::frame; };

template <typename T>
concept IsJacobian = requires(T) {
    std::is_same<T, remove_cv_ref<T>>::value;
    std::is_default_constructible<T>::value;
    std::is_copy_constructible<T>::value;
    std::is_move_constructible<T>::value;
    std::is_destructible<T>::value;
    requires !std::is_same<T, Jacobian>::value;
    requires IsFrameAwareJacobian<T>;
    typename T::JacobianTag;
};

class Jacobian {

    using VariantType = JacobianVariant<KeplerianJacobian, EquinoctialJacobian>;

    friend std::ostream& operator<<(std::ostream& os, const Jacobian& jacobian);

  public:
    Jacobian() :
        _jacobian(CartesianJacobian<frames::primary>())
    {
    }

    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    Jacobian(CartesianJacobian<frame> jacobian) :
        _jacobian(jacobian)
    {
    }

    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    Jacobian(KeplerianJacobian<frame> jacobian) :
        _jacobian(jacobian)
    {
    }

    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    Jacobian(EquinoctialJacobian<frame> jacobian) :
        _jacobian(jacobian)
    {
    }

    ~Jacobian() = default;

    bool operator==(const Jacobian& other) const;
    Jacobian operator+(const Jacobian& other) const;
    Jacobian& operator+=(const Jacobian& other);
    Jacobian operator-(const Jacobian& other) const;
    Jacobian& operator-=(const Jacobian& other);

    Jacobian operator*(const Unitless& multiplier) const;
    Jacobian& operator*=(const Unitless& multiplier);
    Jacobian operator/(const Unitless& divisor) const;
    Jacobian& operator/=(const Unitless& divisor);

    StateTransitionMatrixRate operator*(const StateTransitionMatrix& stm) const;

    std::vector<double> force_to_double_vector() const;

    const VariantType& extract() const;
    VariantType& extract();

    constexpr std::size_t index() const { return _jacobian.index(); }

    template <typename T>
    static constexpr std::size_t get_set_id()
    {
        return get_variant_index<VariantType, T, 0>();
    }

  private:
    VariantType _jacobian;
};

} // namespace astro
} // namespace astrea
