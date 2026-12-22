/**
 * @file CovarianceBase.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief This file defines the CovarianceBase class and its associated methods.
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

#include <tuple>
#include <type_traits>
#include <utility>

#include <math/matrix/ElementMatrix.hpp>

#include <astro/frames/framework.hpp>
#include <astro/types/concepts.hpp>
#include <astro/types/type_traits.hpp>

namespace astrea {
namespace astro {

namespace {

template <typename StateTuple, std::size_t col, typename Seq>
struct CovarianceDifferenceColumnTuple;

template <typename StateTuple, std::size_t col, std::size_t... row>
struct CovarianceDifferenceColumnTuple<StateTuple, col, std::index_sequence<row...>> {
    using ColType = std::tuple_element_t<col, StateTuple>;
    using type    = std::tuple<remove_cv_ref<decltype(std::tuple_element_t<row, StateTuple>{} * ColType{})>...>;
};

template <typename StateTuple, typename Seq>
struct CovarianceDifferenceColMajorTuplePack;

template <typename StateTuple, std::size_t... col>
struct CovarianceDifferenceColMajorTuplePack<StateTuple, std::index_sequence<col...>> {
    using type =
        tuple_cat_type_t<typename CovarianceDifferenceColumnTuple<StateTuple, col, std::make_index_sequence<std::tuple_size_v<StateTuple>>>::type...>;
};

} // namespace

template <typename StateArrayType>
inline consteval auto get_covariance_element_matrix()
{
    using StateTuple = typename StateArrayType::TupleType;

    using ColMajorTupleType =
        typename CovarianceDifferenceColMajorTuplePack<StateTuple, std::make_index_sequence<std::tuple_size_v<StateTuple>>>::type;

    const auto colMajorElementMatrix = [&]<std::size_t... idx>(std::index_sequence<idx...>) {
        return math::ElementMatrix<StateArrayType::size, StateArrayType::size, remove_cv_ref<std::tuple_element_t<idx, ColMajorTupleType>>...>{
            std::get<idx>(ColMajorTupleType{})...
        };
    }(std::make_index_sequence<std::tuple_size_v<ColMajorTupleType>>{});

    return colMajorElementMatrix.transpose();
}

template <typename StateArrayType>
inline consteval auto get_covariance_rate_element_matrix()
{
    return get_covariance_element_matrix<StateArrayType>() / Time{};
}

template <typename T>
concept IsCovarianceImpl = requires {
    typename T::MatrixType;
    typename T::CovarianceTag;
    requires IsFrameAware<T>;
};

template <typename T>
concept IsCovarianceRateImpl = requires {
    typename T::MatrixType;
    typename T::CovarianceRateTag;
    requires IsFrameAware<T>;
};

template <typename Derived_T, typename Derived_U>
concept IsCompatibleCovariance =
    ((IsCovarianceImpl<Derived_U> && IsCovarianceImpl<Derived_T>) ||
     (IsCovarianceRateImpl<Derived_U> && IsCovarianceRateImpl<Derived_T>)) &&
    math::IsCompatibleElementMatrix<typename Derived_T::MatrixType, typename Derived_U::MatrixType> &&
    equivalent(Derived_T::frame, Derived_U::frame);

template <typename Derived_T, typename Array_T>
struct CovarianceBaseImpl;

template <typename Derived_T, std::size_t _size_, typename... Elements_T>
struct CovarianceBaseImpl<Derived_T, math::ElementMatrix<_size_, _size_, Elements_T...>> {

    static constexpr std::size_t size = _size_;
    using MatrixType                  = math::ElementMatrix<_size_, _size_, Elements_T...>;

    inline constexpr CovarianceBaseImpl()          = default;
    inline constexpr virtual ~CovarianceBaseImpl() = default;

    inline constexpr CovarianceBaseImpl(const Elements_T&... elements) :
        _elements(elements...)
    {
    }

    inline constexpr CovarianceBaseImpl(const MatrixType& elements) :
        _elements(elements)
    {
    }

    template <typename... DiagonalArgs>
        requires(sizeof...(DiagonalArgs) == _size_)
    static constexpr Derived_T from_diagonal(const DiagonalArgs&... diagElements)
    {
        Derived_T retval{};

        [&]<std::size_t... idx>(std::index_sequence<idx...>) {
            ((retval.template get<idx, idx>() = diagElements), ...);
        }(std::make_index_sequence<sizeof...(DiagonalArgs)>{});

        return retval;
    }

    static inline constexpr Derived_T identity() { return Derived_T(MatrixType::identity()); }

    template <typename T>
        requires(math::IsScalarThatCanMultiply<T, Elements_T...> && (std::is_arithmetic_v<T> || std::is_same_v<T, Unitless>))
    inline constexpr Derived_T operator*(const T& scalar) const
    {
        return Derived_T{ _elements * scalar };
    }

    template <typename T>
        requires(math::IsScalarThatCanMultiply<T, Elements_T...> && !std::is_arithmetic_v<T> && !std::is_same_v<T, Unitless>)
    inline constexpr auto operator*(const T& scalar) const
    {
        return _elements * scalar;
    }

    template <typename T>
        requires(math::IsScalarThatCanMultiply<T, Elements_T...> && (std::is_arithmetic_v<T> || std::is_same_v<T, Unitless>))
    inline constexpr Derived_T& operator*=(const T& scalar)
    {
        _elements *= scalar;
        return static_cast<Derived_T&>(*this);
    }

    template <typename T>
        requires(math::IsScalarThatCanDivide<T, Elements_T...> && (std::is_arithmetic_v<T> || std::is_same_v<T, Unitless>))
    inline constexpr Derived_T operator/(const T& scalar) const
    {
        return Derived_T{ _elements / scalar };
    }

    template <typename T>
        requires(math::IsScalarThatCanDivide<T, Elements_T...> && !std::is_arithmetic_v<T> && !std::is_same_v<T, Unitless>)
    inline constexpr auto operator/(const T& scalar) const
    {
        return _elements / scalar;
    }

    template <typename T>
        requires(math::IsScalarThatCanDivide<T, Elements_T...> && (std::is_arithmetic_v<T> || std::is_same_v<T, Unitless>))
    inline constexpr Derived_T& operator/=(const T& scalar)
    {
        _elements /= scalar;
        return static_cast<Derived_T&>(*this);
    }

    inline constexpr Derived_T& operator=(const Derived_T& other)
    {
        _elements = other._elements;
        return static_cast<Derived_T&>(*this);
    }

    inline constexpr Derived_T& operator=(Derived_T&& other) noexcept
    {
        _elements = std::move(other._elements);
        return static_cast<Derived_T&>(*this);
    }

    template <typename Derived_U>
        requires(IsCompatibleCovariance<Derived_T, Derived_U>)
    inline constexpr Derived_T& operator=(const Derived_U& other)
    {
        _elements = other._elements;
        return static_cast<Derived_T&>(*this);
    }

    template <typename Derived_U>
        requires(IsCompatibleCovariance<Derived_T, Derived_U>)
    inline constexpr Derived_T& operator=(Derived_U&& other) noexcept
    {
        _elements = std::move(other._elements);
        return static_cast<Derived_T&>(*this);
    }

    template <std::size_t idx>
    inline constexpr auto& get()
    {
        return _elements.template get<idx>();
    }

    template <std::size_t idx>
    inline constexpr const auto& get() const
    {
        return _elements.template get<idx>();
    }

    template <std::size_t row, std::size_t col>
    inline constexpr auto& get()
    {
        return _elements.template get<row, col>();
    }

    template <std::size_t row, std::size_t col>
    inline constexpr const auto& get() const
    {
        return _elements.template get<row, col>();
    }

    template <typename Derived_U>
        requires(IsCompatibleCovariance<Derived_T, Derived_U>)
    inline constexpr Derived_T operator+(const Derived_U& other) const
    {
        return { _elements + other._elements };
    }

    template <typename Derived_U>
        requires(IsCompatibleCovariance<Derived_T, Derived_U>)
    inline constexpr Derived_T& operator+=(const Derived_U& other)
    {
        _elements += other._elements;
        return static_cast<Derived_T&>(*this);
    }

    template <typename Derived_U>
        requires(IsCompatibleCovariance<Derived_T, Derived_U>)
    inline constexpr Derived_T operator-(const Derived_U& other) const
    {
        return { _elements - other._elements };
    }

    inline constexpr Derived_T operator-() const { return { -_elements }; }

    template <typename Derived_U>
        requires(IsCompatibleCovariance<Derived_T, Derived_U>)
    inline constexpr Derived_T& operator-=(const Derived_U& other)
    {
        _elements -= other._elements;
        return static_cast<Derived_T&>(*this);
    }

    template <typename Derived_U>
        requires(IsCompatibleCovariance<Derived_T, Derived_U>)
    inline constexpr bool operator==(const Derived_U& other) const
    {
        return _elements == other._elements;
    }

    template <typename Derived_U>
        requires(IsCompatibleCovariance<Derived_T, Derived_U>)
    inline constexpr bool operator!=(const Derived_U& other) const
    {
        return _elements != other._elements;
    }

    template <typename OtherMatrix>
        requires(IsCovarianceImpl<OtherMatrix>)
    inline constexpr auto operator*(const OtherMatrix& other) const
    {
        return _elements * other.force_to_element_matrix();
    }

    template <std::size_t row>
    inline constexpr auto get_row() const
    {
        return _elements.template get_row<row>();
    }

    template <std::size_t col>
    inline constexpr auto get_col() const
    {
        return _elements.template get_col<col>();
    }

    inline constexpr auto transpose() const { return _elements.transpose(); }

    inline constexpr auto force_to_element_matrix() const { return _elements; }
    inline constexpr auto force_to_tuple() const { return _elements.to_tuple(); }
    inline constexpr auto force_to_double_vector() const { return _elements.force_to_double_vector(); }

  protected:
    math::ElementMatrix<_size_, _size_, Elements_T...> _elements;
};

template <typename State_T>
class CovarianceBase
    : public CovarianceBaseImpl<CovarianceBase<State_T>, decltype(get_covariance_element_matrix<typename State_T::ArrayType>())> {

  public:
    static constexpr auto frame = State_T::frame; //!< The frame in which the covariance matrix is defined
    using CovarianceTag         = void;           //!< A tag type to identify covariance matrices
    using StateType             = State_T;        //!< The underlying state type the covariance is associated with
    using StateArrayType        = typename State_T::ArrayType; //!< The underlying array type representing the state
    using MatrixType = decltype(get_covariance_element_matrix<StateArrayType>()); //!< The underlying array type representing the covariance matrix

    using Base = CovarianceBaseImpl<CovarianceBase<State_T>, MatrixType>;
    using Base::Base;
    using Base::operator=;

    static_assert(StateArrayType::n_row > 0 && StateArrayType::n_col == 1, "State_T::ArrayType must be a column vector with at least one row");
};

template <typename State_T>
class CovarianceRateBase
    : public CovarianceBaseImpl<CovarianceRateBase<State_T>, decltype(get_covariance_rate_element_matrix<typename State_T::ArrayType>())> {

  public:
    static constexpr auto frame = State_T::frame; //!< The frame in which the covariance rate matrix is defined
    using CovarianceRateTag     = void;           //!< A tag type to identify covariance rate matrices
    using StateType             = State_T;        //!< The underlying state type the covariance rate is associated with
    using StateArrayType        = typename State_T::ArrayType; //!< The underlying array type representing the state
    using MatrixType =
        decltype(get_covariance_rate_element_matrix<StateArrayType>()); //!< The underlying array type representing the covariance rate matrix

    using Base = CovarianceBaseImpl<CovarianceRateBase<State_T>, MatrixType>;
    using Base::Base;
    using Base::operator=;

    static_assert(StateArrayType::n_row > 0 && StateArrayType::n_col == 1, "State_T::ArrayType must be a column vector with at least one row");
};

template <typename State_T>
inline std::ostream& operator<<(std::ostream& os, const CovarianceBase<State_T>& covariance)
{
    os << covariance.force_to_element_matrix();
    return os;
}

template <typename State_T>
inline std::ostream& operator<<(std::ostream& os, const CovarianceRateBase<State_T>& covarianceRate)
{
    os << covarianceRate.force_to_element_matrix();
    return os;
}

} // namespace astro
} // namespace astrea
