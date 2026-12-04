

# File AngularElementsInterface.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**framework**](dir_ea9aed3cba2b3a23cdf23ac27b695596.md) **>** [**AngularElementsInterface.hpp**](AngularElementsInterface_8hpp.md)

[Go to the documentation of this file](AngularElementsInterface_8hpp.md)


```C++

#pragma once

#include <math/interpolation.hpp>

#include <astro/frames/definitions.hpp>
#include <astro/frames/framework/CartesianVector.hpp>
#include <astro/frames/framework/frame_concepts.hpp>
#include <astro/state/framework/ElementMatrix.hpp>
#include <astro/state/orbital_elements.hpp>
#include <astro/systems.hpp>
#include <astro/types/concepts.hpp>

namespace astrea {
namespace astro {

template <typename T>
concept IsAngularElementsImpl = requires {
    typename T::ArrayType;
    typename T::AngularElementsTag;
    requires IsCelestialBody<std::remove_cvref_t<decltype(T::body)>>;
};

template <typename Derived_T, typename Derived_U>
concept IsCompatibleAngularElements = IsAngularElementsImpl<Derived_U> && IsAngularElementsImpl<Derived_T> &&
                                      IsCompatibleElementMatrix<typename Derived_T::ArrayType, typename Derived_U::ArrayType> &&
                                      equivalent(Derived_T::body, Derived_U::body);

template <typename Derived_T, IsCelestialBody auto _body_, typename... Elements_T>
class AngularElementsInterface {
  public:
    using AngularElementsTag = void; 
    using ArrayType = ElementMatrix<sizeof...(Elements_T), 1, Elements_T...>; 

    static constexpr auto body          = _body_; 
    static constexpr auto _icrf_frame_  = make_frame(_body_, axes::icrf); 
    static constexpr auto _fixed_frame_ = get_body_fixed_frame<_body_>(); 

    inline constexpr AngularElementsInterface() = default;

    inline constexpr AngularElementsInterface(const Elements_T&... elements) :
        _elements(elements...)
    {
    }

    inline constexpr AngularElementsInterface(const ArrayType& elements) :
        _elements(elements)
    {
    }

    inline constexpr AngularElementsInterface(ArrayType&& elements) :
        _elements(std::move(elements))
    {
    }

    template <auto _frame_>
        requires(equivalent(_frame_, _icrf_frame_))
    AngularElementsInterface(const RadiusVector<_frame_>& r, const Date& date)
    {
        *this = Derived_T(r.template in_frame<_fixed_frame_>(date));
    }

    AngularElementsInterface(const RadiusVector<_fixed_frame_>& r)
    {
        std::tie(get<0>(), get<1>(), get<2>()) = Derived_T::from_body_fixed(r);
    }

    template <IsOrbitalElements T>
    AngularElementsInterface(const T& elements, const Date& date)
    {
        static const GravParam mu = get_mu<Derived_T::body>();
        *this = Derived_T(Cartesian<T::frame>(elements, mu).get_position().template in_frame<_fixed_frame_>(date));
    }

    RadiusVector<_fixed_frame_> get_position() const
    {
        return Derived_T::template to_body_fixed<_fixed_frame_>(get<0>(), get<1>(), get<2>());
    }

    RadiusVector<_icrf_frame_> get_position(const Date& date) const
    {
        return get_position().template in_frame<_icrf_frame_>(date);
    }

    virtual inline constexpr ~AngularElementsInterface() = default;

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
        requires(!std::is_same_v<std::remove_cvref_t<Derived_U>, AngularElementsInterface> && IsCompatibleAngularElements<Derived_T, Derived_U>)
    inline constexpr Derived_T& operator=(const Derived_U& other)
    {
        _elements = other._elements;
        return static_cast<Derived_T&>(*this);
    }

    template <typename Derived_U>
        requires(!std::is_same_v<std::remove_cvref_t<Derived_U>, AngularElementsInterface> && IsCompatibleAngularElements<Derived_T, Derived_U>)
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
        requires(IsCompatibleAngularElements<Derived_T, Derived_U>)
    inline constexpr Derived_T operator+(const Derived_U& other) const
    {
        return { _elements + other._elements };
    }

    template <typename Derived_U>
        requires(IsCompatibleAngularElements<Derived_T, Derived_U>)
    inline constexpr Derived_T& operator+=(const Derived_U& other)
    {
        _elements += other._elements;
        return static_cast<Derived_T&>(*this);
    }

    inline constexpr Derived_T operator-() const { return { -_elements }; }

    template <typename Derived_U>
        requires(IsCompatibleAngularElements<Derived_T, Derived_U>)
    inline constexpr Derived_T operator-(const Derived_U& other) const
    {
        return { _elements - other._elements };
    }

    template <typename Derived_U>
        requires(IsCompatibleAngularElements<Derived_T, Derived_U>)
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
        requires(IsCompatibleAngularElements<Derived_T, Derived_U> && !IsSameUnderlyingType<Derived_T, Derived_U>)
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

        auto retval = Derived_T{};
        retval.template get<0>() = math::fast_interpolate<Time, Type0>(times, { get<0>(), other.template get<0>() }, targetTime);
        retval.template get<1>() = math::fast_interpolate<Time, Type1>(times, { get<1>(), other.template get<1>() }, targetTime);
        retval.template get<2>() = math::fast_interpolate<Time, Type2>(times, { get<2>(), other.template get<2>() }, targetTime);
        return retval;
    }

  protected:
    ArrayType _elements; 
};

} // namespace astro
} // namespace astrea
```


