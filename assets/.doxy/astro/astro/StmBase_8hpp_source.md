

# File StmBase.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**framework**](dir_ea9aed3cba2b3a23cdf23ac27b695596.md) **>** [**StmBase.hpp**](StmBase_8hpp.md)

[Go to the documentation of this file](StmBase_8hpp.md)


```C++

#pragma once

#include <iosfwd>
#include <tuple>
#include <type_traits>
#include <utility>

#include <astro/frames/framework.hpp>
#include <astro/state/framework/ElementMatrix.hpp>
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
        return ElementMatrix<StateArrayType::size, StateArrayType::size, remove_cv_ref<std::tuple_element_t<idx, ColMajorTupleType>>...>{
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
    IsCompatibleElementMatrix<typename Derived_T::MatrixType, typename Derived_U::MatrixType> &&
    equivalent(Derived_T::frame, Derived_U::frame);

template <typename Derived_T, typename Array_T>
struct StmBaseImpl;

template <typename Derived_T, std::size_t _size_, typename... Elements_T>
struct StmBaseImpl<Derived_T, ElementMatrix<_size_, _size_, Elements_T...>> {

    static constexpr std::size_t size = _size_;                      
    using MatrixType = ElementMatrix<_size_, _size_, Elements_T...>; 

    inline constexpr StmBaseImpl()          = default;
    inline constexpr virtual ~StmBaseImpl() = default;

    inline constexpr StmBaseImpl(const Elements_T&... elements) :
        _elements(elements...)
    {
    }

    inline constexpr StmBaseImpl(const MatrixType& elements) :
        _elements(elements)
    {
    }

    static inline constexpr Derived_T identity() { return Derived_T(MatrixType::identity()); }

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
        requires(IsCompatibleStm<Derived_T, Derived_U>)
    inline constexpr Derived_T& operator=(const Derived_U& other)
    {
        _elements = other._elements;
        return static_cast<Derived_T&>(*this);
    }

    template <typename Derived_U>
        requires(IsCompatibleStm<Derived_T, Derived_U>)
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
        requires(IsCompatibleStm<Derived_T, Derived_U>)
    inline constexpr Derived_T operator+(const Derived_U& other) const
    {
        return { _elements + other._elements };
    }

    template <typename Derived_U>
        requires(IsCompatibleStm<Derived_T, Derived_U>)
    inline constexpr Derived_T& operator+=(const Derived_U& other)
    {
        _elements += other._elements;
        return static_cast<Derived_T&>(*this);
    }

    inline constexpr Derived_T operator-() const { return { -_elements }; }

    template <typename Derived_U>
        requires(IsCompatibleStm<Derived_T, Derived_U>)
    inline constexpr Derived_T operator-(const Derived_U& other) const
    {
        return { _elements - other._elements };
    }

    template <typename Derived_U>
        requires(IsCompatibleStm<Derived_T, Derived_U>)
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
        requires(IsCompatibleStm<Derived_T, Derived_U> && !IsSameUnderlyingType<Derived_T, Derived_U>)
    friend inline constexpr bool operator==(const Derived_T& lhs, const Derived_U& rhs)
    {
        return lhs._elements == rhs._elements;
    }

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

    template <std::size_t row>
    inline constexpr auto get_row() const
    {
        return _elements.template get_row<row>();
    }

    template <std::size_t col>
    inline constexpr auto get_col() const
    {
        return _elements.template get_col<col>();
    }

    inline constexpr auto transpose() const { return _elements.transpose(); }

    inline constexpr auto force_to_element_matrix() const { return _elements; }

    inline constexpr auto force_to_tuple() const { return _elements.to_tuple(); }

    inline constexpr auto force_to_double_vector() const { return _elements.force_to_double_vector(); }

  protected:
    ElementMatrix<_size_, _size_, Elements_T...> _elements; 
};

template <typename State_T>
class StmBase : public StmBaseImpl<StmBase<State_T>, decltype(get_stm_element_matrix<typename State_T::ArrayType>())> {

  public:
    static constexpr auto frame = State_T::frame; 
    using StmTag                = void;           
    using StateType             = State_T;        
    using StateArrayType        = typename State_T::ArrayType; 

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
    using StmRateTag            = void;    
    using StateType             = State_T; 
    using StateArrayType        = typename State_T::ArrayType; 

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
```


