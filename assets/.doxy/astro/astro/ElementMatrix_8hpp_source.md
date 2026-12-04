

# File ElementMatrix.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**framework**](dir_ea9aed3cba2b3a23cdf23ac27b695596.md) **>** [**ElementMatrix.hpp**](ElementMatrix_8hpp.md)

[Go to the documentation of this file](ElementMatrix_8hpp.md)


```C++

#pragma once

#include <tuple>
#include <type_traits>
#include <utility>

#include <mp-units/framework/quantity_concepts.h>
#include <mp-units/math.h>

#include <astro/state/framework/element_matrix_concepts.hpp>

namespace astrea {
namespace astro {

template <std::size_t _n_row_, std::size_t _n_col_, typename... Elements_T>
struct ElementMatrix {

    using Self = ElementMatrix<_n_row_, _n_col_, Elements_T...>; 
    using TupleType = std::tuple<Elements_T...>;                 

    template <mp_units::Quantity Partial_T>
    using partial_in =
        ElementMatrix<_n_row_, _n_col_, decltype(Elements_T{} / Partial_T{})...>; 

    static constexpr std::size_t n_row = _n_row_;               
    static constexpr std::size_t n_col = _n_col_;               
    static constexpr std::size_t size  = sizeof...(Elements_T); 
    static constexpr std::pair<std::size_t, std::size_t> shape{ n_row, n_col }; 

    static constexpr bool _is_quantity_array = mp_units::Quantity<std::tuple_element_t<0, std::tuple<Elements_T...>>>; 

    static_assert(size == n_row * n_col, "The number of elements must equal n_row * n_col");

    std::tuple<Elements_T...> elements; 

    ElementMatrix() = default;

    ElementMatrix(const Elements_T&... elements) :
        elements(elements...)
    {
    }

    ElementMatrix(const ElementMatrix& other) = default;

    ElementMatrix(ElementMatrix&& other) noexcept = default;

    ~ElementMatrix() = default;

    ElementMatrix& operator=(const ElementMatrix& other) = default;

    ElementMatrix& operator=(ElementMatrix&& other) noexcept = default;

    template <typename... elements_u>
        requires(IsCompatibleElementMatrix<Self, ElementMatrix<_n_row_, _n_col_, elements_u...>>)
    ElementMatrix(const ElementMatrix<_n_row_, _n_col_, elements_u...>& other) :
        elements(other.elements)
    {
    }

    template <typename... elements_u>
        requires(IsCompatibleElementMatrix<Self, ElementMatrix<_n_row_, _n_col_, elements_u...>>)
    ElementMatrix(ElementMatrix<_n_row_, _n_col_, elements_u...>&& other) noexcept :
        elements(std::move(other.elements))
    {
    }

    template <typename... elements_u>
        requires(IsCompatibleElementMatrix<Self, ElementMatrix<_n_row_, _n_col_, elements_u...>>)
    ElementMatrix& operator=(const ElementMatrix<_n_row_, _n_col_, elements_u...>& other)
    {
        elements = other.elements;
        return *this;
    }

    template <typename... elements_u>
        requires(IsCompatibleElementMatrix<Self, ElementMatrix<_n_row_, _n_col_, elements_u...>>)
    ElementMatrix& operator=(ElementMatrix<_n_row_, _n_col_, elements_u...>&& other) noexcept
    {
        elements = std::move(other.elements);
        return *this;
    }

    template <std::size_t idx>
    inline constexpr auto& get()
    {
        return std::get<idx>(elements);
    }

    template <std::size_t idx>
    inline constexpr auto& get() const
    {
        return std::get<idx>(elements);
    }

    template <std::size_t row, std::size_t col>
    inline constexpr auto& get()
    {
        static_assert(row < n_row, "Row index out of bounds");
        static_assert(col < n_col, "Column index out of bounds");
        return std::get<row * n_col + col>(elements);
    }

    template <std::size_t row, std::size_t col>
    inline constexpr auto& get() const
    {
        static_assert(row < n_row, "Row index out of bounds");
        static_assert(col < n_col, "Column index out of bounds");
        return std::get<row * n_col + col>(elements);
    }

    template <std::size_t row>
    inline constexpr auto get_row() const
    {
        static_assert(row < n_row, "Row index out of bounds");

        const auto& [... a] = elements;
        return [&]<std::size_t... colIdx>(std::index_sequence<colIdx...>) {
            return ElementMatrix<1, _n_col_, decltype(a...[row * _n_col_ + colIdx])...>{ a...[row * _n_col_ + colIdx]... };
        }(std::make_index_sequence<_n_col_>{});
    }

    template <std::size_t col>
    inline constexpr auto get_col() const
    {
        static_assert(col < n_col, "Column index out of bounds");

        const auto& [... a] = elements;
        return [&]<std::size_t... rowIdx>(std::index_sequence<rowIdx...>) {
            return ElementMatrix<_n_row_, 1, decltype(a...[rowIdx * _n_col_ + col])...>{ a...[rowIdx * _n_col_ + col]... };
        }(std::make_index_sequence<_n_row_>{});
    }

    template <std::size_t row0, std::size_t rowf, std::size_t col0, std::size_t colf>
    inline constexpr auto get_submatrix() const
    {
        static_assert(row0 < rowf && rowf <= n_row, "Row indices out of bounds");
        static_assert(col0 < colf && colf <= n_col, "Column indices out of bounds");

        return [&]<std::size_t... idx>(std::index_sequence<idx...>) {
            return ElementMatrix<rowf - row0, colf - col0, decltype(std::get<(row0 + idx / (colf - col0)) * _n_col_ + (col0 + idx % (colf - col0))>(elements))...>{
                std::get<(row0 + idx / (colf - col0)) * _n_col_ + (col0 + idx % (colf - col0))>(elements)...
            };
        }(std::make_index_sequence<(rowf - row0) * (colf - col0)>{});
    }

    template <typename... elements_u>
        requires(IsCompatibleElementMatrix<Self, ElementMatrix<_n_row_, _n_col_, elements_u...>>)
    inline constexpr ElementMatrix operator+(const ElementMatrix<_n_row_, _n_col_, elements_u...>& other) const
    {
        const auto& [... a] = elements;
        const auto& [... b] = other.elements;
        return ElementMatrix{ (a + b)... };
    }

    template <typename... elements_u>
        requires(IsCompatibleElementMatrix<Self, ElementMatrix<_n_row_, _n_col_, elements_u...>>)
    inline constexpr ElementMatrix& operator+=(const ElementMatrix<_n_row_, _n_col_, elements_u...>& other)
    {
        return *this = *this + other;
    }

    inline constexpr ElementMatrix operator-() const
    {
        const auto& [... a] = elements;
        return ElementMatrix{ (-a)... };
    }

    template <typename... elements_u>
        requires(IsCompatibleElementMatrix<Self, ElementMatrix<_n_row_, _n_col_, elements_u...>>)
    inline constexpr ElementMatrix operator-(const ElementMatrix<_n_row_, _n_col_, elements_u...>& other) const
    {
        const auto& [... a] = elements;
        const auto& [... b] = other.elements;
        return ElementMatrix{ (a - b)... };
    }

    template <typename... elements_u>
        requires(IsCompatibleElementMatrix<Self, ElementMatrix<_n_row_, _n_col_, elements_u...>>)
    inline constexpr ElementMatrix& operator-=(const ElementMatrix<_n_row_, _n_col_, elements_u...>& other)
    {
        return *this = *this - other;
    }

    template <typename... elements_u>
        requires(IsCompatibleElementMatrix<Self, ElementMatrix<_n_row_, _n_col_, elements_u...>>)
    inline constexpr bool operator==(const ElementMatrix<_n_row_, _n_col_, elements_u...>& other) const
    {
        const auto& [... a] = elements;
        const auto& [... b] = other.elements;
        return ((a == b) && ...);
    }

    template <typename T>
        requires(IsScalarThatCanMultiply<T, Elements_T...>)
    inline constexpr auto operator*(const T& scalar) const
    {
        const auto& [... a] = elements;
        return ElementMatrix<_n_row_, _n_col_, decltype(a * scalar)...>{ (a * scalar)... };
    }

    template <typename T>
        requires(IsScalarThatCanMultiply<T, Elements_T...> && (std::is_arithmetic_v<T> || std::is_same_v<T, Unitless>))
    inline constexpr ElementMatrix& operator*=(const T& scalar)
    {
        return *this = *this * scalar;
    }

    template <typename T>
        requires(IsScalarThatCanDivide<T, Elements_T...>)
    inline constexpr auto operator/(const T& scalar) const
    {
        const auto& [... a] = elements;
        return ElementMatrix<_n_row_, _n_col_, decltype(a / scalar)...>{ (a / scalar)... };
    }

    template <typename T>
        requires(IsScalarThatCanDivide<T, Elements_T...> && (std::is_arithmetic_v<T> || std::is_same_v<T, Unitless>))
    inline constexpr ElementMatrix& operator/=(const T& scalar)
    {
        return *this = *this / scalar;
    }

    template <std::size_t n_row_u, std::size_t n_col_u, typename... elements_u>
        requires(_n_col_ == n_row_u)
    inline constexpr auto operator*(const ElementMatrix<n_row_u, n_col_u, elements_u...>& other) const
    {
        const auto& [... a] = elements;
        const auto& [... b] = other.elements;

        // Compute one result element at flat index (= row * n_col_u + col)
        // by summing over the k inner-dimension index.
        auto dot = [&]<std::size_t flatIdx>(std::integral_constant<std::size_t, flatIdx>) {
            return [&]<std::size_t... innerDimIdx>(std::index_sequence<innerDimIdx...>) {
                return ((a...[flatIdx / n_col_u * _n_col_ + innerDimIdx] * b...[innerDimIdx * n_col_u + flatIdx % n_col_u]) + ...);
            }(std::make_index_sequence<_n_col_>{});
        };

        return [&]<std::size_t... resultIdx>(std::index_sequence<resultIdx...>) {
            using result_type =
                ElementMatrix<_n_row_, n_col_u, decltype(dot(std::integral_constant<std::size_t, resultIdx>{}))...>;
            return result_type{ dot(std::integral_constant<std::size_t, resultIdx>{})... };
        }(std::make_index_sequence<_n_row_ * n_col_u>{});
    }

    template <std::size_t n_row_u, std::size_t n_col_u, typename... elements_u>
        requires(
            IsElementVector<_n_row_, _n_col_> &&                      // row or column vector
            IsElementVector<n_row_u, n_col_u> &&                      //
            (_n_row_ * _n_col_ == n_row_u * n_col_u) &&               // same size
            IsUniform<Self> &&                                        // uniform element types
            IsUniform<ElementMatrix<n_row_u, n_col_u, elements_u...>> //
        )
    inline constexpr auto dot(const ElementMatrix<n_row_u, n_col_u, elements_u...>& other) const
    {
        const auto& [... a] = elements;
        const auto& [... b] = other.elements;
        return [&]<std::size_t... idx>(std::index_sequence<idx...>) {
            return ((a...[idx] * b...[idx]) + ...);
        }(std::make_index_sequence<size>{});
    }

    inline constexpr auto transpose() const
    {
        const auto& [... a] = elements;
        return [&]<std::size_t... resultIdx>(std::index_sequence<resultIdx...>) {
            using result_type =
                ElementMatrix<_n_col_, _n_row_, decltype(a...[resultIdx % _n_row_ * _n_col_ + resultIdx / _n_row_])...>;
            return result_type{ a...[resultIdx % _n_row_ * _n_col_ + resultIdx / _n_row_]... };
        }(std::make_index_sequence<size>{});
    }

    inline constexpr auto determinant() const
    {
        static_assert(_n_row_ == _n_col_, "Determinant is only defined for square matrices");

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
                return (
                    (std::get<rowIdx * _n_col_>(elements) *
                     ElementMatrix<_n_row_ - 1, _n_col_ - 1, decltype(std::get<rowIdx * _n_col_ + 1>(elements))...>{
                         std::get<rowIdx * _n_col_ + 1>(elements)... } // minor matrix
                         .determinant() *
                     ((rowIdx % 2 == 0) ? 1 : -1)) +
                    ...
                );
            }(std::make_index_sequence<_n_row_>{});
        }
    }

    inline constexpr auto trace() const
    {
        static_assert(_n_row_ == _n_col_, "Trace is only defined for square matrices");
        static_assert(IsUniform<Self>, "Trace is only defined for uniform element arrays");

        const auto& [... a] = elements;
        return [&]<std::size_t... diagIdx>(std::index_sequence<diagIdx...>) {
            return (a...[diagIdx * (_n_col_ + 1)] + ...);
        }(std::make_index_sequence<_n_row_>{});
    }

    inline constexpr auto norm() const
    {
        static_assert(IsUniform<Self>, "Norm is only defined for uniform element arrays");

        const auto& [... a] = elements;
        if constexpr (_is_quantity_array) { return mp_units::sqrt(((a * a) + ...)); }
        else {
            return std::sqrt(((a * a) + ...));
        }
    }

    template <unsigned p>
    inline constexpr auto norm() const
    {
        static_assert(IsUniform<Self>, "Norm is only defined for uniform element arrays");

        const auto& [... a] = elements;
        if constexpr (_is_quantity_array) { return mp_units::pow<1, p>((mp_units::pow<p>(a) + ...)); }
        else {
            return std::pow((std::pow(a, static_cast<double>(p)) + ...), 1.0 / static_cast<double>(p));
        }
    }

    inline constexpr TupleType to_tuple() const { return elements; }

    inline constexpr auto flatten() const
    {
        const auto& [... a] = elements;
        return ElementMatrix<1, size, decltype(a)...>{ a... };
    }

    inline constexpr auto force_to_double_vector() const
    {
        const auto& [... a] = elements;
        if constexpr (_is_quantity_array) {
            return std::vector<double>{ static_cast<double>(a.numerical_value_in(a.unit))... };
        }
        else {
            return std::vector<double>{ static_cast<double>(a)... };
        }
    }

    static inline constexpr ElementMatrix from_double_vector(const std::vector<double>& vec)
    {
        if (vec.size() != size) { throw std::invalid_argument("Input vector size must match ElementMatrix size"); }

        if constexpr (_is_quantity_array) {
            return [&]<std::size_t... idx>(std::index_sequence<idx...>) {
                return ElementMatrix{ Elements_T{ vec[idx] * Elements_T{}.unit }... };
            }(std::make_index_sequence<size>{});
        }
        else {
            return [&]<std::size_t... idx>(std::index_sequence<idx...>) {
                return ElementMatrix{ vec[idx]... };
            }(std::make_index_sequence<size>{});
        }
    }

    template <std::size_t _n_row_u_, std::size_t _n_col_u_, typename... Elements_T_U>
        requires(_n_col_ == _n_col_u_)
    auto combine_rows(const ElementMatrix<_n_row_u_, _n_col_u_, Elements_T_U...>& other) const
    {
        const auto& [... a] = elements;
        const auto& [... b] = other.elements;
        return ElementMatrix<_n_row_ + _n_row_u_, _n_col_, decltype(a)..., decltype(b)...>{ a..., b... };
    }

    template <std::size_t _n_row_u_, std::size_t _n_col_u_, typename... Elements_T_U>
        requires(_n_row_ == _n_row_u_)
    auto combine_columns(const ElementMatrix<_n_row_u_, _n_col_u_, Elements_T_U...>& other) const
    {
        return this->transpose().combine_rows(other.transpose()).transpose();
    }
};

template <typename T, std::size_t _n_row_, std::size_t _n_col_, typename... Elements_T>
    requires(IsScalarThatCanMultiply<T, Elements_T...>)
inline constexpr auto operator*(const T& scalar, const astrea::astro::ElementMatrix<_n_row_, _n_col_, Elements_T...>& arr)
{
    return arr * scalar;
}

template <std::size_t size, typename... Elements_T>
using ElementArray = ElementMatrix<size, 1, Elements_T...>; 


template <std::size_t size, typename Element_T, typename Seq = std::make_index_sequence<size>>
struct uniform_element_array_impl;

template <std::size_t size, typename Element_T, std::size_t... I>
struct uniform_element_array_impl<size, Element_T, std::index_sequence<I...>> {
    using type = ElementMatrix<size, 1, std::conditional_t<true, Element_T, std::integral_constant<std::size_t, I>>...>;
};

template <std::size_t size, typename Element_T>
using UniformElementArray =
    typename uniform_element_array_impl<size, Element_T>::type; 

} // namespace astro
} // namespace astrea

namespace std {

template <std::size_t _n_row_, std::size_t _n_col_, typename... Elements_T>
struct tuple_size<astrea::astro::ElementMatrix<_n_row_, _n_col_, Elements_T...>>
    : std::integral_constant<std::size_t, sizeof...(Elements_T)> {};

template <std::size_t I, std::size_t _n_row_, std::size_t _n_col_, typename... Elements_T>
struct tuple_element<I, astrea::astro::ElementMatrix<_n_row_, _n_col_, Elements_T...>>
    : std::tuple_element<I, std::tuple<Elements_T...>> {};

} // namespace std
```


