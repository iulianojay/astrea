/**
 * @file ObservationModel.hpp
 * @brief Observation-model primitives for estimation workflows.
 */
#pragma once

#include <cassert>
#include <concepts>
#include <memory>
#include <stdexcept>
#include <type_traits>
#include <typeinfo>
#include <utility>

#include <astro/state/orbital_elements/OrbitalElements.hpp>
#include <astro/types/type_traits.hpp>

namespace astrea {
namespace astro {

struct IdentityObservationModel {
    template <typename ElementsT>
    constexpr ElementsT operator()(const ElementsT& elements) const
    {
        return elements;
    }
};

template <typename T>
concept HasObservationCall = requires(const T model, const OrbitalElements& elements) {
    { model(elements) } -> std::same_as<OrbitalElements>;
};

template <typename T>
concept HasObservationMethod = requires(const T model, const OrbitalElements& elements) {
    { model.observe(elements) } -> std::same_as<OrbitalElements>;
};

template <typename T>
concept IsUserDefinedObservationModel = requires(T) {
    std::is_same<T, remove_cv_ref<T>>::value;
    std::is_default_constructible<T>::value;
    std::is_copy_constructible<T>::value;
    std::is_move_constructible<T>::value;
    std::is_destructible<T>::value;
    requires HasObservationCall<T> || HasObservationMethod<T>;
};

class ObservationModel;

template <typename T>
concept IsGenericallyConstructableObservationModel = requires(T) {
    requires !std::is_same_v<ObservationModel, remove_cv_ref<T>>;
    requires IsUserDefinedObservationModel<T>;
};

namespace detail {

struct NullObservationModel {
    OrbitalElements operator()(const OrbitalElements& elements) const { return elements; }
};

struct ObservationModelInnerBase {
    virtual ~ObservationModelInnerBase() {}

    virtual OrbitalElements observe(const OrbitalElements& elements) const = 0;
    virtual std::unique_ptr<ObservationModelInnerBase> clone() const       = 0;
    virtual const void* get_ptr() const                                    = 0;
    virtual void* get_ptr()                                                = 0;
    virtual const std::type_info& type() const                             = 0;
};

template <typename T>
struct ObservationModelInner final : public ObservationModelInnerBase {

    ObservationModelInner() = default;

    ObservationModelInner(const ObservationModelInner&) = delete;
    ObservationModelInner(ObservationModelInner&&)      = delete;

    ObservationModelInner& operator=(const ObservationModelInner&) = delete;
    ObservationModelInner& operator=(ObservationModelInner&&)      = delete;

    explicit ObservationModelInner(const T& x) :
        _value(x)
    {
    }

    explicit ObservationModelInner(T&& x) :
        _value(std::move(x))
    {
    }

    OrbitalElements observe(const OrbitalElements& elements) const final
    {
        if constexpr (HasObservationMethod<T>) { return _value.observe(elements); }
        else {
            return _value(elements);
        }
    }

    std::unique_ptr<ObservationModelInnerBase> clone() const final
    {
        return std::make_unique<ObservationModelInner>(_value);
    }

    const void* get_ptr() const final { return &_value; }
    void* get_ptr() final { return &_value; }

    const std::type_info& type() const final { return typeid(T); }

    T _value;
};

} // namespace detail

class ObservationModel {

  public:
    ObservationModel();

  private:
    void generic_ctor_impl();

  public:
    template <IsGenericallyConstructableObservationModel T>
    explicit ObservationModel(T&& model) :
        _ptr(std::make_unique<detail::ObservationModelInner<remove_cv_ref<T>>>(std::forward<T>(model)))
    {
        generic_ctor_impl();
    }

    ObservationModel(const ObservationModel&);
    ObservationModel(ObservationModel&&) noexcept;

    ObservationModel& operator=(ObservationModel&&) noexcept;
    ObservationModel& operator=(const ObservationModel&);

    template <IsGenericallyConstructableObservationModel T>
    ObservationModel& operator=(T&& model)
    {
        return (*this) = ObservationModel(std::forward<T>(model));
    }

    template <IsGenericallyConstructableObservationModel T>
    const T* extract() const noexcept
    {
        auto p = static_cast<const detail::ObservationModelInner<T>*>(ptr());
        return ptr()->type() == typeid(T) ? &(p->_value) : nullptr;
    }

    template <IsGenericallyConstructableObservationModel T>
    T* extract_mutable_reference() noexcept
    {
        auto p = static_cast<detail::ObservationModelInner<T>*>(ptr());
        return ptr()->type() == typeid(T) ? &(p->_value) : nullptr;
    }

    OrbitalElements observe(const OrbitalElements& elements) const { return ptr()->observe(elements); }

    template <IsOrbitalElements ElementsT>
    ElementsT observe(const ElementsT& elements) const
    {
        const auto observed = observe(OrbitalElements(elements));
        const auto* typed   = std::get_if<ElementsT>(&observed.extract());
        if (typed == nullptr) {
            throw std::runtime_error("Observation model changed element type, which is not supported in this estimator path.");
        }
        return *typed;
    }

    const void* get_ptr() const;
    void* get_ptr();

  private:
    std::unique_ptr<detail::ObservationModelInnerBase> _ptr;

    detail::ObservationModelInnerBase const* ptr() const
    {
        assert(_ptr.get() != nullptr);
        return _ptr.get();
    }

    detail::ObservationModelInnerBase* ptr()
    {
        assert(_ptr.get() != nullptr);
        return _ptr.get();
    }
};

inline ObservationModel::ObservationModel() :
    ObservationModel(detail::NullObservationModel{})
{
}

inline ObservationModel::ObservationModel(const ObservationModel& other) :
    _ptr(other._ptr->clone())
{
}

inline ObservationModel::ObservationModel(ObservationModel&& other) noexcept :
    _ptr(std::move(other._ptr))
{
}

inline void ObservationModel::generic_ctor_impl() {}

inline ObservationModel& ObservationModel::operator=(ObservationModel&& other) noexcept
{
    if (this != &other) { _ptr = std::move(other._ptr); }
    return *this;
}

inline ObservationModel& ObservationModel::operator=(const ObservationModel& other)
{
    return *this = ObservationModel(other);
}

inline const void* ObservationModel::get_ptr() const { return ptr()->get_ptr(); }
inline void* ObservationModel::get_ptr() { return ptr()->get_ptr(); }

} // namespace astro
} // namespace astrea
