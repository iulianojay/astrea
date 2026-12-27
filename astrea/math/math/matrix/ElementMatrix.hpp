/**
 * @file ElementMatrix.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Header file for the ElementMatrix module
 * @date 2026-06-01
 *
 * @copyright Copyright (c) 2026 Jay Iuliano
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

#include <iostream>
#include <tuple>
#include <type_traits>
#include <utility>

#include <mp-units/framework/quantity_concepts.h>
#include <mp-units/math.h>

#include <units/units.hpp>

#include <math/matrix/element_matrix_concepts.hpp>
#include <math/operations.hpp>

namespace astrea {
namespace math {

/**
 * @brief A class representing a heterogeneous array of elements, which can be used to represent various state vectors in astrodynamics.
 *
 * @tparam _n_row_ The number of rows in the array.
 * @tparam _n_col_ The number of columns in the array.
 * @tparam Elements_T The types of the elements in the array.
 *
 * @note This is frame unaware and meant to be used as a base class for frame aware state vectors.
 */
template <std::size_t _n_row_, std::size_t _n_col_, typename... Elements_T>
struct ElementMatrix {

    using Self = ElementMatrix<_n_row_, _n_col_, Elements_T...>; //!< The base type of the ElementMatrix for introspection
    using TupleType = std::tuple<Elements_T...>;                 //!< The underlying tuple type of the ElementMatrix

    template <mp_units::Quantity Partial_T>
    using partial_in =
        ElementMatrix<_n_row_, _n_col_, decltype(Elements_T{} / Partial_T{})...>; //!< Type representing partial of array w.r.t input quantity

    template <mp_units::Quantity Partial_T>
    using partial_in_tuple =
        std::tuple<decltype(Elements_T{} / Partial_T{})...>; //!< Tuple type representing partial of array w.r.t input quantity

    static constexpr std::size_t n_row = _n_row_;               //!< The number of rows in the array
    static constexpr std::size_t n_col = _n_col_;               //!< The number of columns in the array
    static constexpr std::size_t size  = sizeof...(Elements_T); //!< The total number of elements in the array
    static constexpr std::pair<std::size_t, std::size_t> shape{ n_row, n_col }; //!< The shape of the array as a pair of (n_row, n_col)

    static constexpr bool _is_unit_aware = mp_units::Quantity<std::tuple_element_t<0, std::tuple<Elements_T...>>>; //!< Whether the array is a quantity array (all elements are quantities)

    static_assert(size == n_row * n_col, "The number of elements must equal n_row * n_col");

    TupleType elements; //!< The underlying tuple of elements in the array

    /**
     * @brief Default constructor for the ElementMatrix.
     */
    ElementMatrix()
        requires(size > 0)
    = default;

    /**
     * @brief Constructor for the ElementMatrix that takes individual elements as arguments.
     *
     * @param elements The individual elements to initialize the array with.
     */
    ElementMatrix(const Elements_T&... elements) :
        elements(elements...)
    {
    }

    /**
     * @brief Constructor for the ElementMatrix that takes individual elements as rvalue references.
     *
     * @param elements The individual elements to initialize the array with.
     */
    template <typename... Elements_U>
        requires(sizeof...(Elements_U) == sizeof...(Elements_T) && std::conjunction_v<std::is_convertible<Elements_U, Elements_T>...>)
    explicit ElementMatrix(Elements_U&&... elements) :
        elements(std::forward<Elements_U>(elements)...)
    {
    }

    /**
     * @brief Copy constructor for the ElementMatrix.
     *
     * @param other The ElementMatrix to copy from.
     */
    ElementMatrix(const ElementMatrix& other) = default;

    /**
     * @brief Move constructor for the ElementMatrix.
     *
     * @param other The ElementMatrix to move from.
     */
    ElementMatrix(ElementMatrix&& other) noexcept = default;

    /**
     * @brief Virtual destructor for the ElementMatrix.
     */
    ~ElementMatrix() = default;

    /**
     * @brief Copy assignment operator for the ElementMatrix.
     *
     * @param other The ElementMatrix to copy from.
     * @return A reference to the assigned ElementMatrix.
     */
    ElementMatrix& operator=(const ElementMatrix& other) = default;

    /**
     * @brief Move assignment operator for the ElementMatrix.
     *
     * @param other The ElementMatrix to move from.
     * @return A reference to the assigned ElementMatrix.
     */
    ElementMatrix& operator=(ElementMatrix&& other) noexcept = default;

    /**
     * @brief Copy constructor for compatible ElementMatrixs.
     *
     * @tparam elements_u The types of the elements in the other ElementMatrix.
     * @param other The ElementMatrix to copy from.
     */
    template <typename... elements_u>
        requires(IsCompatibleElementMatrix<Self, ElementMatrix<_n_row_, _n_col_, elements_u...>>)
    ElementMatrix(const ElementMatrix<_n_row_, _n_col_, elements_u...>& other) :
        elements(other.elements)
    {
    }

    /**
     * @brief Move constructor for compatible ElementMatrixs.
     *
     * @tparam elements_u The types of the elements in the other ElementMatrix.
     * @param other The ElementMatrix to move from.
     */
    template <typename... elements_u>
        requires(IsCompatibleElementMatrix<Self, ElementMatrix<_n_row_, _n_col_, elements_u...>>)
    ElementMatrix(ElementMatrix<_n_row_, _n_col_, elements_u...>&& other) noexcept :
        elements(std::move(other.elements))
    {
    }

    /**
     * @brief Copy assignment operator for compatible ElementMatrixs.
     *
     * @tparam elements_u The types of the elements in the other ElementMatrix.
     * @param other The ElementMatrix to copy from.
     * @return A reference to the assigned ElementMatrix.
     */
    template <typename... elements_u>
        requires(IsCompatibleElementMatrix<Self, ElementMatrix<_n_row_, _n_col_, elements_u...>>)
    ElementMatrix& operator=(const ElementMatrix<_n_row_, _n_col_, elements_u...>& other)
    {
        elements = other.elements;
        return *this;
    }

    /**
     * @brief Move assignment operator for compatible ElementMatrixs.
     *
     * @tparam elements_u The types of the elements in the other ElementMatrix.
     * @param other The ElementMatrix to move from.
     * @return A reference to the assigned ElementMatrix.
     */
    template <typename... elements_u>
        requires(IsCompatibleElementMatrix<Self, ElementMatrix<_n_row_, _n_col_, elements_u...>>)
    ElementMatrix& operator=(ElementMatrix<_n_row_, _n_col_, elements_u...>&& other) noexcept
    {
        elements = std::move(other.elements);
        return *this;
    }

    /**
     * @brief Access an element of the array by its flat index.
     *
     * @tparam idx The flat index of the element to access.
     * @return The element at the specified index.
     */
    template <std::size_t idx>
        requires(idx < size)
    inline constexpr auto& get()
    {
        return std::get<idx>(elements);
    }

    /**
     * @brief Access an element of the array by its flat index (const version).
     *
     * @tparam idx The flat index of the element to access.
     * @return The element at the specified index.
     */
    template <std::size_t idx>
    inline constexpr const auto& get() const
        requires(idx < size)
    {
        return std::get<idx>(elements);
    }

    /**
     * @brief Access an element of the array by its row and column indices.
     *
     * @tparam row The row index of the element to access.
     * @tparam col The column index of the element to access.
     * @return The element at the specified row and column.
     */
    template <std::size_t row, std::size_t col>
        requires(row < n_row && col < n_col)
    inline constexpr auto& get()
    {
        return std::get<row * n_col + col>(elements);
    }

    /**
     * @brief Access an element of the array by its row and column indices (const version).
     *
     * @tparam row The row index of the element to access.
     * @tparam col The column index of the element to access.
     * @return The element at the specified row and column.
     */
    template <std::size_t row, std::size_t col>
    inline constexpr const auto& get() const
        requires(row < n_row && col < n_col)
    {
        return std::get<row * n_col + col>(elements);
    }

    /**
     * @brief Get a specific row of the array as a new ElementMatrix.
     *
     * @tparam row The index of the row to retrieve.
     * @return An ElementMatrix representing the specified row.
     *
     * @note This returned value is NOT a reference to the original array, but a new ElementMatrix containing the elements of the specified row.
     */
    template <std::size_t row>
    inline constexpr auto get_row() const
        requires(row < n_row)
    {
        const auto& [... a] = elements;
        return [&]<std::size_t... colIdx>(std::index_sequence<colIdx...>) {
            return ElementMatrix<1, _n_col_, std::remove_cvref_t<decltype(a...[row * _n_col_ + colIdx])>...>{
                a...[row * _n_col_ + colIdx]...
            };
        }(std::make_index_sequence<_n_col_>{});
    }

    /**
     * @brief Get a specific column of the array as a new ElementMatrix.
     *
     * @tparam col The index of the column to retrieve.
     * @return An ElementMatrix representing the specified column.
     *
     * @note This returned value is NOT a reference to the original array, but a new ElementMatrix containing the elements of the specified column.
     */
    template <std::size_t col>
    inline constexpr auto get_col() const
        requires(col < n_col)
    {
        const auto& [... a] = elements;
        return [&]<std::size_t... rowIdx>(std::index_sequence<rowIdx...>) {
            return ElementMatrix<_n_row_, 1, std::remove_cvref_t<decltype(a...[rowIdx * _n_col_ + col])>...>{
                a...[rowIdx * _n_col_ + col]...
            };
        }(std::make_index_sequence<_n_row_>{});
    }

    /**
     * @brief Get a submatrix of the array as a new ElementMatrix.
     *
     * @tparam row0 The starting row index (inclusive) of the submatrix.
     * @tparam rowf The ending row index (exclusive) of the submatrix.
     * @tparam col0 The starting column index (inclusive) of the submatrix.
     * @tparam colf The ending column index (exclusive) of the submatrix.
     * @return An ElementMatrix representing the specified submatrix.
     *
     * @note This returned value is NOT a reference to the original array, but a new ElementMatrix containing the elements of the specified submatrix.
     */
    template <std::size_t row0, std::size_t rowf, std::size_t col0, std::size_t colf>
    inline constexpr auto get_submatrix() const
        requires(row0 <= rowf && rowf <= n_row && col0 <= colf && colf <= n_col)
    {
        // Return a zero-sized ElementMatrix if the specified submatrix has zero rows or columns
        // instead of erroring to allow for more general operations
        if constexpr (row0 == rowf || col0 == colf) { return ElementMatrix<rowf - row0, colf - col0>{}; }

        return [&]<std::size_t... idx>(std::index_sequence<idx...>) {
            return ElementMatrix<rowf - row0, colf - col0, std::remove_cvref_t<decltype(std::get<(row0 + idx / (colf - col0)) * _n_col_ + (col0 + idx % (colf - col0))>(elements))>...>{
                std::get<(row0 + idx / (colf - col0)) * _n_col_ + (col0 + idx % (colf - col0))>(elements)...
            };
        }(std::make_index_sequence<(rowf - row0) * (colf - col0)>{});
    }

    /**
     * @brief Addition between equivalent ElementMatrixs.
     *
     * @tparam elements_u The types of the elements in the other array.
     * @param other The other ElementMatrix to add.
     * @return A new ElementMatrix representing the sum of the two arrays.
     */
    template <typename... elements_u>
        requires(IsCompatibleElementMatrix<Self, ElementMatrix<_n_row_, _n_col_, elements_u...>>)
    inline constexpr ElementMatrix operator+(const ElementMatrix<_n_row_, _n_col_, elements_u...>& other) const
    {
        const auto& [... a] = elements;
        const auto& [... b] = other.elements;
        return ElementMatrix{ (a + b)... };
    }

    /**
     * @brief Addition assignment between equivalent ElementMatrixs.
     *
     * @tparam elements_u The types of the elements in the other array.
     * @param other The other ElementMatrix to add.
     * @return A reference to the modified ElementMatrix after addition.
     */
    template <typename... elements_u>
        requires(IsCompatibleElementMatrix<Self, ElementMatrix<_n_row_, _n_col_, elements_u...>>)
    inline constexpr ElementMatrix& operator+=(const ElementMatrix<_n_row_, _n_col_, elements_u...>& other)
    {
        return *this = *this + other;
    }

    /**
     * @brief Unary negation of the ElementMatrix.
     *
     * @return A new ElementMatrix with all elements negated.
     */
    inline constexpr ElementMatrix operator-() const
    {
        const auto& [... a] = elements;
        return ElementMatrix{ (-a)... };
    }

    /**
     * @brief Subtraction between equivalent ElementMatrixs.
     *
     * @tparam elements_u The types of the elements in the other array.
     * @param other The other ElementMatrix to subtract.
     * @return A new ElementMatrix representing the difference of the two arrays.
     */
    template <typename... elements_u>
        requires(IsCompatibleElementMatrix<Self, ElementMatrix<_n_row_, _n_col_, elements_u...>>)
    inline constexpr ElementMatrix operator-(const ElementMatrix<_n_row_, _n_col_, elements_u...>& other) const
    {
        const auto& [... a] = elements;
        const auto& [... b] = other.elements;
        return ElementMatrix{ (a - b)... };
    }

    /**
     * @brief Subtraction assignment between equivalent ElementMatrixs.
     *
     * @tparam elements_u The types of the elements in the other array.
     * @param other The other ElementMatrix to subtract.
     * @return A reference to the modified ElementMatrix after subtraction.
     */
    template <typename... elements_u>
        requires(IsCompatibleElementMatrix<Self, ElementMatrix<_n_row_, _n_col_, elements_u...>>)
    inline constexpr ElementMatrix& operator-=(const ElementMatrix<_n_row_, _n_col_, elements_u...>& other)
    {
        return *this = *this - other;
    }

    /**
     * @brief Equality comparison between equivalent ElementMatrixs.
     *
     * @tparam elements_u The types of the elements in the other array.
     * @param other The other ElementMatrix to compare.
     * @return True if all corresponding elements are equal, false otherwise.
     */
    template <typename... elements_u>
        requires(IsCompatibleElementMatrix<Self, ElementMatrix<_n_row_, _n_col_, elements_u...>>)
    inline constexpr bool operator==(const ElementMatrix<_n_row_, _n_col_, elements_u...>& other) const
    {
        const auto& [... a] = elements;
        const auto& [... b] = other.elements;
        return ((a == b) && ...);
    }

    /**
     * @brief Inequality comparison between equivalent ElementMatrixs.
     *
     * @tparam elements_u The types of the elements in the other array.
     * @param other The other ElementMatrix to compare.
     * @return True if any corresponding elements are not equal, false otherwise.
     */
    template <typename T>
        requires(IsScalarThatCanMultiply<T, Elements_T...>)
    inline constexpr auto operator*(const T& scalar) const
    {
        const auto& [... a] = elements;
        return ElementMatrix<_n_row_, _n_col_, std::remove_cvref_t<decltype(a * scalar)>...>{ (a * scalar)... };
    }

    /**
     * @brief Multiplication assignment by a scalar.
     *
     * @tparam T The type of the scalar.
     * @param scalar The scalar to multiply by.
     * @return A reference to the modified ElementMatrix after multiplication.
     */
    template <typename T>
        requires(IsScalarThatCanMultiply<T, Elements_T...> && (std::is_arithmetic_v<T> || std::is_same_v<T, Unitless>))
    inline constexpr ElementMatrix& operator*=(const T& scalar)
    {
        return *this = *this * scalar;
    }

    /**
     * @brief Division by a scalar.
     *
     * @tparam T The type of the scalar.
     * @param scalar The scalar to divide by.
     * @return A new ElementMatrix representing the result of the division.
     */
    template <typename T>
        requires(IsScalarThatCanDivide<T, Elements_T...>)
    inline constexpr auto operator/(const T& scalar) const
    {
        const auto& [... a] = elements;
        return ElementMatrix<_n_row_, _n_col_, std::remove_cvref_t<decltype(a / scalar)>...>{ (a / scalar)... };
    }

    /**
     * @brief Division assignment by a scalar.
     *
     * @tparam T The type of the scalar.
     * @param scalar The scalar to divide by.
     * @return A reference to the modified ElementMatrix after division.
     */
    template <typename T>
        requires(IsScalarThatCanDivide<T, Elements_T...> && (std::is_arithmetic_v<T> || std::is_same_v<T, Unitless>))
    inline constexpr ElementMatrix& operator/=(const T& scalar)
    {
        return *this = *this / scalar;
    }

    /**
     * @brief Matrix multiplication between compatible ElementMatrixs.
     *
     * @tparam n_row_u The number of rows in the other array.
     * @tparam n_col_u The number of columns in the other array.
     * @tparam elements_u The types of the elements in the other array.
     * @param other The other ElementMatrix to multiply with.
     * @return A new ElementMatrix representing the result of the matrix multiplication.
     */
    template <std::size_t n_row_u, std::size_t n_col_u, typename... elements_u>
        requires(_n_col_ == n_row_u)
    inline constexpr auto operator*(const ElementMatrix<n_row_u, n_col_u, elements_u...>& other) const
    {
        return [&]<std::size_t... resultIdx>(std::index_sequence<resultIdx...>) {
            using rows = std::index_sequence<(resultIdx / n_col_u)...>;
            using cols = std::index_sequence<(resultIdx % n_col_u)...>;

            return [&]<std::size_t... rowIdx, std::size_t... colIdx>(std::index_sequence<rowIdx...>, std::index_sequence<colIdx...>) {
                using ResultType =
                    ElementMatrix<_n_row_, n_col_u, std::remove_cvref_t<decltype(get_row<rowIdx>().dot(other.template get_col<colIdx>()))>...>;

                return ResultType{ (get_row<rowIdx>().dot(other.template get_col<colIdx>()))... };
            }(rows{}, cols{});
        }(std::make_index_sequence<_n_row_ * n_col_u>{});
    }

    /**
     * @brief Dot product between compatible ElementMatrixs.
     *
     * @tparam n_row_u The number of rows in the other array.
     * @tparam n_col_u The number of columns in the other array.
     * @tparam elements_u The types of the elements in the other array.
     * @param other The other ElementMatrix to compute the dot product with.
     * @return The result of the dot product.
     */
    template <std::size_t n_row_u, std::size_t n_col_u, typename... elements_u>
        requires(
            IsElementVector<_n_row_, _n_col_> &&                                            // row or column vector
            IsElementVector<n_row_u, n_col_u> &&                                            //
            (_n_row_ * _n_col_ == n_row_u * n_col_u) &&                                     // same size
            DotProductResultIsUniform<Self, ElementMatrix<n_row_u, n_col_u, elements_u...>> //
        )
    inline constexpr auto dot(const ElementMatrix<n_row_u, n_col_u, elements_u...>& other) const
    {
        const auto& [... a] = elements;
        const auto& [... b] = other.elements;
        return [&]<std::size_t... idx>(std::index_sequence<idx...>) {
            return ((a...[idx] * b...[idx]) + ...);
        }(std::make_index_sequence<size>{});
    }

    /**
     * @brief Transpose of the ElementMatrix.
     *
     * @return A new ElementMatrix representing the transpose of the original array.
     */
    inline constexpr auto transpose() const
    {
        if constexpr (size == 0) { return ElementMatrix<_n_col_, _n_row_>{}; }
        else if constexpr (_n_row_ == 1 && _n_col_ == 1) {
            return *this;
        }
        else {
            const auto& [... a] = elements;
            return [&]<std::size_t... resultIdx>(std::index_sequence<resultIdx...>) {
                using result_type =
                    ElementMatrix<_n_col_, _n_row_, std::remove_cvref_t<decltype(a...[resultIdx % _n_row_ * _n_col_ + resultIdx / _n_row_])>...>;
                return result_type{ a...[resultIdx % _n_row_ * _n_col_ + resultIdx / _n_row_]... };
            }(std::make_index_sequence<size>{});
        }
    }

    /**
     * @brief Determinant of the ElementMatrix.
     *
     * @return The determinant of the array.
     *
     * @note This function is only defined for square matrices (n_row == n_col).
     */
    inline constexpr auto determinant() const
        requires(_n_row_ == _n_col_)
    {
        if constexpr (_n_row_ == 1) { return std::get<0>(elements); }
        else if constexpr (_n_row_ == 2) {
            return std::get<0>(elements) * std::get<3>(elements) - std::get<1>(elements) * std::get<2>(elements);
        }
        else if constexpr (_n_row_ == 3) {
            return std::get<0>(elements) *
                       (std::get<4>(elements) * std::get<8>(elements) - std::get<5>(elements) * std::get<7>(elements)) -
                   std::get<1>(elements) *
                       (std::get<3>(elements) * std::get<8>(elements) - std::get<5>(elements) * std::get<6>(elements)) +
                   std::get<2>(elements) *
                       (std::get<3>(elements) * std::get<7>(elements) - std::get<4>(elements) * std::get<6>(elements));
        }
        else {
            return [&]<std::size_t... rowIdx>(std::index_sequence<rowIdx...>) {
                return ((std::get<rowIdx * _n_col_>(elements) * get_cofactor<rowIdx, 0>()) + ...);
            }(std::make_index_sequence<_n_row_>{});
        }
    }

    /**
     * @brief Trace of the ElementMatrix.
     *
     * @return The trace of the array (sum of diagonal elements).
     *
     * @note This function is only defined for square matrices (n_row == n_col).
     */
    inline constexpr auto trace() const
        requires(IsUniform<Self> && _n_row_ == _n_col_)
    {
        const auto& [... a] = elements;
        return [&]<std::size_t... diagIdx>(std::index_sequence<diagIdx...>) {
            return (a...[diagIdx * (_n_col_ + 1)] + ...);
        }(std::make_index_sequence<_n_row_>{});
    }

    /**
     * @brief Norm of the ElementMatrix (Euclidean norm).
     *
     * @return The Euclidean norm of the array.
     *
     * @note This function is only defined for uniform element arrays.
     */
    inline constexpr auto norm() const
        requires(IsUniform<Self>)
    {
        const auto& [... a] = elements;
        if constexpr (_is_unit_aware) { return mp_units::sqrt(((a * a) + ...)); }
        else {
            return std::sqrt(((a * a) + ...));
        }
    }

    /**
     * @brief Norm of the ElementMatrix raised to a power p.
     *
     * @tparam p The power to which the norm is raised.
     * @return The norm of the array raised to the power p.
     *
     * @note This function is only defined for uniform element arrays.
     */
    template <unsigned p>
    inline constexpr auto norm() const
        requires(IsUniform<Self>)
    {
        const auto& [... a] = elements;
        if constexpr (_is_unit_aware) { return mp_units::pow<1, p>((mp_units::pow<p>(a) + ...)); }
        else {
            return std::pow((std::pow(a, static_cast<double>(p)) + ...), 1.0 / static_cast<double>(p));
        }
    }

    /**
     * @brief Convert the ElementMatrix to a tuple.
     *
     * @return A tuple containing the elements of the array.
     */
    inline constexpr TupleType to_tuple() const { return elements; }

    /**
     * @brief Flatten the ElementMatrix to a 1D array.
     *
     * @return A new ElementMatrix representing the flattened version of the original array.
     */
    inline constexpr auto flatten() const
    {
        const auto& [... a] = elements;
        return ElementMatrix<1, size, decltype(a)...>{ a... };
    }

    /**
     * @brief Flatten the Derived_T to a 1D vector of doubles.
     *
     * @return A std::vector<double> representing the flattened version of the original array.
     */
    inline constexpr auto force_to_double_vector() const
    {
        const auto& [... a] = elements;
        if constexpr (_is_unit_aware) {
            return std::vector<double>{ static_cast<double>(a.numerical_value_in(a.unit))... };
        }
        else {
            return std::vector<double>{ static_cast<double>(a)... };
        }
    }

    /**
     * @brief Combine two ElementMatrix objects with the same number of columns into a new ElementMatrix with the rows of both arrays.
     *
     * @tparam _n_row_u_ The number of rows in the other array.
     * @tparam _n_col_u_ The number of columns in the other array.
     * @tparam Elements_T_U The types of the elements in the other array.
     * @param other The other ElementMatrix to combine with.
     * @return A new ElementMatrix representing the combined arrays.
     */
    template <std::size_t _n_row_u_, std::size_t _n_col_u_, typename... Elements_T_U>
        requires(_n_col_ == _n_col_u_)
    auto combine_rows(const ElementMatrix<_n_row_u_, _n_col_u_, Elements_T_U...>& other) const
    {
        const auto& [... a] = elements;
        const auto& [... b] = other.elements;
        return ElementMatrix<_n_row_ + _n_row_u_, _n_col_, std::remove_cvref_t<decltype(a)>..., std::remove_cvref_t<decltype(b)>...>{
            a..., b...
        };
    }

    /**
     * @brief Combine two ElementMatrix objects with the same number of rows into a new ElementMatrix with the columns of both arrays.
     *
     * @tparam _n_row_u_ The number of rows in the other array.
     * @tparam _n_col_u_ The number of columns in the other array.
     * @tparam Elements_T_U The types of the elements in the other array.
     * @param other The other ElementMatrix to combine with.
     * @return A new ElementMatrix representing the combined arrays.
     */
    template <std::size_t _n_row_u_, std::size_t _n_col_u_, typename... Elements_T_U>
        requires(_n_row_ == _n_row_u_)
    auto combine_columns(const ElementMatrix<_n_row_u_, _n_col_u_, Elements_T_U...>& other) const
    {
        return this->transpose().combine_rows(other.transpose()).transpose();
    }

    /**
     * @brief Swap two rows of the ElementMatrix.
     *
     * @tparam row1 The index of the first row to swap.
     * @tparam row2 The index of the second row to swap.
     * @return A new ElementMatrix with the specified rows swapped.
     */
    template <std::size_t row1, std::size_t row2>
        requires(row1 < _n_row_ && row2 < _n_row_)
    inline constexpr auto swap_rows() const
    {
        if constexpr (row1 == row2) { return *this; }
        else {
            const auto& [... a] = elements;
            return [&]<std::size_t... idx>(std::index_sequence<idx...>) {
                using result_type = ElementMatrix<
                    _n_row_,
                    _n_col_,
                    decltype(a...
                                 [idx / _n_col_ == row1 ? row2 * _n_col_ + idx % _n_col_ :
                                  idx / _n_col_ == row2 ? row1 * _n_col_ + idx % _n_col_ :
                                                          idx])...>;

                return result_type{ (a...
                                         [idx / _n_col_ == row1 ? row2 * _n_col_ + idx % _n_col_ :
                                          idx / _n_col_ == row2 ? row1 * _n_col_ + idx % _n_col_ :
                                                                  idx])... };
            }(std::make_index_sequence<size>{});
        }
    }

    /**
     * @brief Swap two columns of the ElementMatrix.
     *
     * @tparam col1 The index of the first column to swap.
     * @tparam col2 The index of the second column to swap.
     * @return A new ElementMatrix with the specified columns swapped.
     */
    template <std::size_t col1, std::size_t col2>
        requires(col1 < _n_col_ && col2 < _n_col_)
    inline constexpr auto swap_columns() const
    {
        if constexpr (col1 == col2) { return *this; }
        else {
            return this->transpose().template swap_rows<col1, col2>().transpose();
        }
    }

    /**
     * @brief Create an identity matrix of the same size as the current ElementMatrix.
     *
     * @return A new ElementMatrix representing the identity matrix.
     *
     * @note This function is only defined for square matrices (n_row == n_col).
     */
    static inline constexpr auto identity()
    {
        static_assert(_n_row_ == _n_col_, "Identity matrix is only defined for square matrices");
        return [&]<std::size_t... idx>(std::index_sequence<idx...>) {
            if constexpr (_is_unit_aware) {
                return ElementMatrix{
                    ((idx / _n_col_ == idx % _n_col_) ? 1.0 * std::tuple_element_t<idx, TupleType>::unit :
                                                        0.0 * std::tuple_element_t<idx, TupleType>::unit)...
                };
            }
            else {
                return ElementMatrix{ ((idx / _n_col_ == idx % _n_col_) ? 1.0 : 0.0)... };
            }
        }(std::make_index_sequence<size>{});
    }

    /**
     * @brief Get the minor matrix by removing the specified row and column.
     *
     * @tparam row The index of the row to remove.
     * @tparam col The index of the column to remove.
     * @return A new ElementMatrix representing the minor matrix.
     */
    template <std::size_t row, std::size_t col>
    inline constexpr auto get_minor_matrix() const
    {
        return this->template get_submatrix<0, row, 0, col>()
            .combine_rows(this->template get_submatrix<row + 1, _n_row_, 0, col>())
            .combine_columns(this->template get_submatrix<0, row, col + 1, _n_col_>().combine_rows(
                this->template get_submatrix<row + 1, _n_row_, col + 1, _n_col_>()
            ));
    }

    template <std::size_t row, std::size_t col>
    inline constexpr auto get_cofactor() const
    {
        return ((row + col) % 2 == 0 ? 1 : -1) * this->template get_minor_matrix<row, col>().determinant();
    }

    /**
     * @brief Get the cofactor matrix of the ElementMatrix.
     *
     * @return A new ElementMatrix representing the cofactor matrix.
     *
     * @note This function is only defined for square matrices (n_row == n_col).
     */
    inline constexpr auto get_cofactors_matrix() const
        requires(_n_row_ == _n_col_)
    {
        return [&]<std::size_t... idx>(std::index_sequence<idx...>) {
            using ResultType =
                ElementMatrix<_n_row_, _n_col_, std::remove_cvref_t<decltype(this->template get_cofactor<idx / _n_col_, idx % _n_col_>())>...>;

            ResultType retval;
            ((retval.template get<idx>() = this->template get_cofactor<idx / _n_col_, idx % _n_col_>()), ...);
            return retval;
        }(std::make_index_sequence<size>{});
    }

    /**
     * @brief Get the adjugate matrix of the ElementMatrix.
     *
     * @return A new ElementMatrix representing the adjugate matrix.
     *
     * @note This function is only defined for square matrices (n_row == n_col).
     */
    inline constexpr auto adjugate() const
        requires(_n_row_ == _n_col_)
    {
        return this->get_cofactors_matrix().transpose();
    }

    /**
     * @brief Get the inverse of the ElementMatrix through the adjugate and determinant.
     *
     * @return A new ElementMatrix representing the inverse of the original array.
     *
     * @note This function is only defined for square matrices (n_row == n_col) and will throw an exception if the matrix is singular (determinant is zero).
     */
    inline constexpr auto inverse() const
        requires(_n_row_ == _n_col_)
    {
        // TODO: We need some way to check invertibility
        const auto det = determinant();
        return (1.0 / det) * adjugate();
    }

    // inline constexpr bool is_invertible() const
    //     requires(_n_row_ == _n_col_)
    // {
    //     auto mat = force_to_uniform_double_matrix();
    //     return [&]<std::size_t... iRow>(std::index_sequence<iRow...>) {
    //         const auto [row, col] = mat.find_max();
    //         mat                   = mat.template swap_rows<iRow, row>().template swap_columns<iRow, col>();
    //         mat /= mat.get<iRow, iRow>();
    //     }(std::make_index_sequence<size>{});
    // }

    /**
     * @brief Find the maximum element in the ElementMatrix.
     *
     * @return The maximum element in the array.
     */
    inline auto max() const
        requires(IsUniform<Self>)
    {
        const auto& [... a] = elements;
        auto maxValue       = std::get<0>(elements);
        [&]<std::size_t... idx>(std::index_sequence<idx...>) {
            ((a...[idx] > maxValue ? maxValue = a...[idx] : maxValue), ...);
        }(std::make_index_sequence<size>{});
        return maxValue;
    }

    /**
     * @brief Find the index of the maximum element in the ElementMatrix.
     *
     * @return A pair representing the row and column indices of the maximum element.
     */
    inline std::pair<std::size_t, std::size_t> find_max() const
        requires(IsUniform<Self>)
    {
        std::size_t maxIdx = 0;
        auto maxValue      = std::get<0>(elements);
        [&]<std::size_t... idx>(std::index_sequence<idx...>) {
            ((std::get<idx>(elements) > maxValue ? (maxValue = std::get<idx>(elements), maxIdx = idx) : maxIdx), ...);
        }(std::make_index_sequence<size>{});
        return { maxIdx / _n_col_, maxIdx % _n_col_ };
    }

  private:
    // const auto force_to_uniform_double_matrix() const
    // {
    //     const auto& [... a] = elements;
    //     return [&]<std::size_t... idx>(std::index_sequence<idx...>) {
    //         return ElementMatrix<_n_row_, _n_col_, double...>
    //         {
    //             if constexpr (_is_unit_aware) { static_cast<double>(a...[idx].numerical_value_in(a...[idx].unit)) }
    //             else {
    //                 static_cast<double>(a...[idx]);
    //             }
    //             ...
    //         };
    //     }(std::make_index_sequence<size>{});
    // }

    // static inline constexpr ElementMatrix recompose_from_uniform_double_matrix(const ElementMatrix<_n_row_, _n_col_, double...>& mat)
    // {
    //     const auto& [... a] = mat.elements;
    //     auto& [... b]       = elements;
    //     return [&]<std::size_t... idx>(std::index_sequence<idx...>) {
    //         return ElementMatrix<_n_row_, _n_col_, std::remove_cvref_t<decltype(a...[idx])>...>
    //         {
    //             if constexpr (_is_unit_aware) {
    //                 b...[idx].unit* static_cast<decltype(b...[idx].rep)>(a...[idx].numerical_value_in(b...[idx].unit));
    //             }
    //             else {
    //                 static_cast<decltype(b...[idx])>(a...[idx]);
    //             }
    //             ...
    //         };
    //     }(std::make_index_sequence<size>{});
    // }

    /**
     * @brief Friend function to output the ElementMatrix to an output stream.
     *
     * @param os The output stream to write to.
     * @param mat The ElementMatrix to output.
     * @return A reference to the output stream after writing the ElementMatrix.
     */
    friend std::ostream& operator<<(std::ostream& os, ElementMatrix const& mat)
    {
        std::array<std::string, size> cells;

        auto render = [](const auto& value) {
            std::ostringstream ss;
            ss << value;
            return ss.str();
        };
        auto const& [... a] = mat.elements;

        // Get the max width of the cells to align them properly
        // Shamelessly copied from stack overflow
        auto display_width = [](std::string_view s) {
            std::size_t width = 0;
            for (std::size_t i = 0; i < s.size();) {
                unsigned char c = static_cast<unsigned char>(s[i]);

                if (c < 0x80) { // ASCII
                    ++width;
                    ++i;
                }
                else if (c == 0xC2 && i + 1 < s.size() && static_cast<unsigned char>(s[i + 1]) == 0xB2) {
                    ++width; // ²
                    i += 2;
                }
                else if (c == 0xC2 && i + 1 < s.size() && static_cast<unsigned char>(s[i + 1]) == 0xB3) {
                    ++width; // ³
                    i += 2;
                }
                else {
                    // Skip the remaining bytes of a UTF-8 sequence.
                    if ((c & 0xE0) == 0xC0)
                        i += 2;
                    else if ((c & 0xF0) == 0xE0)
                        i += 3;
                    else if ((c & 0xF8) == 0xF0)
                        i += 4;
                    else
                        ++i; // Invalid UTF-8 byte
                    ++width;
                }
            }

            return width;
        };

        std::size_t idx = 0;
        ((cells[idx++] = render(a)), ...);

        std::size_t width = 0;
        for (const auto& cell : cells) {
            width = std::max(width, display_width(cell));
        }

        os << "|";
        for (std::size_t row = 0; row < cells.size(); ++row) {
            os << cells[row];

            // Pad to the same visible width.
            for (std::size_t pad = display_width(cells[row]); pad < width; ++pad) {
                os << ' ';
            }
            if ((row + 1) % n_col == 0) { os << "|" << (row + 1 < cells.size() ? "\n|" : ""); }
            else {
                os << ", ";
            }
        }
        return os;
    }
};

/**
 * @brief Scalar multiplication between a scalar and an ElementMatrix.
 *
 * @tparam T The type of the scalar.
 * @tparam _n_row_ The number of rows in the ElementMatrix.
 * @tparam _n_col_ The number of columns in the ElementMatrix.
 * @tparam Elements_T The types of the elements in the ElementMatrix.
 * @param scalar The scalar to multiply with.
 * @param arr The ElementMatrix to multiply.
 * @return A new ElementMatrix representing the result of the multiplication.
 */
template <typename T, std::size_t _n_row_, std::size_t _n_col_, typename... Elements_T>
    requires(IsScalarThatCanMultiply<T, Elements_T...>)
inline constexpr auto operator*(const T& scalar, const astrea::math::ElementMatrix<_n_row_, _n_col_, Elements_T...>& arr)
{
    return arr * scalar;
}

/**
 * @brief Type representing a column vector of elements.
 *
 * @tparam size The number of elements in the array.
 * @tparam Elements_T The types of the elements in the array.
 */
template <std::size_t size, typename... Elements_T>
using ElementArray = ElementMatrix<size, 1, Elements_T...>; //!< Type representing a column vector of elements


template <std::size_t size, typename Element_T, typename Seq = std::make_index_sequence<size>>
struct uniform_element_array_impl;

template <std::size_t size, typename Element_T, std::size_t... I>
struct uniform_element_array_impl<size, Element_T, std::index_sequence<I...>> {
    using type = ElementMatrix<size, 1, std::conditional_t<true, Element_T, std::integral_constant<std::size_t, I>>...>;
};

/**
 * @brief Type representing a column vector of uniform elements.
 *
 * @tparam size The number of elements in the array.
 * @tparam Element_T The type of the elements in the array.
 */
template <std::size_t size, typename Element_T>
using UniformElementArray =
    typename uniform_element_array_impl<size, Element_T>::type; //!< Type representing a column vector of uniform elements


template <std::size_t n_row, std::size_t n_col, typename Element_T, typename Seq = std::make_index_sequence<n_row * n_col>>
struct uniform_element_matrix_impl;

template <std::size_t n_row, std::size_t n_col, typename Element_T, std::size_t... I>
struct uniform_element_matrix_impl<n_row, n_col, Element_T, std::index_sequence<I...>> {
    using type = ElementMatrix<n_row, n_col, std::conditional_t<true, Element_T, std::integral_constant<std::size_t, I>>...>;
};

/**
 * @brief Type representing a matrix of uniform elements.
 *
 * @tparam n_row The number of rows in the matrix.
 * @tparam n_col The number of columns in the matrix.
 * @tparam Element_T The type of the elements in the matrix.
 */
template <std::size_t n_row, std::size_t n_col, typename Element_T>
using UniformElementMatrix =
    typename uniform_element_matrix_impl<n_row, n_col, Element_T>::type; //!< Type representing a matrix of uniform elements

} // namespace math
} // namespace astrea

namespace std {

/**
 * @brief Specialization of std::tuple_size for ElementMatrix.
 *
 * @tparam _n_row_ The number of rows in the ElementMatrix.
 * @tparam _n_col_ The number of columns in the ElementMatrix.
 * @tparam Elements_T The types of the elements in the ElementMatrix.
 */
template <std::size_t _n_row_, std::size_t _n_col_, typename... Elements_T>
struct tuple_size<astrea::math::ElementMatrix<_n_row_, _n_col_, Elements_T...>>
    : std::integral_constant<std::size_t, sizeof...(Elements_T)> {};

/**
 * @brief Specialization of std::tuple_element for ElementMatrix.
 *
 * @tparam I The index of the element to access.
 * @tparam _n_row_ The number of rows in the ElementMatrix.
 * @tparam _n_col_ The number of columns in the ElementMatrix.
 * @tparam Elements_T The types of the elements in the ElementMatrix.
 */
template <std::size_t I, std::size_t _n_row_, std::size_t _n_col_, typename... Elements_T>
struct tuple_element<I, astrea::math::ElementMatrix<_n_row_, _n_col_, Elements_T...>>
    : std::tuple_element<I, std::tuple<Elements_T...>> {};

} // namespace std