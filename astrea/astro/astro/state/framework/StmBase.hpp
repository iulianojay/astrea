/**
 * @file StmBase.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief This file defines the StmBase class and its associated methods.
 * @date 2025-08-02
 *
 * @copyright Copyright (c) 2025 Jay Iuliano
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

template <typename PartialType, typename StateTuple, typename Seq>
struct StmColMajorTuplePack;

template <typename PartialType, typename StateTuple, std::size_t... I>
struct StmColMajorTuplePack<PartialType, StateTuple, std::index_sequence<I...>> {
    using type = tuple_cat_type_t<typename PartialType::template partial_in_tuple<std::tuple_element_t<I, StateTuple>>...>;
};

} // namespace

template <typename StateArrayType>
inline consteval auto get_stm_element_matrix()
{
    /**
     * s = [s0, s1, ..., sn] where si is the ith component of the state vector
     *
     * ds/ds0 = |ds0/ds00, ds0/ds01, ..., ds0/ds0n| where dsi/ds0j is the partial derivative of the ith component with
     *          |ds1/ds00, ds1/ds01, ..., ds1/ds0n| respect to the state vector so each column follows the pattern
     *          | ...                             | (dsi/dt)/ds0j
     *          |dsn/ds00, dsn/ds01, ..., dsn/ds0n|
     */
    using StateTuple = typename StateArrayType::TupleType;

    // Get the partials of the state array with respect to each element of the state array as a tuple, then concatenate
    // all the tuples
    //
    // std::tuple<
    //   std::tuple<ds0/ds00, ds1/ds00, ..., dsn/ds00>
    //   std::tuple<ds0/ds01, ds1/ds01, ..., dsn/ds01>
    //   std::tuple<ds0/ds02, ds1/ds02, ..., dsn/ds02>
    //   ...
    // > -> std::tuple<ds0/ds00, ds1/ds00, ..., dsn/ds00, ds0/ds01, ds1/ds01, ..., dsn/ds01, ...>
    //
    using ColMajorTupleType =
        typename StmColMajorTuplePack<StateArrayType, StateTuple, std::make_index_sequence<std::tuple_size_v<StateTuple>>>::type;

    // Take the flat tuple and convert it into an ElementMatrix of the correct size
    //
    // std::tuple<ds0/ds00, ds1/ds00, ..., dsn/ds00, ds0/ds01, ds1/ds01, ..., dsn/ds01, ...> ->
    // ElementMatrix<size, size, ds0/ds00, ds1/ds00, ..., dsn/ds00, ds0/ds01, ds1/ds01, ..., dsn/ds01, ...>
    //
    const auto colMajorElementMatrix = [&]<std::size_t... idx>(std::index_sequence<idx...>) {
        return math::ElementMatrix<StateArrayType::size, StateArrayType::size, remove_cv_ref<std::tuple_element_t<idx, ColMajorTupleType>>...>{
            std::get<idx>(ColMajorTupleType{})...
        };
    }(std::make_index_sequence<std::tuple_size_v<ColMajorTupleType>>{});

    // but this is in column-major order, so we need to transpose
    return colMajorElementMatrix.transpose();
}


template <typename StateArrayType>
inline consteval auto get_stm_rate_element_matrix()
{
    return get_stm_element_matrix<StateArrayType>() / Time{};
}

template <typename T>
concept IsStmImpl = requires {
    typename T::MatrixType;
    typename T::StmTag;
    requires IsFrameAware<T>;
};

template <typename T>
concept IsStmRateImpl = requires {
    typename T::MatrixType;
    typename T::StmRateTag;
    requires IsFrameAware<T>;
};

template <typename Derived_T, typename Derived_U>
concept IsCompatibleStm =
    ((IsStmImpl<Derived_U> && IsStmImpl<Derived_T>) || (IsStmRateImpl<Derived_U> && IsStmRateImpl<Derived_T>)) &&
    math::IsCompatibleElementMatrix<typename Derived_T::MatrixType, typename Derived_U::MatrixType> &&
    equivalent(Derived_T::frame, Derived_U::frame);

template <typename Derived_T, typename Array_T>
struct StmBaseImpl;

template <typename Derived_T, std::size_t _size_, typename... Elements_T>
struct StmBaseImpl<Derived_T, math::ElementMatrix<_size_, _size_, Elements_T...>> {

    static constexpr std::size_t size = _size_;                            //!< The width of the matrix
    using MatrixType = math::ElementMatrix<_size_, _size_, Elements_T...>; //!< The underlying array type representing the STM.

    inline constexpr StmBaseImpl()          = default;
    inline constexpr virtual ~StmBaseImpl() = default;

    /**
     * @brief Constructor for Stm with specified elements.
     *
     * @param elements The elements to initialize the Stm with.
     */
    inline constexpr StmBaseImpl(const Elements_T&... elements) :
        _elements(elements...)
    {
    }

    /**
     * @brief Constructor for Stm with an ElementMatrix.
     *
     * @param elements The ElementMatrix to initialize the Stm with.
     */
    inline constexpr StmBaseImpl(const MatrixType& elements) :
        _elements(elements)
    {
    }

    /**
     * @brief Constructor for Stm with an ElementMatrix (move semantics).
     *
     * @param elements The ElementMatrix to initialize the Stm with.
     */
    static inline constexpr Derived_T identity() { return Derived_T(MatrixType::identity()); }

    /**
     * @brief Inequality comparison between equivalent Derived_Ts.
     *
     * @tparam elements_u The types of the elements in the other array.
     * @param other The other Derived_T to compare.
     * @return True if any corresponding elements are not equal, false otherwise.
     */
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

    /**
     * @brief Multiplication assignment by a scalar.
     *
     * @tparam T The type of the scalar.
     * @param scalar The scalar to multiply by.
     * @return A reference to the modified Derived_T after multiplication.
     */
    template <typename T>
        requires(math::IsScalarThatCanMultiply<T, Elements_T...> && (std::is_arithmetic_v<T> || std::is_same_v<T, Unitless>))
    inline constexpr Derived_T& operator*=(const T& scalar)
    {
        _elements *= scalar;
        return static_cast<Derived_T&>(*this);
    }

    /**
     * @brief Division by a scalar.
     *
     * @tparam T The type of the scalar.
     * @param scalar The scalar to divide by.
     * @return A new Derived_T representing the result of the division.
     */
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

    /**
     * @brief Division assignment by a scalar.
     *
     * @tparam T The type of the scalar.
     * @param scalar The scalar to divide by.
     * @return A reference to the modified Derived_T after division.
     */
    template <typename T>
        requires(math::IsScalarThatCanDivide<T, Elements_T...> && (std::is_arithmetic_v<T> || std::is_same_v<T, Unitless>))
    inline constexpr Derived_T& operator/=(const T& scalar)
    {
        _elements /= scalar;
        return static_cast<Derived_T&>(*this);
    }

    /**
     * @brief Copy assignment operator for the Derived_T.
     *
     * @param other The Derived_T to copy from.
     * @return A reference to the assigned Derived_T.
     */
    inline constexpr Derived_T& operator=(const Derived_T& other)
    {
        _elements = other._elements;
        return static_cast<Derived_T&>(*this);
    }

    /**
     * @brief Move assignment operator for the Derived_T.
     *
     * @param other The Derived_T to move from.
     * @return A reference to the assigned Derived_T.
     */
    inline constexpr Derived_T& operator=(Derived_T&& other) noexcept
    {
        _elements = std::move(other._elements);
        return static_cast<Derived_T&>(*this);
    }

    /**
     * @brief Copy assignment operator for compatible Derived_Ts.
     *
     * @tparam elements_u The types of the elements in the other Derived_T.
     * @param other The Derived_T to copy from.
     * @return A reference to the assigned Derived_T.
     */
    template <typename Derived_U>
        requires(IsCompatibleStm<Derived_T, Derived_U>)
    inline constexpr Derived_T& operator=(const Derived_U& other)
    {
        _elements = other._elements;
        return static_cast<Derived_T&>(*this);
    }

    /**
     * @brief Move assignment operator for compatible Derived_Ts.
     *
     * @tparam elements_u The types of the elements in the other Derived_T.
     * @param other The Derived_T to move from.
     * @return A reference to the assigned Derived_T.
     */
    template <typename Derived_U>
        requires(IsCompatibleStm<Derived_T, Derived_U>)
    inline constexpr Derived_T& operator=(Derived_U&& other) noexcept
    {
        _elements = std::move(other._elements);
        return static_cast<Derived_T&>(*this);
    }

    /**
     * @brief Access an element of the array by its flat index.
     *
     * @tparam idx The flat index of the element to access.
     * @return The element at the specified index.
     */
    template <std::size_t idx>
    inline constexpr auto& get()
    {
        return _elements.template get<idx>();
    }

    /**
     * @brief Access an element of the array by its flat index (const version).
     *
     * @tparam idx The flat index of the element to access.
     * @return The element at the specified index.
     */
    template <std::size_t idx>
    inline constexpr const auto& get() const
    {
        return _elements.template get<idx>();
    }

    /**
     * @brief Addition between equivalent Derived_Ts.
     *
     * @tparam elements_u The types of the elements in the other array.
     * @param other The other Derived_T to add.
     * @return A new Derived_T representing the sum of the two arrays.
     */
    template <typename Derived_U>
        requires(IsCompatibleStm<Derived_T, Derived_U>)
    inline constexpr Derived_T operator+(const Derived_U& other) const
    {
        return { _elements + other._elements };
    }

    /**
     * @brief Addition assignment between equivalent Derived_Ts.
     *
     * @tparam elements_u The types of the elements in the other array.
     * @param other The other Derived_T to add.
     * @return A reference to the modified Derived_T after addition.
     */
    template <typename Derived_U>
        requires(IsCompatibleStm<Derived_T, Derived_U>)
    inline constexpr Derived_T& operator+=(const Derived_U& other)
    {
        _elements += other._elements;
        return static_cast<Derived_T&>(*this);
    }

    /**
     * @brief Unary negation of the Derived_T.
     *
     * @return A new Derived_T with all elements negated.
     */
    inline constexpr Derived_T operator-() const { return { -_elements }; }

    /**
     * @brief Subtraction between equivalent Derived_Ts.
     *
     * @tparam elements_u The types of the elements in the other array.
     * @param other The other Derived_T to subtract.
     * @return A new Derived_T representing the difference of the two arrays.
     */
    template <typename Derived_U>
        requires(IsCompatibleStm<Derived_T, Derived_U>)
    inline constexpr Derived_T operator-(const Derived_U& other) const
    {
        return { _elements - other._elements };
    }

    /**
     * @brief Subtraction assignment between equivalent Derived_Ts.
     *
     * @tparam elements_u The types of the elements in the other array.
     * @param other The other Derived_T to subtract.
     * @return A reference to the modified Derived_T after subtraction.
     */
    template <typename Derived_U>
        requires(IsCompatibleStm<Derived_T, Derived_U>)
    inline constexpr Derived_T& operator-=(const Derived_U& other)
    {
        _elements -= other._elements;
        return static_cast<Derived_T&>(*this);
    }

    /**
     * @brief Equality comparison between equal Derived_Ts.
     *
     * Use a hidden-friend non-member to avoid C++20 rewritten-member ambiguity warnings with `x == y`.
     */
    friend inline constexpr bool operator==(const Derived_T& lhs, const Derived_T& rhs)
    {
        return lhs._elements == rhs._elements;
    }

    /**
     * @brief Equality comparison between equivalent orbital element types.
     *
     * Use a hidden-friend non-member to keep direct comparability without member-operator rewrite ambiguity.
     */
    template <typename Derived_U>
        requires(IsCompatibleStm<Derived_T, Derived_U> && !IsSameUnderlyingType<Derived_T, Derived_U>)
    friend inline constexpr bool operator==(const Derived_T& lhs, const Derived_U& rhs)
    {
        return lhs._elements == rhs._elements;
    }

    /**
     * @brief Access an element of the Derived_T by its row and column indices.
     *
     * @tparam row The row index of the element.
     * @tparam col The column index of the element.
     * @return A reference to the element at the specified row and column.
     */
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

    /**
     * @brief Access a row of the Derived_T by its index.
     *
     * @tparam row The index of the row to access.
     * @return A new ElementMatrix representing the specified row.
     */
    template <std::size_t row>
    inline constexpr auto get_row() const
    {
        return _elements.template get_row<row>();
    }

    /**
     * @brief Access a column of the Derived_T by its index.
     *
     * @tparam col The index of the column to access.
     * @return A new ElementMatrix representing the specified column.
     */
    template <std::size_t col>
    inline constexpr auto get_col() const
    {
        return _elements.template get_col<col>();
    }

    /**
     * @brief Transpose of the Derived_T.
     *
     * @return A new Derived_T representing the transpose of the original array.
     */
    inline constexpr auto transpose() const { return _elements.transpose(); }

    /**
     * @brief Convert the Derived_T to a raw ElementMatrix.
     *
     * @return An ElementMatrix containing the elements of the matrix.
     */
    inline constexpr auto force_to_element_matrix() const { return _elements; }

    /**
     * @brief Convert the Derived_T to a raw tuple.
     *
     * @return A tuple containing the elements of the matrix.
     */
    inline constexpr auto force_to_tuple() const { return _elements.to_tuple(); }

    /**
     * @brief Flatten the Derived_T to a 1D vector of doubles.
     *
     * @return A std::vector<double> representing the flattened version of the original matrix.
     */
    inline constexpr auto force_to_double_vector() const { return _elements.force_to_double_vector(); }

  protected:
    math::ElementMatrix<_size_, _size_, Elements_T...> _elements; //!< The underlying Derived_T representing the stm.
};

template <typename State_T>
class StmBase : public StmBaseImpl<StmBase<State_T>, decltype(get_stm_element_matrix<typename State_T::ArrayType>())> {

  public:
    static constexpr auto frame = State_T::frame; //!< The frame in which the stm is defined
    using StmTag                = void;           //!< Tag type used by IsStmImpl concept detection.
    using StateType             = State_T;        //!< The underlying state type the stm is associated with.
    using StateArrayType        = typename State_T::ArrayType; //!< The underlying array type representing the state.

    using Base = StmBaseImpl<StmBase<State_T>, decltype(get_stm_element_matrix<StateArrayType>())>;
    using Base::Base;
    using Base::operator=;

    static_assert(StateArrayType::n_row > 0 && StateArrayType::n_col == 1, "State_T::ArrayType must be a column vector with at least one row");
};

template <typename State_T>
class StmRateBase
    : public StmBaseImpl<StmRateBase<State_T>, decltype(get_stm_rate_element_matrix<typename State_T::ArrayType>())> {

  public:
    static constexpr auto frame = State_T::frame;
    using StmRateTag            = void;    //!< Tag type used by IsStmRateImpl concept detection.
    using StateType             = State_T; //!< The underlying state type the stm is associated with.
    using StateArrayType        = typename State_T::ArrayType; //!< The underlying array type representing the state.

    using Base = StmBaseImpl<StmRateBase<State_T>, decltype(get_stm_rate_element_matrix<StateArrayType>())>;
    using Base::Base;
    using Base::operator=;

    static_assert(StateArrayType::n_row > 0 && StateArrayType::n_col == 1, "State_T::ArrayType must be a column vector with at least one row");
};

template <typename State_T>
inline std::ostream& operator<<(std::ostream& os, const StmBase<State_T>& stm)
{
    os << stm.force_to_element_matrix();
    return os;
}

template <typename State_T>
inline std::ostream& operator<<(std::ostream& os, const StmRateBase<State_T>& stmRate)
{
    os << stmRate.force_to_element_matrix();
    return os;
}

} // namespace astro
} // namespace astrea
