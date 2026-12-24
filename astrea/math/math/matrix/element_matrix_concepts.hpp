/**
 * @file element_matrix_concepts.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Header file for the ElementMatrix concepts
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

#include <tuple>
#include <type_traits>

namespace astrea {
namespace math {

/**
 * @brief Forward declaration of the ElementMatrix class template.
 */
template <std::size_t n_row, std::size_t n_col, typename... elements>
struct ElementMatrix;

/**
 * @brief Helper trait that exposes the ordered element type list for ElementMatrix types.
 *
 * For non-ElementMatrix types, is_element_matrix is false.
 */
template <typename T>
struct ElementMatrixElementTypes {
    static constexpr bool is_element_matrix = false;
    using type                              = void;
};

template <std::size_t n_row, std::size_t n_col, typename... elements>
struct ElementMatrixElementTypes<ElementMatrix<n_row, n_col, elements...>> {
    static constexpr bool is_element_matrix = true;
    using type                              = std::tuple<elements...>;
};

/**
 * @brief Concept to check if two ElementMatrix types have the same element types in order.
 */
template <typename T1, typename T2>
concept IsSameElementMatrix =
    ElementMatrixElementTypes<T1>::is_element_matrix && ElementMatrixElementTypes<T2>::is_element_matrix &&
    std::is_same_v<typename ElementMatrixElementTypes<T1>::type, typename ElementMatrixElementTypes<T2>::type>;

/**
 * @brief Helper struct to determine if two ElementMatrices are compatible for operations.
 *
 * @tparam T1 The first ElementMatrix type.
 * @tparam T2 The second ElementMatrix type.
 */
template <typename T1, typename T2>
struct IsCompatibleElementMatrixImpl : std::false_type {};

/**
 * @brief Specialization of IsCompatibleElementMatrixImpl for two ElementMatrix types.
 *
 * @tparam n_row The number of rows in the first ElementMatrix.
 * @tparam n_col The number of columns in the first ElementMatrix.
 * @tparam n_row_u The number of rows in the second ElementMatrix.
 * @tparam n_col_u The number of columns in the second ElementMatrix.
 * @tparam elements The types of the elements in the first ElementMatrix.
 * @tparam elements_u The types of the elements in the second ElementMatrix.
 */
template <std::size_t n_row, std::size_t n_col, std::size_t n_row_u, std::size_t n_col_u, typename... elements, typename... elements_u>
    requires(sizeof...(elements) == sizeof...(elements_u) || n_col == n_row_u)
struct IsCompatibleElementMatrixImpl<ElementMatrix<n_row, n_col, elements...>, ElementMatrix<n_row_u, n_col_u, elements_u...>>
    : std::bool_constant<(std::is_convertible_v<elements, elements_u> && ...)> {};

/**
 * @brief Concept to check if two ElementMatrices are compatible for operations.
 *
 * @tparam T1 The first ElementMatrix type.
 * @tparam T2 The second ElementMatrix type.
 */
template <typename T1, typename T2>
concept IsCompatibleElementMatrix = IsCompatibleElementMatrixImpl<T1, T2>::value;

/**
 * @brief Helper struct to check if a type is an ElementMatrix.
 *
 * @tparam T The type to check.
 */
template <typename T>
struct IsElementMatrixT : std::false_type {};

/**
 * @brief Specialization of IsElementMatrixT for ElementMatrix types.
 *
 * @tparam R The number of rows in the ElementMatrix.
 * @tparam C The number of columns in the ElementMatrix.
 * @tparam Es The types of the elements in the ElementMatrix.
 */
template <std::size_t R, std::size_t C, typename... Es>
struct IsElementMatrixT<ElementMatrix<R, C, Es...>> : std::true_type {};

/**
 * @brief Concept to check if a type is not an ElementMatrix.
 *
 * @tparam T The type to check.
 */
template <typename T>
concept NotElementMatrix = !IsElementMatrixT<T>::value;

/**
 * @brief Concept to check if a scalar can multiply with the elements of an ElementMatrix.
 *
 * @tparam T The type of the scalar.
 * @tparam elements The types of the elements in the ElementMatrix.
 */
template <typename T, typename... elements>
concept IsScalarThatCanMultiply =
    NotElementMatrix<T> &&
    (std::is_arithmetic_v<T> || ((requires { elements{} * T{}; } || requires { T{} * elements{}; }) && ...));

/**
 * @brief Concept to check if a scalar can divide the elements of an ElementMatrix.
 *
 * @tparam T The type of the scalar.
 * @tparam elements The types of the elements in the ElementMatrix.
 */
template <typename T, typename... elements>
concept IsScalarThatCanDivide =
    NotElementMatrix<T> &&
    (std::is_arithmetic_v<T> || ((requires { elements{} / T{}; } || requires { T{} / elements{}; }) && ...));

/**
 * @brief Concept to check if all types in a parameter pack are the same.
 *
 * @tparam first The first type in the parameter pack.
 * @tparam rest The remaining types in the parameter pack.
 */
template <typename first, typename... rest>
consteval bool is_uniform_tuple(std::tuple<first, rest...>)
{
    if constexpr (sizeof...(rest) == 0) { return true; }
    else {
        return (std::is_same_v<first, rest> && ...);
    }
}

template <typename T>
concept IsUniform = is_uniform_tuple(typename T::TupleType{});

/**
 * @brief Concept to check if an ElementMatrix is a vector (either a row or column vector).
 *
 * @tparam n_row The number of rows in the ElementMatrix.
 * @tparam n_col The number of columns in the ElementMatrix.
 */
template <std::size_t n_row, std::size_t n_col>
concept IsElementVector = (n_row == 1 || n_col == 1);

/**
 * @brief Helper function to check if the dot products of two ElementMatrix types are uniform.
 *
 * @tparam T The first ElementMatrix type.
 * @tparam U The second ElementMatrix type.
 * @tparam idx The indices of the elements in the ElementMatrix types.
 * @return true if the dot products are uniform, false otherwise.
 */
template <class T, class U, std::size_t... idx>
consteval bool uniform_dot_products_impl(std::index_sequence<idx...>)
{
    using FirstProduct =
        std::remove_cvref_t<decltype(std::declval<const T&>().template get<0>() * std::declval<const U&>().template get<0>())>;

    return (
        std::same_as<
            FirstProduct,
            std::remove_cvref_t<decltype(std::declval<const T&>().template get<idx>() * std::declval<const U&>().template get<idx>())>> &&
        ...
    );
}

/**
 * @brief Concept to check if the dot products of two ElementMatrix types are uniform.
 *
 * @tparam T The first ElementMatrix type.
 * @tparam U The second ElementMatrix type.
 */
template <class T, class U>
concept DotProductResultIsUniform = (T::size > 0) && uniform_dot_products_impl<T, U>(std::make_index_sequence<T::size>{});

} // namespace math
} // namespace astrea