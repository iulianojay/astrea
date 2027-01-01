/**
 * @file StateEstimator.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Header file for the StateEstimator module
 * @date 2026-06-01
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

#include <cassert>
#include <concepts>
#include <memory>
#include <type_traits>
#include <typeinfo>
#include <utility>

#include <astro/astro.fwd.hpp>
#include <astro/estimation/ObservationModel.hpp>
#include <astro/platforms/Vehicle.hpp>
#include <astro/state/StateHistory.hpp>
#include <astro/types/type_traits.hpp>

namespace astrea {
namespace astro {

template <typename T>
concept HasEstimate =
    requires(const T estimator, const State& initialState, const StateHistory& measurements, Integrator& integrator, Vehicle vehicle, const ObservationModel& observationModel) {
        {
            estimator.estimate(initialState, measurements, integrator, vehicle, observationModel)
        } -> std::same_as<StateHistory>;
    };

template <typename T>
concept IsUserDefinedStateEstimator = requires(T) {
    std::is_same<T, remove_cv_ref<T>>::value;
    std::is_default_constructible<T>::value;
    std::is_copy_constructible<T>::value;
    std::is_move_constructible<T>::value;
    std::is_destructible<T>::value;
    requires HasEstimate<T>;
};

class StateEstimator;

template <typename T>
concept IsGenericallyConstructableStateEstimator = requires(T) {
    requires !std::is_same<StateEstimator, remove_cv_ref<T>>::value;
    requires IsUserDefinedStateEstimator<T>;
};

namespace detail {

struct NullStateEstimator {
    StateHistory estimate(const State&, const StateHistory& measurements, Integrator&, Vehicle, const ObservationModel&) const
    {
        return measurements;
    }
};

struct StateEstimatorInnerBase {
    virtual ~StateEstimatorInnerBase() {}

    virtual StateHistory estimate(
        const State& initialState,
        const StateHistory& measurements,
        Integrator& integrator,
        Vehicle vehicle,
        const ObservationModel& observationModel = ObservationModel{}
    ) const                                                        = 0;
    virtual std::unique_ptr<StateEstimatorInnerBase> clone() const = 0;
    virtual const void* get_ptr() const                            = 0;
    virtual void* get_ptr()                                        = 0;
    virtual const std::type_info& type() const                     = 0;
};

template <typename T>
struct StateEstimatorInner final : public StateEstimatorInnerBase {

    StateEstimatorInner() = default;

    StateEstimatorInner(const StateEstimatorInner&) = delete;
    StateEstimatorInner(StateEstimatorInner&&)      = delete;

    StateEstimatorInner& operator=(const StateEstimatorInner&) = delete;
    StateEstimatorInner& operator=(StateEstimatorInner&&)      = delete;

    explicit StateEstimatorInner(const T& x) :
        _value(x)
    {
    }

    explicit StateEstimatorInner(T&& x) :
        _value(std::move(x))
    {
    }

    StateHistory estimate(
        const State& initialState,
        const StateHistory& measurements,
        Integrator& integrator,
        Vehicle vehicle,
        const ObservationModel& observationModel = ObservationModel{}
    ) const final
    {
        return _value.estimate(initialState, measurements, integrator, vehicle, observationModel);
    }

    std::unique_ptr<StateEstimatorInnerBase> clone() const final
    {
        return std::make_unique<StateEstimatorInner>(_value);
    }

    const void* get_ptr() const final { return &_value; }
    void* get_ptr() final { return &_value; }

    const std::type_info& type() const final { return typeid(T); }

    T _value;
};

} // namespace detail

class StateEstimator {

  public:
    StateEstimator();

  private:
    void generic_ctor_impl();

  public:
    template <IsGenericallyConstructableStateEstimator T>
    explicit StateEstimator(T&& x) :
        _ptr(std::make_unique<detail::StateEstimatorInner<remove_cv_ref<T>>>(std::forward<T>(x)))
    {
        generic_ctor_impl();
    }

    StateEstimator(const StateEstimator&);
    StateEstimator(StateEstimator&&) noexcept;

    StateEstimator& operator=(StateEstimator&&) noexcept;
    StateEstimator& operator=(const StateEstimator&);

    template <IsGenericallyConstructableStateEstimator T>
    StateEstimator& operator=(T&& x)
    {
        return (*this) = StateEstimator(std::forward<T>(x));
    }

    template <IsGenericallyConstructableStateEstimator T>
    const T* extract() const noexcept
    {
        auto p = static_cast<const detail::StateEstimatorInner<T>*>(ptr());
        return ptr()->type() == typeid(T) ? &(p->_value) : nullptr;
    }

    template <IsGenericallyConstructableStateEstimator T>
    T* extract_mutable_reference() noexcept
    {
        auto p = static_cast<detail::StateEstimatorInner<T>*>(ptr());
        return ptr()->type() == typeid(T) ? &(p->_value) : nullptr;
    }

    StateHistory estimate(
        const State& initialState,
        const StateHistory& measurements,
        Integrator& integrator,
        Vehicle vehicle,
        const ObservationModel& observationModel = ObservationModel{}
    ) const
    {
        return ptr()->estimate(initialState, measurements, integrator, vehicle, observationModel);
    }

    const void* get_ptr() const;
    void* get_ptr();

  private:
    std::unique_ptr<detail::StateEstimatorInnerBase> _ptr;

    detail::StateEstimatorInnerBase const* ptr() const
    {
        assert(_ptr.get() != nullptr);
        return _ptr.get();
    }

    detail::StateEstimatorInnerBase* ptr()
    {
        assert(_ptr.get() != nullptr);
        return _ptr.get();
    }
};

inline StateEstimator::StateEstimator() :
    StateEstimator(detail::NullStateEstimator{})
{
}

inline StateEstimator::StateEstimator(const StateEstimator& other) :
    _ptr(other._ptr->clone())
{
}

inline StateEstimator::StateEstimator(StateEstimator&& other) noexcept :
    _ptr(std::move(other._ptr))
{
}

inline void StateEstimator::generic_ctor_impl() {}

inline StateEstimator& StateEstimator::operator=(StateEstimator&& other) noexcept
{
    if (this != &other) { _ptr = std::move(other._ptr); }
    return *this;
}

inline StateEstimator& StateEstimator::operator=(const StateEstimator& other) { return *this = StateEstimator(other); }

inline const void* StateEstimator::get_ptr() const { return ptr()->get_ptr(); }
inline void* StateEstimator::get_ptr() { return ptr()->get_ptr(); }

} // namespace astro
} // namespace astrea