

# File State.cpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**State.cpp**](State_8cpp.md)

[Go to the documentation of this file](State_8cpp.md)


```C++
/*
 * The GNU Lesser General Public License (LGPL)
 *
 * Copyright (c) 2025-2026 Jay Iuliano
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 */

#include <astro/state/State.hpp>

#include <iostream>

#include <astro/state/StateHistory.hpp>

namespace astrea {
namespace astro {

std::ostream& operator<<(std::ostream& os, const State& state)
{
    os << state.get_epoch() << ", " << state.get_elements();
    if (state.has_attitude()) { os << ", " << state.get_attitude().value(); }
    if (state.has_user_defined_state()) { os << ", " << state.get_user_defined_state().value(); }
    return os;
}

State::State(const StateHistory& history)
{
    if (history.size() != 1) {
        throw std::runtime_error("StateHistory must contain exactly one state to construct a State.");
    }
    *this = history.first();
}


State State::from_double_vector(const std::vector<double>& vec, const std::size_t idx) const
{
    if (vec.size() == 6) { return State(OrbitalElements::from_double_vector(vec, idx), Date()); }

    const auto elementValues = std::vector<double>(vec.begin(), vec.begin() + 6);

    if (vec.size() == 10) {
        const auto attitudeValues = std::vector<double>(vec.begin() + 6, vec.end());
        return State(OrbitalElements::from_double_vector(elementValues, idx), Date(), Attitude::from_double_vector(attitudeValues));
    }

    const auto attitudeValues = std::vector<double>(vec.begin() + 6, vec.begin() + 10);
    const auto usdValues      = std::vector<double>(vec.begin() + 10, vec.end());
    auto temp                 = _userDefinedState.value();
    return State(OrbitalElements::from_double_vector(elementValues, idx), Date(), Attitude::from_double_vector(attitudeValues), temp.from_double_vector(usdValues));
}

bool State::operator==(const State& other) const
{
    return _epoch == other._epoch && _elements == other._elements && _attitude.has_value() == other._attitude.has_value() &&
           (!_attitude.has_value() || _attitude.value() == other._attitude.value()) &&
           _userDefinedState.has_value() == other._userDefinedState.has_value() &&
           (!_userDefinedState.has_value() || _userDefinedState.value() == other._userDefinedState.value());
}

State State::operator+(const State& other) const
{
    return { _elements + other._elements,
             _epoch,
             _attitude.has_value() && other._attitude.has_value() ?
                 std::optional<Attitude>(_attitude.value() + other._attitude.value()) :
                 std::nullopt,
             _userDefinedState.has_value() && other._userDefinedState.has_value() ?
                 std::optional<UserDefinedState>(_userDefinedState.value() + other._userDefinedState.value()) :
                 std::nullopt };
}

State& State::operator+=(const State& other)
{
    _elements += other._elements;
    if (_attitude.has_value() && other._attitude.has_value()) { _attitude.value() += other._attitude.value(); }
    if (_userDefinedState.has_value() && other._userDefinedState.has_value()) {
        _userDefinedState.value() += other._userDefinedState.value();
    }
    return *this;
}

State State::operator-(const State& other) const
{
    return { _elements - other._elements,
             _epoch,
             _attitude.has_value() && other._attitude.has_value() ?
                 std::optional<Attitude>(_attitude.value() - other._attitude.value()) :
                 std::nullopt,
             _userDefinedState.has_value() && other._userDefinedState.has_value() ?
                 std::optional<UserDefinedState>(_userDefinedState.value() - other._userDefinedState.value()) :
                 std::nullopt };
}

State& State::operator-=(const State& other)
{
    _elements -= other._elements;
    if (_attitude.has_value() && other._attitude.has_value()) { _attitude.value() -= other._attitude.value(); }
    if (_userDefinedState.has_value() && other._userDefinedState.has_value()) {
        _userDefinedState.value() -= other._userDefinedState.value();
    }
    return *this;
}

State State::operator*(const Unitless& scalar) const
{
    return { _elements * scalar,
             _epoch,
             _attitude.has_value() ? std::optional<Attitude>(_attitude.value() * scalar) : std::nullopt,
             _userDefinedState.has_value() ? std::optional<UserDefinedState>(_userDefinedState.value() * scalar) : std::nullopt };
}

State& State::operator*=(const Unitless& scalar)
{
    _elements *= scalar;
    if (_attitude.has_value()) { _attitude.value() *= scalar; }
    if (_userDefinedState.has_value()) { _userDefinedState.value() *= scalar; }
    return *this;
}

State State::operator/(const Unitless& scalar) const
{
    return { _elements / scalar,
             _epoch,
             _attitude.has_value() ? std::optional<Attitude>(_attitude.value() / scalar) : std::nullopt,
             _userDefinedState.has_value() ? std::optional<UserDefinedState>(_userDefinedState.value() / scalar) : std::nullopt };
}

State& State::operator/=(const Unitless& scalar)
{
    _elements /= scalar;
    if (_attitude.has_value()) { _attitude.value() /= scalar; }
    if (_userDefinedState.has_value()) { _userDefinedState.value() /= scalar; }
    return *this;
}

StatePartial State::operator/(const Time& divisor) const
{
    return { _epoch,
             _elements / divisor,
             _attitude.has_value() ? std::optional<AttitudePartials>(_attitude.value() / divisor) : std::nullopt,
             _userDefinedState.has_value() ? std::optional<UserDefinedStatePartial>(_userDefinedState.value() / divisor) :
                                             std::nullopt };
}

State StatePartial::operator*(const Time& time) const
{
    return { _elementPartials * time,
             _epoch + time,
             _attitudePartial.has_value() ? std::optional<Attitude>(_attitudePartial.value() * time) : std::nullopt,
             _userDefinedStatePartial.has_value() ? std::optional<UserDefinedState>(_userDefinedStatePartial.value() * time) :
                                                    std::nullopt };
}

State State::interpolate(const Time& thisTime, const Time& otherTime, const State& other, const Time& targetTime) const
{
    const OrbitalElements interpolatedElements = _elements.interpolate(thisTime, otherTime, other._elements, targetTime);
    std::optional<Attitude> interpolatedAttitude = std::nullopt;
    if (_attitude.has_value() && other._attitude.has_value()) {
        interpolatedAttitude =
            std::optional<Attitude>(_attitude.value().interpolate(thisTime, otherTime, other._attitude.value(), targetTime));
    }
    std::optional<UserDefinedState> interpolatedUserDefinedState = std::nullopt; // TODO: Add interpolation for user-defined state
    // if (_userDefinedState.has_value() && other._userDefinedState.has_value()) {
    //     interpolatedUserDefinedState = std::optional<UserDefinedState>(
    //         _userDefinedState.value().interpolate(thisTime, otherTime, other._userDefinedState.value(), targetTime)
    //     );
    // }
    const Date interpolatedEpoch = _epoch + (targetTime - thisTime);
    return { interpolatedElements, interpolatedEpoch, interpolatedAttitude, interpolatedUserDefinedState };
}

} // namespace astro
} // namespace astrea
```


