

# File UserDefinedState.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**UserDefinedState.hpp**](UserDefinedState_8hpp.md)

[Go to the documentation of this file](UserDefinedState_8hpp.md)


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

#include <astro/types/concepts.hpp>
#include <astro/types/type_traits.hpp>

namespace astrea {
namespace astro {

class UserDefinedStatePartial;

template <typename T>
concept HasStaticFromDoubleVector = requires(const std::vector<double>& vec) {
    { T::from_double_vector(vec) } -> std::same_as<T>;
};

template <typename T>
concept HasMutatingFromDoubleVector = requires(T value, const std::vector<double>& vec) {
    requires std::is_member_function_pointer_v<decltype(&T::from_double_vector)>;
    { value.from_double_vector(vec) };
};

template <typename T>
concept HasOutputStreamOperator = requires(std::ostream& os, const T& value) {
    { os << value } -> std::same_as<std::ostream&>;
};

template <typename T>
concept IsUserDefinedStateType = requires(T) {
    std::is_same<T, remove_cv_ref<T>>::value;
    std::is_default_constructible<T>::value;
    std::is_copy_constructible<T>::value;
    std::is_move_constructible<T>::value;
    std::is_destructible<T>::value;
    requires std::equality_comparable<T>;
    requires HasForceToDoubleVector<T>;
    requires HasMathOperators<T>;
    requires HasInPlaceMathOperators<T>;
    requires HasOutputStreamOperator<T>;
};

namespace detail {

struct UserDefinedStateInnerBase {
    virtual ~UserDefinedStateInnerBase() {}

    virtual std::vector<double> force_to_double_vector() const                                                = 0;
    virtual void from_double_vector(const std::vector<double>& vec)                                           = 0;
    virtual std::unique_ptr<UserDefinedStateInnerBase> add(const UserDefinedStateInnerBase& other) const      = 0;
    virtual std::unique_ptr<UserDefinedStateInnerBase> subtract(const UserDefinedStateInnerBase& other) const = 0;
    virtual std::unique_ptr<UserDefinedStateInnerBase> multiply(const Unitless& scalar) const                 = 0;
    virtual std::unique_ptr<UserDefinedStateInnerBase> divide(const Unitless& scalar) const                   = 0;
    virtual void inplace_add(const UserDefinedStateInnerBase& other)                                          = 0;
    virtual void inplace_subtract(const UserDefinedStateInnerBase& other)                                     = 0;
    virtual void inplace_multiply(const Unitless& scalar)                                                     = 0;
    virtual void inplace_divide(const Unitless& scalar)                                                       = 0;
    virtual bool equals(const UserDefinedStateInnerBase& other) const                                         = 0;
    virtual std::unique_ptr<UserDefinedStateInnerBase> clone() const                                          = 0;
    virtual const void* get_ptr() const                                                                       = 0;
    virtual void* get_ptr()                                                                                   = 0;
    virtual const std::type_info& type() const                                                                = 0;
    virtual std::string get_name() const                                                                      = 0;
    virtual std::ostream& stream(std::ostream& os) const                                                      = 0;
    virtual UserDefinedStatePartial divide_by_time(const Time& divisor) const                                 = 0;
};

template <typename T>
struct UserDefinedStateInner final : public UserDefinedStateInnerBase {

    UserDefinedStateInner()                                        = default;
    UserDefinedStateInner(const UserDefinedStateInner&)            = delete;
    UserDefinedStateInner(UserDefinedStateInner&&)                 = delete;
    UserDefinedStateInner& operator=(const UserDefinedStateInner&) = delete;
    UserDefinedStateInner& operator=(UserDefinedStateInner&&)      = delete;

    explicit UserDefinedStateInner(const T& x) :
        _value(x)
    {
    }

    explicit UserDefinedStateInner(T&& x) :
        _value(std::move(x))
    {
    }

    std::vector<double> force_to_double_vector() const final { return _value.force_to_double_vector(); }

    void from_double_vector(const std::vector<double>& vec) final { from_double_vector_impl(_value, vec); }

    std::unique_ptr<UserDefinedStateInnerBase> add(const UserDefinedStateInnerBase& other) const final
    {
        const auto& rhs = cast_other(other);
        return std::make_unique<UserDefinedStateInner>(_value + rhs);
    }

    std::unique_ptr<UserDefinedStateInnerBase> subtract(const UserDefinedStateInnerBase& other) const final
    {
        const auto& rhs = cast_other(other);
        return std::make_unique<UserDefinedStateInner>(_value - rhs);
    }

    std::unique_ptr<UserDefinedStateInnerBase> multiply(const Unitless& scalar) const final
    {
        return std::make_unique<UserDefinedStateInner>(_value * scalar);
    }

    std::unique_ptr<UserDefinedStateInnerBase> divide(const Unitless& scalar) const final
    {
        return std::make_unique<UserDefinedStateInner>(_value / scalar);
    }

    void inplace_add(const UserDefinedStateInnerBase& other) final { _value += cast_other(other); }
    void inplace_subtract(const UserDefinedStateInnerBase& other) final { _value -= cast_other(other); }
    void inplace_multiply(const Unitless& scalar) final { _value *= scalar; }
    void inplace_divide(const Unitless& scalar) final { _value /= scalar; }

    bool equals(const UserDefinedStateInnerBase& other) const final
    {
        if (other.type() != typeid(T)) { return false; }
        return _value == cast_other(other);
    }

    std::unique_ptr<UserDefinedStateInnerBase> clone() const final
    {
        return std::make_unique<UserDefinedStateInner>(_value);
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

    UserDefinedStatePartial divide_by_time(const Time& divisor) const final;

    template <typename U>
    static UserDefinedStatePartial divide_by_time_impl(const U& value, const Time& divisor)
        requires requires { value / divisor; };

    template <typename U>
    static UserDefinedStatePartial divide_by_time_impl(const U& value, const Time& divisor);

    template <typename U>
        requires(HasMutatingFromDoubleVector<U>)
    static void from_double_vector_impl(U& value, const std::vector<double>& vec)
    {
        value.from_double_vector(vec);
    }

    template <typename U>
        requires(!HasMutatingFromDoubleVector<U> && HasStaticFromDoubleVector<U>)
    static void from_double_vector_impl(U& value, const std::vector<double>& vec)
    {
        value = U::from_double_vector(vec);
    }

    template <typename U>
        requires(!HasMutatingFromDoubleVector<U> && !HasStaticFromDoubleVector<U>)
    static void from_double_vector_impl(U& value, const std::vector<double>& vec)
    {
        throw std::runtime_error("User-defined state does not support construction from a double vector.");
    }

    template <typename U>
        requires(!HasGetName<U>)
    static std::string get_name_impl(const U&)
    {
        return "UserDefinedState";
    }

    template <typename U>
        requires(HasGetName<U>)
    static std::string get_name_impl(const U& value)
    {
        return value.get_name();
    }

    const T& cast_other(const UserDefinedStateInnerBase& other) const
    {
        if (other.type() != typeid(T)) {
            throw std::runtime_error("Cannot operate on UserDefinedState instances of different concrete types.");
        }
        return static_cast<const UserDefinedStateInner<T>&>(other)._value;
    }

    T _value;
};

struct NullUserDefinedState {
    std::vector<double> force_to_double_vector() const { return {}; }
    void from_double_vector(const std::vector<double>&) {}
    NullUserDefinedState operator+(const NullUserDefinedState&) const { return {}; }
    NullUserDefinedState& operator+=(const NullUserDefinedState&) { return *this; }
    NullUserDefinedState operator-(const NullUserDefinedState&) const { return {}; }
    NullUserDefinedState& operator-=(const NullUserDefinedState&) { return *this; }
    NullUserDefinedState operator*(const Unitless&) const { return {}; }
    NullUserDefinedState& operator*=(const Unitless&) { return *this; }
    NullUserDefinedState operator/(const Unitless&) const { return {}; }
    NullUserDefinedState& operator/=(const Unitless&) { return *this; }
    bool operator==(const NullUserDefinedState&) const { return true; }
    std::string get_name() const { return "NullUserDefinedState"; }
    friend std::ostream& operator<<(std::ostream& os, const NullUserDefinedState&)
    {
        os << "NullUserDefinedState";
        return os;
    }
};

} // namespace detail

class UserDefinedState;

template <typename T>
concept IsGenericallyConstructableUserDefinedState = requires(T) {
    requires !std::is_same<UserDefinedState, remove_cv_ref<T>>::value;
    requires IsUserDefinedStateType<remove_cv_ref<T>>;
};

class UserDefinedState {

    friend std::ostream& operator<<(std::ostream& os, const UserDefinedState& state) { return state.ptr()->stream(os); }

  public:
    UserDefinedState() :
        UserDefinedState(detail::NullUserDefinedState{})
    {
    }

  private:
    void generic_ctor_impl() {}

  public:
    template <IsGenericallyConstructableUserDefinedState T>
    explicit UserDefinedState(T&& x) :
        _ptr(std::make_unique<detail::UserDefinedStateInner<remove_cv_ref<T>>>(std::forward<T>(x)))
    {
        generic_ctor_impl();
    }

    UserDefinedState(const UserDefinedState& other) :
        _ptr(other._ptr->clone())
    {
    }

    UserDefinedState(UserDefinedState&& other) noexcept = default;

    UserDefinedState& operator=(UserDefinedState&& other) noexcept = default;

    UserDefinedState& operator=(const UserDefinedState& other)
    {
        if (this != &other) { _ptr = other._ptr->clone(); }
        return *this;
    }

    template <IsGenericallyConstructableUserDefinedState T>
    UserDefinedState& operator=(T&& x)
    {
        return (*this) = UserDefinedState(std::forward<T>(x));
    }

    template <IsGenericallyConstructableUserDefinedState T>
    const T* extract() const noexcept
    {
        auto p = static_cast<const detail::UserDefinedStateInner<T>*>(ptr());
        return ptr()->type() == typeid(T) ? &(p->_value) : nullptr;
    }

    template <IsGenericallyConstructableUserDefinedState T>
    T* extract_mutable_reference() noexcept
    {
        auto p = static_cast<detail::UserDefinedStateInner<T>*>(ptr());
        return ptr()->type() == typeid(T) ? &(p->_value) : nullptr;
    }

    std::vector<double> force_to_double_vector() const { return ptr()->force_to_double_vector(); }

    UserDefinedState& from_double_vector(const std::vector<double>& vec)
    {
        ptr()->from_double_vector(vec);
        return *this;
    }

    UserDefinedState operator+(const UserDefinedState& other) const
    {
        return UserDefinedState(ptr()->add(*other.ptr()));
    }

    UserDefinedState& operator+=(const UserDefinedState& other)
    {
        ptr()->inplace_add(*other.ptr());
        return *this;
    }

    UserDefinedState operator-(const UserDefinedState& other) const
    {
        return UserDefinedState(ptr()->subtract(*other.ptr()));
    }

    UserDefinedState& operator-=(const UserDefinedState& other)
    {
        ptr()->inplace_subtract(*other.ptr());
        return *this;
    }

    UserDefinedState operator*(const Unitless& scalar) const { return UserDefinedState(ptr()->multiply(scalar)); }

    UserDefinedState& operator*=(const Unitless& scalar)
    {
        ptr()->inplace_multiply(scalar);
        return *this;
    }

    UserDefinedState operator/(const Unitless& scalar) const { return UserDefinedState(ptr()->divide(scalar)); }

    UserDefinedStatePartial operator/(const Time& divisor) const;

    UserDefinedState& operator/=(const Unitless& scalar)
    {
        ptr()->inplace_divide(scalar);
        return *this;
    }

    bool operator==(const UserDefinedState& other) const { return ptr()->equals(*other.ptr()); }

    std::string get_name() const { return ptr()->get_name(); }

    const void* get_ptr() const { return ptr()->get_ptr(); }

    void* get_ptr() { return ptr()->get_ptr(); }

  private:
    explicit UserDefinedState(std::unique_ptr<detail::UserDefinedStateInnerBase>&& ptr) :
        _ptr(std::move(ptr))
    {
    }

    std::unique_ptr<detail::UserDefinedStateInnerBase> _ptr; 

    detail::UserDefinedStateInnerBase const* ptr() const
    {
        assert(_ptr.get() != nullptr);
        return _ptr.get();
    }

    detail::UserDefinedStateInnerBase* ptr()
    {
        assert(_ptr.get() != nullptr);
        return _ptr.get();
    }
};

} // namespace astro
} // namespace astrea

#include <astro/state/UserDefinedStatePartial.hpp>
```


