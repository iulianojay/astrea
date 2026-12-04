

# File OrbitalElementsInterface.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**framework**](dir_ea9aed3cba2b3a23cdf23ac27b695596.md) **>** [**OrbitalElementsInterface.hpp**](OrbitalElementsInterface_8hpp.md)

[Go to the documentation of this file](OrbitalElementsInterface_8hpp.md)


```C++

#pragma once

#include <type_traits>

#include <math/interpolation.hpp>

#include <astro/frames/framework.hpp>
#include <astro/state/framework/ElementMatrix.hpp>
#include <astro/types/concepts.hpp>

namespace astrea {
namespace astro {

template <typename T>
concept IsOrbitalElementsImpl = requires {
    typename T::ArrayType;
    typename T::OrbitalElementsTag;
    requires IsFrame<std::remove_cvref_t<decltype(T::frame)>>;
};

template <typename Derived_T, typename Derived_U>
concept IsCompatibleOrbitalElements = IsOrbitalElementsImpl<Derived_U> && IsOrbitalElementsImpl<Derived_T> &&
                                      IsCompatibleElementMatrix<typename Derived_T::ArrayType, typename Derived_U::ArrayType> &&
                                      equivalent(Derived_T::frame, Derived_U::frame);

template <typename Derived_T, typename... Elements_T>
class OrbitalElementsInterface {
  public:
    using OrbitalElementsTag = void; 
    using ArrayType = ElementMatrix<sizeof...(Elements_T), 1, Elements_T...>; 

    inline constexpr OrbitalElementsInterface() = default;

    inline constexpr OrbitalElementsInterface(const Elements_T&... elements) :
        _elements(elements...)
    {
    }

    inline constexpr OrbitalElementsInterface(const ArrayType& elements) :
        _elements(elements)
    {
    }

    inline constexpr OrbitalElementsInterface(ArrayType&& elements) :
        _elements(std::move(elements))
    {
    }

    virtual inline constexpr ~OrbitalElementsInterface() = default;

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
        requires(IsCompatibleOrbitalElements<Derived_T, Derived_U>)
    inline constexpr Derived_T& operator=(const Derived_U& other)
    {
        _elements = other._elements;
        return static_cast<Derived_T&>(*this);
    }

    template <typename Derived_U>
        requires(IsCompatibleOrbitalElements<Derived_T, Derived_U>)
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

    template <typename Derived_U>
        requires(IsCompatibleOrbitalElements<Derived_T, Derived_U>)
    inline constexpr Derived_T operator+(const Derived_U& other) const
    {
        return { _elements + other._elements };
    }

    template <typename Derived_U>
        requires(IsCompatibleOrbitalElements<Derived_T, Derived_U>)
    inline constexpr Derived_T& operator+=(const Derived_U& other)
    {
        _elements += other._elements;
        return static_cast<Derived_T&>(*this);
    }

    inline constexpr Derived_T operator-() const { return { -_elements }; }

    template <typename Derived_U>
        requires(IsCompatibleOrbitalElements<Derived_T, Derived_U>)
    inline constexpr Derived_T operator-(const Derived_U& other) const
    {
        return { _elements - other._elements };
    }

    template <typename Derived_U>
        requires(IsCompatibleOrbitalElements<Derived_T, Derived_U>)
    inline constexpr Derived_T& operator-=(const Derived_U& other)
    {
        _elements -= other._elements;
        return static_cast<Derived_T&>(*this);
    }

    friend inline constexpr bool operator==(const Derived_T& lhs, const Derived_T& rhs)
    {
        return lhs._elements == rhs._elements;
    }

    template <typename Derived_U>
        requires(IsCompatibleOrbitalElements<Derived_T, Derived_U> && !IsSameUnderlyingType<Derived_T, Derived_U>)
    friend inline constexpr bool operator==(const Derived_T& lhs, const Derived_U& rhs)
    {
        return lhs._elements == rhs._elements;
    }

    template <typename T>
        requires(IsScalarThatCanMultiply<T, Elements_T...> && (std::is_arithmetic_v<T> || std::is_same_v<T, Unitless>))
    inline constexpr Derived_T operator*(const T& scalar) const
    {
        return Derived_T{ _elements * scalar };
    }

    template <typename T>
        requires(IsScalarThatCanMultiply<T, Elements_T...> && !std::is_arithmetic_v<T> && !std::is_same_v<T, Unitless>)
    inline constexpr auto operator*(const T& scalar) const
    {
        return _elements * scalar;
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
        requires(IsScalarThatCanDivide<T, Elements_T...> && !std::is_arithmetic_v<T> && !std::is_same_v<T, Unitless>)
    inline constexpr auto operator/(const T& scalar) const
    {
        return _elements / scalar;
    }

    template <typename T>
        requires(IsScalarThatCanDivide<T, Elements_T...> && (std::is_arithmetic_v<T> || std::is_same_v<T, Unitless>))
    inline constexpr Derived_T& operator/=(const T& scalar)
    {
        _elements /= scalar;
        return static_cast<Derived_T&>(*this);
    }

    template <typename Derived_U>
    inline constexpr auto dot(const Derived_U& other) const
    {
        return _elements.dot(other._elements);
    }

    inline constexpr auto transpose() const { return _elements.transpose(); }

    inline constexpr auto force_to_element_array() const { return _elements; }

    inline constexpr typename ArrayType::TupleType force_to_tuple() const { return _elements.to_tuple(); }

    inline constexpr auto force_to_double_vector() const { return _elements.force_to_double_vector(); }

    inline constexpr static Derived_T from_double_vector(const std::vector<double>& vec)
    {
        return Derived_T{ ArrayType::from_double_vector(vec) };
    }

    inline constexpr Derived_T interpolate(const Time& thisTime, const Time& otherTime, const Derived_T& other, const Time& targetTime) const
    {
        const std::array<Time, 2> times = { thisTime, otherTime };

        using Type0 = std::remove_cvref_t<decltype(get<0>())>;
        using Type1 = std::remove_cvref_t<decltype(get<1>())>;
        using Type2 = std::remove_cvref_t<decltype(get<2>())>;
        using Type3 = std::remove_cvref_t<decltype(get<3>())>;
        using Type4 = std::remove_cvref_t<decltype(get<4>())>;
        using Type5 = std::remove_cvref_t<decltype(get<5>())>;

        auto retval = Derived_T{};
        retval.template get<0>() = math::fast_interpolate<Time, Type0>(times, { get<0>(), other.template get<0>() }, targetTime);
        retval.template get<1>() = math::fast_interpolate<Time, Type1>(times, { get<1>(), other.template get<1>() }, targetTime);
        retval.template get<2>() = math::fast_interpolate<Time, Type2>(times, { get<2>(), other.template get<2>() }, targetTime);
        retval.template get<3>() = math::fast_interpolate<Time, Type3>(times, { get<3>(), other.template get<3>() }, targetTime);
        retval.template get<4>() = math::fast_interpolate<Time, Type4>(times, { get<4>(), other.template get<4>() }, targetTime);
        retval.template get<5>() = math::fast_interpolate<Time, Type5>(times, { get<5>(), other.template get<5>() }, targetTime);

        return retval;
    }

  protected:
    ArrayType _elements; 
};

} // namespace astro
} // namespace astrea
```


