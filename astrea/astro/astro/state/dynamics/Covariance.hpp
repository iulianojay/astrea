/**
 * @file Covariance.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Header file for the Covariance class.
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
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details. You should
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
#include <astro/state/framework/CovarianceBase.hpp>
#include <astro/state/orbital_elements/Cartesian.hpp>
#include <astro/state/orbital_elements/Equinoctial.hpp>
#include <astro/state/orbital_elements/Keplerian.hpp>
#include <astro/types/type_traits.hpp>
#include <astro/types/variant_util.hpp>

namespace astrea {
namespace astro {

template <IsFrame auto _frame_>
using CartesianCovariance = CovarianceBase<Cartesian<_frame_>, _frame_>;

template <IsFrame auto _frame_>
using KeplerianCovariance = CovarianceBase<Keplerian<_frame_>, _frame_>;

template <IsFrame auto _frame_>
using EquinoctialCovariance = CovarianceBase<Equinoctial<_frame_>, _frame_>;


template <template <auto> class... FrameIndexedTypes>
using CovarianceVariant = typename detail::tuple_to_variant<typename detail::multi_tuple_cat<
    typename detail::apply_nttp_template<CartesianCovariance, detail::AllRegisteredFrames>::type,
    typename detail::apply_nttp_template<FrameIndexedTypes, detail::AllRegisteredFrames>::type...>::type>::type;

template <typename T>
concept IsFrameAwareCovariance = requires { T::frame; };

template <typename T>
concept IsCovariance = requires(T) {
    std::is_same<T, remove_cv_ref<T>>::value;
    std::is_default_constructible<T>::value;
    std::is_copy_constructible<T>::value;
    std::is_move_constructible<T>::value;
    std::is_destructible<T>::value;
    requires !std::is_same<T, Covariance>::value;
    requires IsFrameAwareCovariance<T>;
    typename T::CovarianceTag;
};

class Covariance {

    using VariantType = CovarianceVariant<KeplerianCovariance, EquinoctialCovariance>;

    friend std::ostream& operator<<(std::ostream& os, const Covariance& covariance);

  public:
    Covariance() :
        _covariance(CartesianCovariance<frames::primary>())
    {
    }

    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    Covariance(CartesianCovariance<frame> covariance) :
        _covariance(covariance)
    {
    }

    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    Covariance(KeplerianCovariance<frame> covariance) :
        _covariance(covariance)
    {
    }

    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    Covariance(EquinoctialCovariance<frame> covariance) :
        _covariance(covariance)
    {
    }

    ~Covariance() = default;

    bool operator==(const Covariance& other) const;
    Covariance operator+(const Covariance& other) const;
    Covariance& operator+=(const Covariance& other);
    Covariance operator-(const Covariance& other) const;
    Covariance& operator-=(const Covariance& other);

    Covariance operator*(const Unitless& multiplier) const;
    Covariance& operator*=(const Unitless& multiplier);
    Covariance operator/(const Unitless& divisor) const;
    Covariance& operator/=(const Unitless& divisor);

    std::vector<double> force_to_double_vector() const;

    const VariantType& extract() const;
    VariantType& extract();

    constexpr std::size_t index() const { return _covariance.index(); }

    template <typename T>
    static constexpr std::size_t get_set_id()
    {
        return get_variant_index<VariantType, T, 0>();
    }

  private:
    VariantType _covariance;
};

} // namespace astro
} // namespace astrea
