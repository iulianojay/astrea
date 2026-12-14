

# File element\_matrix\_concepts.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**framework**](dir_ea9aed3cba2b3a23cdf23ac27b695596.md) **>** [**element\_matrix\_concepts.hpp**](element__matrix__concepts_8hpp.md)

[Go to the documentation of this file](element__matrix__concepts_8hpp.md)


```C++

#pragma once

#include <tuple>
#include <type_traits>

namespace astrea {
namespace astro {

template <std::size_t n_row, std::size_t n_col, typename... elements>
struct ElementMatrix;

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

template <typename T1, typename T2>
concept IsSameElementMatrix =
    ElementMatrixElementTypes<T1>::is_element_matrix && ElementMatrixElementTypes<T2>::is_element_matrix &&
    std::is_same_v<typename ElementMatrixElementTypes<T1>::type, typename ElementMatrixElementTypes<T2>::type>;

template <typename T1, typename T2>
struct IsCompatibleElementMatrixImpl : std::false_type {};

template <std::size_t n_row, std::size_t n_col, std::size_t n_row_u, std::size_t n_col_u, typename... elements, typename... elements_u>
    requires(sizeof...(elements) == sizeof...(elements_u) || n_col == n_row_u)
struct IsCompatibleElementMatrixImpl<ElementMatrix<n_row, n_col, elements...>, ElementMatrix<n_row_u, n_col_u, elements_u...>>
    : std::bool_constant<(std::is_convertible_v<elements, elements_u> && ...)> {};

template <typename T1, typename T2>
concept IsCompatibleElementMatrix = IsCompatibleElementMatrixImpl<T1, T2>::value;

template <typename T>
struct IsElementMatrixT : std::false_type {};

template <std::size_t R, std::size_t C, typename... Es>
struct IsElementMatrixT<ElementMatrix<R, C, Es...>> : std::true_type {};

template <typename T>
concept NotElementMatrix = !IsElementMatrixT<T>::value;

template <typename T, typename... elements>
concept IsScalarThatCanMultiply =
    NotElementMatrix<T> &&
    (std::is_arithmetic_v<T> || ((requires { elements{} * T{}; } || requires { T{} * elements{}; }) && ...));

template <typename T, typename... elements>
concept IsScalarThatCanDivide =
    NotElementMatrix<T> &&
    (std::is_arithmetic_v<T> || ((requires { elements{} / T{}; } || requires { T{} / elements{}; }) && ...));

template <typename first, typename... rest>
concept IsUniform = std::is_same_v<std::tuple<first, rest...>, std::tuple<rest..., first>>;

template <std::size_t n_row, std::size_t n_col>
concept IsElementVector = (n_row == 1 || n_col == 1);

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

template <class T, class U>
concept DotProductResultIsUniform = (T::size > 0) && uniform_dot_products_impl<T, U>(std::make_index_sequence<T::size>{});

} // namespace astro
} // namespace astrea
```


