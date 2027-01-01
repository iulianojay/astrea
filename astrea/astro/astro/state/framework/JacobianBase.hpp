/**
 * @file JacobianBase.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief This file defines the JacobianBase class and its associated methods.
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

#include <cmath>
#include <iosfwd>
#include <limits>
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

template <typename DependentTuple, typename IndependentTuple, std::size_t col, typename Seq>
struct JacobianPartialColumnTuple;

template <typename DependentTuple, typename IndependentTuple, std::size_t col, std::size_t... row>
struct JacobianPartialColumnTuple<DependentTuple, IndependentTuple, col, std::index_sequence<row...>> {
    using IndependentT = std::tuple_element_t<col, IndependentTuple>;
    using type = std::tuple<std::remove_cvref_t<decltype(std::tuple_element_t<row, DependentTuple>{} / IndependentT{})>...>;
};

template <typename DependentTuple, typename IndependentTuple, typename Seq>
struct JacobianColMajorTuplePack;

template <typename DependentTuple, typename IndependentTuple, std::size_t... col>
struct JacobianColMajorTuplePack<DependentTuple, IndependentTuple, std::index_sequence<col...>> {
    using type =
        tuple_cat_type_t<typename JacobianPartialColumnTuple<DependentTuple, IndependentTuple, col, std::make_index_sequence<std::tuple_size_v<DependentTuple>>>::type...>;
};

} // namespace

namespace detail {

template <std::size_t col, typename ElementsT, typename JacobianMatrixT, typename MeasureFn>
inline void fill_numerical_jacobian_column(const ElementsT& elements0, JacobianMatrixT& jacobian, MeasureFn&& measure)
{
    const double cbrtEps = std::cbrt(std::numeric_limits<double>::epsilon());

    using ArrayT = typename ElementsT::ArrayType;

    ArrayT arrayPlus  = elements0.force_to_element_array();
    ArrayT arrayMinus = elements0.force_to_element_array();

    using ValueT          = std::remove_cvref_t<decltype(arrayPlus.template get<col>())>;
    const ValueT x0       = arrayPlus.template get<col>();
    const ValueT unitStep = 1.0 * ValueT::unit;
    const ValueT step     = cbrtEps * ((abs(x0) > unitStep) ? abs(x0) : unitStep);
    const auto twoStep    = step + step;

    arrayPlus.template get<col>() += step;
    arrayMinus.template get<col>() -= step;

    const ElementsT elementsPlus{ arrayPlus };
    const ElementsT elementsMinus{ arrayMinus };

    const auto fPlus  = measure(elementsPlus).force_to_element_array();
    const auto fMinus = measure(elementsMinus).force_to_element_array();

    [&]<std::size_t... row>(std::index_sequence<row...>) {
        ((jacobian.template get<row, col>() = (fPlus.template get<row>() - fMinus.template get<row>()) / twoStep), ...);
    }(std::make_index_sequence<ArrayT::size>{});
}

template <typename ElementsT, typename JacobianMatrixT, typename MeasureFn, std::size_t... col>
inline void
    fill_numerical_jacobian(const ElementsT& elements0, JacobianMatrixT& jacobian, MeasureFn&& measure, std::index_sequence<col...>)
{
    (fill_numerical_jacobian_column<col>(elements0, jacobian, std::forward<MeasureFn>(measure)), ...);
}

template <typename ElementsT, typename JacobianMatrixT, typename MeasureFn>
inline JacobianMatrixT compute_numerical_jacobian(const ElementsT& elements0, MeasureFn&& measure)
{
    JacobianMatrixT jacobian;
    fill_numerical_jacobian(elements0, jacobian, std::forward<MeasureFn>(measure), std::make_index_sequence<ElementsT::ArrayType::size>{});
    return jacobian;
}

} // namespace detail

template <typename DependentArrayType, typename IndependentArrayType>
inline consteval auto get_jacobian_partial_matrix()
{
    using DependentTuple   = typename DependentArrayType::TupleType;
    using IndependentTuple = typename IndependentArrayType::TupleType;

    using ColMajorTupleType =
        typename JacobianColMajorTuplePack<DependentTuple, IndependentTuple, std::make_index_sequence<std::tuple_size_v<IndependentTuple>>>::type;

    // Take the flat tuple and convert it into an ElementMatrix of the correct size
    //
    // std::tuple<df0/ds0, df1/ds0, ..., dfn/ds0, df0/ds1, df1/ds1, ..., dfn/ds1, ...> ->
    // ElementMatrix<size, size, df0/ds0, df1/ds0, ..., dfn/ds0, df0/ds1, df1/ds1, ..., dfn/ds1, ...>
    //
    const auto colMajorElementMatrix = [&]<std::size_t... idx>(std::index_sequence<idx...>) {
        return math::ElementMatrix<DependentArrayType::size, IndependentArrayType::size, remove_cv_ref<std::tuple_element_t<idx, ColMajorTupleType>>...>{
            std::get<idx>(ColMajorTupleType{})...
        };
    }(std::make_index_sequence<std::tuple_size_v<ColMajorTupleType>>{});

    // but this is in column-major order, so we need to transpose
    return colMajorElementMatrix.transpose();
}

template <typename T>
concept IsJacobianImpl = requires {
    typename T::MatrixType;
    typename T::JacobianTag;
    requires IsFrameAware<T>;
};

template <typename Derived_T, typename Derived_U>
concept IsCompatibleJacobian = IsJacobianImpl<Derived_U> && IsJacobianImpl<Derived_T> &&
                               math::IsCompatibleElementMatrix<typename Derived_T::MatrixType, typename Derived_U::MatrixType> &&
                               equivalent(Derived_T::frame, Derived_U::frame);

template <typename Derived_T, typename Array_T>
struct JacobianBaseImpl;

template <typename Derived_T, std::size_t _n_row_, std::size_t _n_col_, typename... Elements_T>
struct JacobianBaseImpl<Derived_T, math::ElementMatrix<_n_row_, _n_col_, Elements_T...>> {

    static constexpr std::size_t n_row = _n_row_; //!< Number of rows.
    static constexpr std::size_t n_col = _n_col_; //!< Number of columns.
    static constexpr std::size_t size  = _n_row_; //!< Backward-compatible row size for existing square Jacobians.
    using MatrixType = math::ElementMatrix<_n_row_, _n_col_, Elements_T...>; //!< The underlying array type representing the JACOBIAN.

    /**
     * @brief Default constructor for JacobianBaseImpl.
     */
    inline constexpr JacobianBaseImpl() = default;

    /**
     * @brief Virtual destructor for JacobianBaseImpl.
     */
    inline constexpr virtual ~JacobianBaseImpl() = default;

    /**
     * @brief Constructor for Jacobian with specified elements.
     *
     * @param elements The elements to initialize the Jacobian with.
     */
    inline constexpr JacobianBaseImpl(const Elements_T&... elements) :
        _elements(elements...)
    {
    }

    /**
     * @brief Constructor for Jacobian with an ElementMatrix.
     *
     * @param elements The ElementMatrix to initialize the Jacobian with.
     */
    inline constexpr JacobianBaseImpl(const MatrixType& elements) :
        _elements(elements)
    {
    }

    template <typename... DiagonalArgs>
        requires(_n_row_ == _n_col_ && sizeof...(DiagonalArgs) == _n_row_)
    static constexpr Derived_T from_diagonal(const DiagonalArgs&... diagElements)
    {
        Derived_T retval{};

        [&]<std::size_t... idx>(std::index_sequence<idx...>) {
            ((retval.template get<idx, idx>() = diagElements), ...);
        }(std::make_index_sequence<sizeof...(DiagonalArgs)>{});

        return retval;
    }

    static inline constexpr Derived_T identity()
        requires(_n_row_ == _n_col_)
    {
        return Derived_T(MatrixType::identity());
    }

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
        requires(IsCompatibleJacobian<Derived_T, Derived_U>)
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
        requires(IsCompatibleJacobian<Derived_T, Derived_U>)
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
        requires(IsCompatibleJacobian<Derived_T, Derived_U>)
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
        requires(IsCompatibleJacobian<Derived_T, Derived_U>)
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
        requires(IsCompatibleJacobian<Derived_T, Derived_U>)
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
        requires(IsCompatibleJacobian<Derived_T, Derived_U>)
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
        requires(IsCompatibleJacobian<Derived_T, Derived_U> && !IsSameUnderlyingType<Derived_T, Derived_U>)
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
    math::ElementMatrix<_n_row_, _n_col_, Elements_T...> _elements; //!< The underlying Derived_T representing the jacobian.
};

template <typename IndependentState_T, typename DependentArray_T>
class JacobianBase
    : public JacobianBaseImpl<
          JacobianBase<IndependentState_T, DependentArray_T>,
          decltype(get_jacobian_partial_matrix<
                   std::conditional_t<std::is_void_v<DependentArray_T>, typename IndependentState_T::ArrayType::template partial_in<Time>, DependentArray_T>,
                   typename IndependentState_T::ArrayType>())> {

  public:
    static constexpr auto frame = IndependentState_T::frame; //!< The frame in which the jacobian is defined
    using JacobianTag           = void;                      //!< Tag type used by IsJacobianImpl concept detection.
    using StateType             = IndependentState_T; //!< The independent state type for which the Jacobian is defined.
    using IndependentArrayType  = typename IndependentState_T::ArrayType;
    using DependentArrayType =
        std::conditional_t<std::is_void_v<DependentArray_T>, typename IndependentArrayType::template partial_in<Time>, DependentArray_T>;
    using StateArrayType = IndependentArrayType; //!< Backward-compatible alias used by existing code.
    using MatrixType     = decltype(get_jacobian_partial_matrix<DependentArrayType, IndependentArrayType>());

    using Base = JacobianBaseImpl<JacobianBase<IndependentState_T, DependentArray_T>, MatrixType>;
    using Base::Base;
    using Base::operator=;

    static_assert(IndependentArrayType::n_row > 0 && IndependentArrayType::n_col == 1, "Independent array must be a non-empty column vector");
    static_assert(DependentArrayType::n_row > 0 && DependentArrayType::n_col == 1, "Dependent array must be a non-empty column vector");
};

template <typename IndependentState_T, typename DependentArray_T>
inline std::ostream& operator<<(std::ostream& os, const JacobianBase<IndependentState_T, DependentArray_T>& jacobian)
{
    os << jacobian.force_to_element_matrix();
    return os;
}

} // namespace astro
} // namespace astrea
