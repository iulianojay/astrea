/**
 * @file MeanElementsInterface.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief This file defines the MeanElementsInterface class and its associated methods.
 * @date 2026-12-01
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

#include <type_traits>
#include <vector>

#include <astro/frames/framework.hpp>
#include <astro/state/framework/ElementMatrix.hpp>
#include <astro/types/concepts.hpp>
#include <astro/types/enums.hpp>

namespace astrea {
namespace astro {

/**
 * @brief Base class for mean orbital element sets.
 *
 * Mean elements are only meaningful relative to the analytical theory that produced them, so unlike the osculating
 * OrbitalElementsInterface this interface carries the MeanElementTheory alongside the frame. Arithmetic is only
 * defined between sets of the same type, i.e. the same element set, frame and theory, so mean elements can never be
 * silently mixed with osculating elements or with mean elements from a different theory.
 *
 * @tparam Derived_T The derived element set (CRTP).
 * @tparam _frame_ The reference frame of the elements.
 * @tparam _theory_ The mean element theory the elements were created with.
 * @tparam Elements_T The types of the elements, in order.
 */
template <typename Derived_T, IsFrame auto _frame_, MeanElementTheory _theory_, typename... Elements_T>
class MeanElementsInterface {
  public:
    using MeanElementsTag = void; //!< Tag type used to detect mean element sets.
    using ArrayType = ElementMatrix<sizeof...(Elements_T), 1, Elements_T...>; //!< The underlying array type representing the elements.

    static constexpr auto frame               = _frame_;  //!< The reference frame of the mean elements.
    static constexpr MeanElementTheory theory = _theory_; //!< The mean element theory the elements were created with.

    /**
     * @brief Default constructor for MeanElements.
     */
    inline constexpr MeanElementsInterface() = default;

    /**
     * @brief Constructor for MeanElements with specified elements.
     *
     * @param elements The elements to initialize the MeanElements with.
     */
    inline constexpr MeanElementsInterface(const Elements_T&... elements) :
        _elements(elements...)
    {
    }

    /**
     * @brief Constructor for MeanElements with an existing array of elements.
     *
     * @param elements The array of elements to initialize the MeanElements with.
     */
    inline constexpr MeanElementsInterface(const ArrayType& elements) :
        _elements(elements)
    {
    }

    /**
     * @brief Constructor for MeanElements by moving an existing array of elements.
     *
     * @param elements The array of elements to move into the MeanElements.
     */
    inline constexpr MeanElementsInterface(ArrayType&& elements) :
        _elements(std::move(elements))
    {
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
     * @brief Element-wise addition.
     *
     * @param other The mean elements to add.
     * @return The element-wise sum.
     */
    inline constexpr Derived_T operator+(const Derived_T& other) const { return Derived_T{ _elements + other._elements }; }

    /**
     * @brief Element-wise addition assignment.
     *
     * @param other The mean elements to add.
     * @return A reference to the modified elements.
     */
    inline constexpr Derived_T& operator+=(const Derived_T& other)
    {
        _elements += other._elements;
        return static_cast<Derived_T&>(*this);
    }

    /**
     * @brief Unary negation.
     *
     * @return The negated elements.
     */
    inline constexpr Derived_T operator-() const { return Derived_T{ -_elements }; }

    /**
     * @brief Element-wise subtraction.
     *
     * @param other The mean elements to subtract.
     * @return The element-wise difference.
     */
    inline constexpr Derived_T operator-(const Derived_T& other) const { return Derived_T{ _elements - other._elements }; }

    /**
     * @brief Element-wise subtraction assignment.
     *
     * @param other The mean elements to subtract.
     * @return A reference to the modified elements.
     */
    inline constexpr Derived_T& operator-=(const Derived_T& other)
    {
        _elements -= other._elements;
        return static_cast<Derived_T&>(*this);
    }

    /**
     * @brief Equality comparison.
     *
     * Use a hidden-friend non-member to avoid C++20 rewritten-member ambiguity warnings with `x == y`.
     */
    friend inline constexpr bool operator==(const Derived_T& lhs, const Derived_T& rhs) { return lhs._elements == rhs._elements; }

    /**
     * @brief Multiplication by a scalar.
     *
     * @param scalar The scalar to multiply by.
     * @return The scaled elements.
     */
    template <typename T>
        requires(IsScalarThatCanMultiply<T, Elements_T...> && (std::is_arithmetic_v<T> || std::is_same_v<T, Unitless>))
    inline constexpr Derived_T operator*(const T& scalar) const
    {
        return Derived_T{ _elements * scalar };
    }

    /**
     * @brief Multiplication assignment by a scalar.
     *
     * @param scalar The scalar to multiply by.
     * @return A reference to the modified elements.
     */
    template <typename T>
        requires(IsScalarThatCanMultiply<T, Elements_T...> && (std::is_arithmetic_v<T> || std::is_same_v<T, Unitless>))
    inline constexpr Derived_T& operator*=(const T& scalar)
    {
        _elements *= scalar;
        return static_cast<Derived_T&>(*this);
    }

    /**
     * @brief Division by a scalar.
     *
     * @param scalar The scalar to divide by.
     * @return The scaled elements.
     */
    template <typename T>
        requires(IsScalarThatCanDivide<T, Elements_T...> && (std::is_arithmetic_v<T> || std::is_same_v<T, Unitless>))
    inline constexpr Derived_T operator/(const T& scalar) const
    {
        return Derived_T{ _elements / scalar };
    }

    /**
     * @brief Division assignment by a scalar.
     *
     * @param scalar The scalar to divide by.
     * @return A reference to the modified elements.
     */
    template <typename T>
        requires(IsScalarThatCanDivide<T, Elements_T...> && (std::is_arithmetic_v<T> || std::is_same_v<T, Unitless>))
    inline constexpr Derived_T& operator/=(const T& scalar)
    {
        _elements /= scalar;
        return static_cast<Derived_T&>(*this);
    }

    /**
     * @brief Convert to a raw ElementMatrix.
     *
     * @return An ElementMatrix containing the elements.
     */
    inline constexpr auto force_to_element_array() const { return _elements; }

    /**
     * @brief Convert to a raw tuple.
     *
     * @return A tuple containing the elements.
     */
    inline constexpr typename ArrayType::TupleType force_to_tuple() const { return _elements.to_tuple(); }

    /**
     * @brief Flatten to a 1D vector of doubles.
     *
     * @return A std::vector<double> representing the flattened elements.
     */
    inline constexpr auto force_to_double_vector() const { return _elements.force_to_double_vector(); }

    /**
     * @brief Create mean elements from a std::vector of doubles.
     *
     * @param vec The std::vector<double> to convert.
     * @return The mean elements represented by the vector.
     */
    inline constexpr static Derived_T from_double_vector(const std::vector<double>& vec)
    {
        return Derived_T{ ArrayType::from_double_vector(vec) };
    }

  protected:
    ArrayType _elements; //!< The underlying array of mean elements.
};

} // namespace astro
} // namespace astrea
