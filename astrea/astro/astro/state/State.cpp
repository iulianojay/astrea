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
    if (state.has_attitude()) { os << "," << state.get_attitude().value(); }
    if (state.has_user_defined_state()) { os << ", " << state.get_user_defined_state().value(); }
    if (state.has_covariance()) { os << ",\n" << state.get_covariance().value(); }
    return os;
}

State::State(const StateHistory& history)
{
    if (history.size() != 1) {
        throw std::runtime_error("StateHistory must contain exactly one state to construct a State.");
    }
    *this = history.first();
}

bool State::operator==(const State& other) const
{
    const bool elementsEqual = _elements == other._elements;
    const bool epochEqual    = _epoch == other._epoch;
    const bool attitudeEqual = _attitude.has_value() == other._attitude.has_value() &&
                               (!_attitude.has_value() || _attitude.value() == other._attitude.value());
    const bool udsEqual = _userDefinedState.has_value() == other._userDefinedState.has_value() &&
                          (!_userDefinedState.has_value() || _userDefinedState.value() == other._userDefinedState.value());
    const bool covEqual = _covariance.has_value() == other._covariance.has_value() &&
                          (!_covariance.has_value() || _covariance.value() == other._covariance.value());
    const bool stmEqual =
        _stm.has_value() == other._stm.has_value() && (!_stm.has_value() || _stm.value() == other._stm.value());
    return elementsEqual && epochEqual && attitudeEqual && udsEqual && covEqual && stmEqual;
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
                 std::nullopt,
             _covariance.has_value() && other._covariance.has_value() ?
                 std::optional<Covariance>(_covariance.value() + other._covariance.value()) :
                 std::nullopt,
             _stm.has_value() && other._stm.has_value() ? std::optional<StateTransitionMatrix>(_stm.value() + other._stm.value()) :
                                                          std::nullopt };
}

State& State::operator+=(const State& other)
{
    _elements += other._elements;
    if (_attitude.has_value() && other._attitude.has_value()) { _attitude.value() += other._attitude.value(); }
    if (_userDefinedState.has_value() && other._userDefinedState.has_value()) {
        _userDefinedState.value() += other._userDefinedState.value();
    }
    if (_covariance.has_value() && other._covariance.has_value()) { _covariance.value() += other._covariance.value(); }
    if (_stm.has_value() && other._stm.has_value()) { _stm.value() += other._stm.value(); }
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
                 std::nullopt,
             _covariance.has_value() && other._covariance.has_value() ?
                 std::optional<Covariance>(_covariance.value() - other._covariance.value()) :
                 std::nullopt,
             _stm.has_value() && other._stm.has_value() ? std::optional<StateTransitionMatrix>(_stm.value() - other._stm.value()) :
                                                          std::nullopt };
}

State& State::operator-=(const State& other)
{
    _elements -= other._elements;
    if (_attitude.has_value() && other._attitude.has_value()) { _attitude.value() -= other._attitude.value(); }
    if (_userDefinedState.has_value() && other._userDefinedState.has_value()) {
        _userDefinedState.value() -= other._userDefinedState.value();
    }
    if (_covariance.has_value() && other._covariance.has_value()) { _covariance.value() -= other._covariance.value(); }
    if (_stm.has_value() && other._stm.has_value()) { _stm.value() -= other._stm.value(); }
    return *this;
}

State State::operator*(const Unitless& scalar) const
{
    return { _elements * scalar,
             _epoch,
             _attitude.has_value() ? std::optional<Attitude>(_attitude.value() * scalar) : std::nullopt,
             _userDefinedState.has_value() ? std::optional<UserDefinedState>(_userDefinedState.value() * scalar) : std::nullopt,
             _covariance.has_value() ? std::optional<Covariance>(_covariance.value() * scalar) : std::nullopt,
             _stm.has_value() ? std::optional<StateTransitionMatrix>(_stm.value() * scalar) : std::nullopt };
}

State& State::operator*=(const Unitless& scalar)
{
    _elements *= scalar;
    if (_attitude.has_value()) { _attitude.value() *= scalar; }
    if (_userDefinedState.has_value()) { _userDefinedState.value() *= scalar; }
    if (_covariance.has_value()) { _covariance.value() *= scalar; }
    if (_stm.has_value()) { _stm.value() *= scalar; }
    return *this;
}

State State::operator/(const Unitless& scalar) const
{
    return { _elements / scalar,
             _epoch,
             _attitude.has_value() ? std::optional<Attitude>(_attitude.value() / scalar) : std::nullopt,
             _userDefinedState.has_value() ? std::optional<UserDefinedState>(_userDefinedState.value() / scalar) : std::nullopt,
             _covariance.has_value() ? std::optional<Covariance>(_covariance.value() / scalar) : std::nullopt,
             _stm.has_value() ? std::optional<StateTransitionMatrix>(_stm.value() / scalar) : std::nullopt };
}

State& State::operator/=(const Unitless& scalar)
{
    _elements /= scalar;
    if (_attitude.has_value()) { _attitude.value() /= scalar; }
    if (_userDefinedState.has_value()) { _userDefinedState.value() /= scalar; }
    if (_covariance.has_value()) { _covariance.value() /= scalar; }
    if (_stm.has_value()) { _stm.value() /= scalar; }
    return *this;
}

StatePartial State::operator/(const Time& divisor) const
{
    return { _epoch,
             _elements / divisor,
             _attitude.has_value() ? std::optional<AttitudePartials>(_attitude.value() / divisor) : std::nullopt,
             _userDefinedState.has_value() ? std::optional<UserDefinedStatePartial>(_userDefinedState.value() / divisor) : std::nullopt,
             _covariance.has_value() ? std::optional<CovarianceRate>(_covariance.value() / divisor) : std::nullopt,
             _stm.has_value() ? std::optional<StateTransitionMatrixRate>(_stm.value() / divisor) : std::nullopt };
}

State StatePartial::operator*(const Time& time) const
{
    return { _elementPartials * time,
             _epoch + time,
             _attitudePartial.has_value() ? std::optional<Attitude>(_attitudePartial.value() * time) : std::nullopt,
             _userDefinedStatePartial.has_value() ? std::optional<UserDefinedState>(_userDefinedStatePartial.value() * time) :
                                                    std::nullopt,
             _covarianceRate.has_value() ? std::optional<Covariance>(_covarianceRate.value() * time) : std::nullopt,
             _stmRate.has_value() ? std::optional<StateTransitionMatrix>(_stmRate.value() * time) : std::nullopt };
}

State State::interpolate(const Time& thisTime, const Time& otherTime, const State& other, const Time& targetTime) const
{
    const OrbitalElements interpolatedElements = _elements.interpolate(thisTime, otherTime, other._elements, targetTime);
    const Unitless alpha = (targetTime - thisTime) / (otherTime - thisTime);

    std::optional<Attitude> interpolatedAttitude = std::nullopt;
    if (_attitude.has_value() && other._attitude.has_value()) {
        interpolatedAttitude =
            std::optional<Attitude>(_attitude.value().interpolate(thisTime, otherTime, other._attitude.value(), targetTime));
    }

    std::optional<UserDefinedState> interpolatedUserDefinedState = std::nullopt;
    if (_userDefinedState.has_value() && other._userDefinedState.has_value()) {
        interpolatedUserDefinedState = std::optional<UserDefinedState>(
            _userDefinedState.value() + (other._userDefinedState.value() - _userDefinedState.value()) * alpha
        );
    }

    std::optional<Covariance> interpolatedCovariance = std::nullopt;
    if (_covariance.has_value() && other._covariance.has_value()) {
        interpolatedCovariance =
            std::optional<Covariance>(_covariance.value() + (other._covariance.value() - _covariance.value()) * alpha);
    }

    std::optional<StateTransitionMatrix> interpolatedSTM = std::nullopt;
    if (_stm.has_value() && other._stm.has_value()) {
        interpolatedSTM = std::optional<StateTransitionMatrix>(_stm.value() + (other._stm.value() - _stm.value()) * alpha);
    }

    const Date interpolatedEpoch = _epoch + (targetTime - thisTime);
    return { interpolatedElements,         interpolatedEpoch,      interpolatedAttitude,
             interpolatedUserDefinedState, interpolatedCovariance, interpolatedSTM };
}

} // namespace astro
} // namespace astrea