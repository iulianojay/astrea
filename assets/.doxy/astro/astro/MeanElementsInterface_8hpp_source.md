

# File MeanElementsInterface.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**framework**](dir_ea9aed3cba2b3a23cdf23ac27b695596.md) **>** [**MeanElementsInterface.hpp**](MeanElementsInterface_8hpp.md)

[Go to the documentation of this file](MeanElementsInterface_8hpp.md)


```C++

#pragma once

#include <type_traits>
#include <vector>

#include <astro/frames/framework.hpp>
#include <astro/state/framework/ElementMatrix.hpp>
#include <astro/types/concepts.hpp>
#include <astro/types/enums.hpp>

namespace astrea {
namespace astro {

template <typename Derived_T, IsFrame auto _frame_, MeanElementTheory _theory_, typename... Elements_T>
class MeanElementsInterface {
  public:
    using MeanElementsTag = void; 
    using ArrayType = ElementMatrix<sizeof...(Elements_T), 1, Elements_T...>; 

    static constexpr auto frame               = _frame_;  
    static constexpr MeanElementTheory theory = _theory_; 

    inline constexpr MeanElementsInterface() = default;

    inline constexpr MeanElementsInterface(const Elements_T&... elements) :
        _elements(elements...)
    {
    }

    inline constexpr MeanElementsInterface(const ArrayType& elements) :
        _elements(elements)
    {
    }

    inline constexpr MeanElementsInterface(ArrayType&& elements) :
        _elements(std::move(elements))
    {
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

    inline constexpr Derived_T operator+(const Derived_T& other) const { return Derived_T{ _elements + other._elements }; }

    inline constexpr Derived_T& operator+=(const Derived_T& other)
    {
        _elements += other._elements;
        return static_cast<Derived_T&>(*this);
    }

    inline constexpr Derived_T operator-() const { return Derived_T{ -_elements }; }

    inline constexpr Derived_T operator-(const Derived_T& other) const { return Derived_T{ _elements - other._elements }; }

    inline constexpr Derived_T& operator-=(const Derived_T& other)
    {
        _elements -= other._elements;
        return static_cast<Derived_T&>(*this);
    }

    friend inline constexpr bool operator==(const Derived_T& lhs, const Derived_T& rhs) { return lhs._elements == rhs._elements; }

    template <typename T>
        requires(IsScalarThatCanMultiply<T, Elements_T...> && (std::is_arithmetic_v<T> || std::is_same_v<T, Unitless>))
    inline constexpr Derived_T operator*(const T& scalar) const
    {
        return Derived_T{ _elements * scalar };
    }

    template <typename T>
        requires(IsScalarThatCanMultiply<T, Elements_T...> && (std::is_arithmetic_v<T> || std::is_same_v<T, Unitless>))
    inline constexpr Derived_T& operator*=(const T& scalar)
    {
        _elements *= scalar;
        return static_cast<Derived_T&>(*this);
    }

    template <typename T>
        requires(IsScalarThatCanDivide<T, Elements_T...> && (std::is_arithmetic_v<T> || std::is_same_v<T, Unitless>))
    inline constexpr Derived_T operator/(const T& scalar) const
    {
        return Derived_T{ _elements / scalar };
    }

    template <typename T>
        requires(IsScalarThatCanDivide<T, Elements_T...> && (std::is_arithmetic_v<T> || std::is_same_v<T, Unitless>))
    inline constexpr Derived_T& operator/=(const T& scalar)
    {
        _elements /= scalar;
        return static_cast<Derived_T&>(*this);
    }

    inline constexpr auto force_to_element_array() const { return _elements; }

    inline constexpr typename ArrayType::TupleType force_to_tuple() const { return _elements.to_tuple(); }

    inline constexpr auto force_to_double_vector() const { return _elements.force_to_double_vector(); }

    inline constexpr static Derived_T from_double_vector(const std::vector<double>& vec)
    {
        return Derived_T{ ArrayType::from_double_vector(vec) };
    }

  protected:
    ArrayType _elements; 
};

} // namespace astro
} // namespace astrea
```


