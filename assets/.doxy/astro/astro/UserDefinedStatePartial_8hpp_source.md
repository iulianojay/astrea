

# File UserDefinedStatePartial.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**UserDefinedStatePartial.hpp**](UserDefinedStatePartial_8hpp.md)

[Go to the documentation of this file](UserDefinedStatePartial_8hpp.md)


```C++

#pragma once

#include <cassert>
#include <concepts>
#include <iosfwd>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <typeinfo>
#include <utility>
#include <vector>

#include <astro/state/UserDefinedState.hpp>
#include <astro/types/concepts.hpp>
#include <astro/types/type_traits.hpp>

namespace astrea {
namespace astro {

template <typename T>
concept HasStaticFromDoubleVectorPartial = requires(const std::vector<double>& vec) {
    { T::from_double_vector(vec) } -> std::same_as<T>;
};

template <typename T>
concept HasMutatingFromDoubleVectorPartial = requires(T value, const std::vector<double>& vec) {
    requires std::is_member_function_pointer_v<decltype(&T::from_double_vector)>;
    { value.from_double_vector(vec) };
};

template <typename T>
concept HasOutputStreamOperatorPartial = requires(std::ostream& os, const T& value) {
    { os << value } -> std::same_as<std::ostream&>;
};

template <typename T>
concept IsUserDefinedStatePartialType = requires(T) {
    std::is_same<T, remove_cv_ref<T>>::value;
    std::is_default_constructible<T>::value;
    std::is_copy_constructible<T>::value;
    std::is_move_constructible<T>::value;
    std::is_destructible<T>::value;
    requires std::equality_comparable<T>;
    requires HasForceToDoubleVector<T>;
    requires HasMathOperators<T>;
    requires HasInPlaceMathOperators<T>;
    requires HasOutputStreamOperatorPartial<T>;
};

namespace detail {

struct UserDefinedStatePartialInnerBase {
    virtual ~UserDefinedStatePartialInnerBase() {}

    virtual std::vector<double> force_to_double_vector() const      = 0;
    virtual void from_double_vector(const std::vector<double>& vec) = 0;
    virtual std::unique_ptr<UserDefinedStatePartialInnerBase> add(const UserDefinedStatePartialInnerBase& other) const = 0;
    virtual std::unique_ptr<UserDefinedStatePartialInnerBase> subtract(const UserDefinedStatePartialInnerBase& other) const = 0;
    virtual std::unique_ptr<UserDefinedStatePartialInnerBase> multiply(const Unitless& scalar) const = 0;
    virtual std::unique_ptr<UserDefinedStatePartialInnerBase> divide(const Unitless& scalar) const   = 0;
    virtual void inplace_add(const UserDefinedStatePartialInnerBase& other)                          = 0;
    virtual void inplace_subtract(const UserDefinedStatePartialInnerBase& other)                     = 0;
    virtual void inplace_multiply(const Unitless& scalar)                                            = 0;
    virtual void inplace_divide(const Unitless& scalar)                                              = 0;
    virtual bool equals(const UserDefinedStatePartialInnerBase& other) const                         = 0;
    virtual std::unique_ptr<UserDefinedStatePartialInnerBase> clone() const                          = 0;
    virtual const void* get_ptr() const                                                              = 0;
    virtual void* get_ptr()                                                                          = 0;
    virtual const std::type_info& type() const                                                       = 0;
    virtual std::string get_name() const                                                             = 0;
    virtual std::ostream& stream(std::ostream& os) const                                             = 0;
    virtual UserDefinedState multiply_by_time(const Time& time) const                                = 0;
};

template <typename T>
struct UserDefinedStatePartialInner final : public UserDefinedStatePartialInnerBase {

    UserDefinedStatePartialInner()                                               = default;
    UserDefinedStatePartialInner(const UserDefinedStatePartialInner&)            = delete;
    UserDefinedStatePartialInner(UserDefinedStatePartialInner&&)                 = delete;
    UserDefinedStatePartialInner& operator=(const UserDefinedStatePartialInner&) = delete;
    UserDefinedStatePartialInner& operator=(UserDefinedStatePartialInner&&)      = delete;

    explicit UserDefinedStatePartialInner(const T& x) :
        _value(x)
    {
    }

    explicit UserDefinedStatePartialInner(T&& x) :
        _value(std::move(x))
    {
    }

    std::vector<double> force_to_double_vector() const final { return _value.force_to_double_vector(); }

    void from_double_vector(const std::vector<double>& vec) final { from_double_vector_impl(_value, vec); }

    std::unique_ptr<UserDefinedStatePartialInnerBase> add(const UserDefinedStatePartialInnerBase& other) const final
    {
        const auto& rhs = cast_other(other);
        return std::make_unique<UserDefinedStatePartialInner>(_value + rhs);
    }

    std::unique_ptr<UserDefinedStatePartialInnerBase> subtract(const UserDefinedStatePartialInnerBase& other) const final
    {
        const auto& rhs = cast_other(other);
        return std::make_unique<UserDefinedStatePartialInner>(_value - rhs);
    }

    std::unique_ptr<UserDefinedStatePartialInnerBase> multiply(const Unitless& scalar) const final
    {
        return std::make_unique<UserDefinedStatePartialInner>(_value * scalar);
    }

    std::unique_ptr<UserDefinedStatePartialInnerBase> divide(const Unitless& scalar) const final
    {
        return std::make_unique<UserDefinedStatePartialInner>(_value / scalar);
    }

    void inplace_add(const UserDefinedStatePartialInnerBase& other) final { _value += cast_other(other); }
    void inplace_subtract(const UserDefinedStatePartialInnerBase& other) final { _value -= cast_other(other); }
    void inplace_multiply(const Unitless& scalar) final { _value *= scalar; }
    void inplace_divide(const Unitless& scalar) final { _value /= scalar; }

    bool equals(const UserDefinedStatePartialInnerBase& other) const final
    {
        if (other.type() != typeid(T)) { return false; }
        return _value == cast_other(other);
    }

    std::unique_ptr<UserDefinedStatePartialInnerBase> clone() const final
    {
        return std::make_unique<UserDefinedStatePartialInner>(_value);
    }

    const void* get_ptr() const final { return &_value; }
    void* get_ptr() final { return &_value; }

    const std::type_info& type() const final { return typeid(T); }

    std::string get_name() const final { return get_name_impl(_value); }

    std::ostream& stream(std::ostream& os) const final
    {
        os << _value;
        return os;
    }

    UserDefinedState multiply_by_time(const Time& time) const final { return multiply_by_time_impl(_value, time); }

    template <typename U>
        requires(HasMutatingFromDoubleVectorPartial<U>)
    static void from_double_vector_impl(U& value, const std::vector<double>& vec)
    {
        value.from_double_vector(vec);
    }

    template <typename U>
        requires(!HasMutatingFromDoubleVectorPartial<U> && HasStaticFromDoubleVectorPartial<U>)
    static void from_double_vector_impl(U& value, const std::vector<double>& vec)
    {
        value = U::from_double_vector(vec);
    }

    template <typename U>
        requires(!HasMutatingFromDoubleVectorPartial<U> && !HasStaticFromDoubleVectorPartial<U>)
    static void from_double_vector_impl(U& value, const std::vector<double>& vec)
    {
        throw std::runtime_error("User-defined state partial does not support construction from a double vector.");
    }

    template <typename U>
        requires(!HasGetName<U>)
    static std::string get_name_impl(const U&)
    {
        return "UserDefinedStatePartial";
    }

    template <typename U>
        requires(HasGetName<U>)
    static std::string get_name_impl(const U& value)
    {
        return value.get_name();
    }

    template <typename U>
    static UserDefinedState multiply_by_time_impl(const U& value, const Time& time)
        requires requires { value * time; }
    {
        return UserDefinedState(value * time);
    }

    template <typename U>
    static UserDefinedState multiply_by_time_impl(const U&, const Time&)
    {
        throw std::runtime_error("Concrete user-defined state partial type does not support multiplication by Time.");
    }

    const T& cast_other(const UserDefinedStatePartialInnerBase& other) const
    {
        if (other.type() != typeid(T)) {
            throw std::runtime_error("Cannot operate on UserDefinedStatePartial instances of different concrete types.");
        }
        return static_cast<const UserDefinedStatePartialInner<T>&>(other)._value;
    }

    T _value;
};

struct NullUserDefinedStatePartial {
    std::vector<double> force_to_double_vector() const { return {}; }
    void from_double_vector(const std::vector<double>&) {}
    NullUserDefinedStatePartial operator+(const NullUserDefinedStatePartial&) const { return {}; }
    NullUserDefinedStatePartial& operator+=(const NullUserDefinedStatePartial&) { return *this; }
    NullUserDefinedStatePartial operator-(const NullUserDefinedStatePartial&) const { return {}; }
    NullUserDefinedStatePartial& operator-=(const NullUserDefinedStatePartial&) { return *this; }
    NullUserDefinedStatePartial operator*(const Unitless&) const { return {}; }
    NullUserDefinedStatePartial& operator*=(const Unitless&) { return *this; }
    NullUserDefinedStatePartial operator/(const Unitless&) const { return {}; }
    NullUserDefinedStatePartial& operator/=(const Unitless&) { return *this; }
    bool operator==(const NullUserDefinedStatePartial&) const { return true; }
    std::string get_name() const { return "NullUserDefinedStatePartial"; }
    friend std::ostream& operator<<(std::ostream& os, const NullUserDefinedStatePartial&)
    {
        os << "NullUserDefinedStatePartial";
        return os;
    }
};

} // namespace detail

class UserDefinedStatePartial;

template <typename T>
concept IsGenericallyConstructableUserDefinedStatePartial = requires(T) {
    requires !std::is_same<UserDefinedStatePartial, remove_cv_ref<T>>::value;
    requires IsUserDefinedStatePartialType<remove_cv_ref<T>>;
};

class UserDefinedStatePartial {

    friend std::ostream& operator<<(std::ostream& os, const UserDefinedStatePartial& state)
    {
        return state.ptr()->stream(os);
    }

  public:
    UserDefinedStatePartial() :
        UserDefinedStatePartial(detail::NullUserDefinedStatePartial{})
    {
    }

  private:
    void generic_ctor_impl() {}

  public:
    template <IsGenericallyConstructableUserDefinedStatePartial T>
    explicit UserDefinedStatePartial(T&& x) :
        _ptr(std::make_unique<detail::UserDefinedStatePartialInner<remove_cv_ref<T>>>(std::forward<T>(x)))
    {
        generic_ctor_impl();
    }

    UserDefinedStatePartial(const UserDefinedStatePartial& other) :
        _ptr(other._ptr->clone())
    {
    }

    UserDefinedStatePartial(UserDefinedStatePartial&& other) noexcept = default;

    UserDefinedStatePartial& operator=(UserDefinedStatePartial&& other) noexcept = default;

    UserDefinedStatePartial& operator=(const UserDefinedStatePartial& other)
    {
        if (this != &other) { _ptr = other._ptr->clone(); }
        return *this;
    }

    template <IsGenericallyConstructableUserDefinedStatePartial T>
    UserDefinedStatePartial& operator=(T&& x)
    {
        return (*this) = UserDefinedStatePartial(std::forward<T>(x));
    }

    template <IsGenericallyConstructableUserDefinedStatePartial T>
    const T* extract() const noexcept
    {
        auto p = static_cast<const detail::UserDefinedStatePartialInner<T>*>(ptr());
        return ptr()->type() == typeid(T) ? &(p->_value) : nullptr;
    }

    template <IsGenericallyConstructableUserDefinedStatePartial T>
    T* extract_mutable_reference() noexcept
    {
        auto p = static_cast<detail::UserDefinedStatePartialInner<T>*>(ptr());
        return ptr()->type() == typeid(T) ? &(p->_value) : nullptr;
    }

    std::vector<double> force_to_double_vector() const { return ptr()->force_to_double_vector(); }

    UserDefinedStatePartial& from_double_vector(const std::vector<double>& vec)
    {
        ptr()->from_double_vector(vec);
        return *this;
    }

    UserDefinedStatePartial operator+(const UserDefinedStatePartial& other) const
    {
        return UserDefinedStatePartial(ptr()->add(*other.ptr()));
    }

    UserDefinedStatePartial& operator+=(const UserDefinedStatePartial& other)
    {
        ptr()->inplace_add(*other.ptr());
        return *this;
    }

    UserDefinedStatePartial operator-(const UserDefinedStatePartial& other) const
    {
        return UserDefinedStatePartial(ptr()->subtract(*other.ptr()));
    }

    UserDefinedStatePartial& operator-=(const UserDefinedStatePartial& other)
    {
        ptr()->inplace_subtract(*other.ptr());
        return *this;
    }

    UserDefinedStatePartial operator*(const Unitless& scalar) const
    {
        return UserDefinedStatePartial(ptr()->multiply(scalar));
    }

    UserDefinedStatePartial& operator*=(const Unitless& scalar)
    {
        ptr()->inplace_multiply(scalar);
        return *this;
    }

    UserDefinedStatePartial operator/(const Unitless& scalar) const
    {
        return UserDefinedStatePartial(ptr()->divide(scalar));
    }

    UserDefinedState operator*(const Time& time) const { return ptr()->multiply_by_time(time); }

    UserDefinedStatePartial& operator/=(const Unitless& scalar)
    {
        ptr()->inplace_divide(scalar);
        return *this;
    }

    bool operator==(const UserDefinedStatePartial& other) const { return ptr()->equals(*other.ptr()); }

    std::string get_name() const { return ptr()->get_name(); }

    const void* get_ptr() const { return ptr()->get_ptr(); }

    void* get_ptr() { return ptr()->get_ptr(); }

  private:
    explicit UserDefinedStatePartial(std::unique_ptr<detail::UserDefinedStatePartialInnerBase>&& ptr) :
        _ptr(std::move(ptr))
    {
    }

    std::unique_ptr<detail::UserDefinedStatePartialInnerBase> _ptr; 

    detail::UserDefinedStatePartialInnerBase const* ptr() const
    {
        assert(_ptr.get() != nullptr);
        return _ptr.get();
    }

    detail::UserDefinedStatePartialInnerBase* ptr()
    {
        assert(_ptr.get() != nullptr);
        return _ptr.get();
    }
};

template <typename T>
UserDefinedStatePartial detail::UserDefinedStateInner<T>::divide_by_time(const Time& divisor) const
{
    return divide_by_time_impl(_value, divisor);
}

template <typename T>
template <typename U>
UserDefinedStatePartial detail::UserDefinedStateInner<T>::divide_by_time_impl(const U& value, const Time& divisor)
    requires requires { value / divisor; }
{
    return UserDefinedStatePartial(value / divisor);
}

template <typename T>
template <typename U>
UserDefinedStatePartial detail::UserDefinedStateInner<T>::divide_by_time_impl(const U&, const Time&)
{
    throw std::runtime_error("Concrete user-defined state type does not support division by Time.");
}

inline UserDefinedStatePartial UserDefinedState::operator/(const Time& divisor) const
{
    return ptr()->divide_by_time(divisor);
}

} // namespace astro
} // namespace astrea
```


