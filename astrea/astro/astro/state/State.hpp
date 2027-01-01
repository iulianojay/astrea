/**
 * @file State.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Class representing the state of an astronomical object
 * @date 2025-08-02
 *
 * @copyright Copyright (c) 2025-2026 Jay Iuliano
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

#include "dynamics/StateTransitionMatrix.hpp"
#include <iosfwd>
#include <optional>

#include <astro/frames/definitions/dynamic_frames/tags.hpp>
#include <astro/state/UserDefinedState.hpp>
#include <astro/state/attitude/Attitude.hpp>
#include <astro/state/attitude/Quaternion.hpp>
#include <astro/state/dynamics.hpp>
#include <astro/state/orbital_elements/OrbitalElements.hpp>
#include <astro/systems/celestial_body_utilities.hpp>
#include <astro/systems/system_utilities.hpp>
#include <astro/time/Date.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {

/**
 * @brief Class representing the state of an astronomical object.
 * This class encapsulates the orbital elements, epoch, and the astrodynamics system
 * that the state belongs to. It also optionally includes the attitude of the object as a quaternion.
 */
class State {

    friend std::ostream& operator<<(std::ostream& os, const State& state);
    friend class Integrator;
    friend class StateTransitionMatrix;

  public:
    /**
     * @brief Default constructor for State.
     */
    State() = default;

    /**
     * @brief Constructs a State with given orbital elements, epoch, and astrodynamics system.
     *
     * @param elements The orbital elements of the state.
     * @param epoch The epoch of the state.
     * @param attitude The attitude of the state, represented as a quaternion.
     */
    State(
        const OrbitalElements& elements,
        const Date& epoch,
        const std::optional<Attitude>& attitude                 = std::nullopt,
        const std::optional<UserDefinedState>& userDefinedState = std::nullopt,
        const std::optional<Covariance>& covariance             = std::nullopt,
        const std::optional<StateTransitionMatrix>& stm         = std::nullopt
    ) :
        _elements(elements),
        _epoch(epoch),
        _attitude(attitude),
        _userDefinedState(userDefinedState),
        _covariance(covariance),
        _stm(stm)
    {
    }

    /**
     * @brief Constructs a State from a Cartesian in any frame, converting it to the primary frame.
     *
     * @tparam T The type of the element set.
     * @param elements Cartesian elements in an arbitrary inertial frame.
     * @param epoch The epoch of the state.
     * @param attitude The attitude of the state.
     */
    template <IsOrbitalElements T>
    State(
        const T& elements,
        const Date& epoch,
        const std::optional<Attitude>& attitude                 = std::nullopt,
        const std::optional<UserDefinedState>& userDefinedState = std::nullopt,
        const std::optional<Covariance>& covariance             = std::nullopt,
        const std::optional<StateTransitionMatrix>& stm         = std::nullopt
    ) :
        _elements(elements.template in_frame<frames::primary>(epoch, astrea::astro::get_mu<T::frame.origin>())),
        _epoch(epoch),
        _attitude(attitude),
        _userDefinedState(userDefinedState),
        _covariance(covariance),
        _stm(stm)
    {
    }

    /**
     * @brief Constructs a State from a StateHistory object.
     *
     * @param history The StateHistory object to construct the State from.
     *
     * @note This only works if the StateHistory contains exactly one state.
     */
    State(const StateHistory& history);

    /**
     * @brief Checks if two State objects are equal.
     *
     * @param other The other State object to compare with.
     * @return true if the two states are equal (same elements and epoch),
     * @return false otherwise.
     */
    bool operator==(const State& other) const;

    /**
     * @brief Gets the orbital elements of the state.
     *
     * @return const OrbitalElements& Reference to the orbital elements of the state.
     */
    const OrbitalElements& get_elements() const { return _elements; }

    /**
     * @brief Get the attitude of the state.
     *
     * @return std::optional<Attitude> The attitude of the state.
     */
    const std::optional<Attitude>& get_attitude() const { return _attitude; }

    /**
     * @brief Gets the epoch of the state.
     *
     * @return const Date& Reference to the epoch of the state.
     */
    const Date& get_epoch() const { return _epoch; }

    /**
     * @brief Gets the optional user-defined state payload.
     *
     * @return const std::optional<UserDefinedState>& The optional user-defined payload.
     */
    const std::optional<UserDefinedState>& get_user_defined_state() const { return _userDefinedState; }

    /**
     * @brief Gets the optional state transition matrix (STM) of the state.
     *
     * @return const std::optional<StateTransitionMatrix>& The optional STM.
     */
    const std::optional<StateTransitionMatrix>& get_stm() const { return _stm; }

    /**
     * @brief Gets the optional covariance matrix of the state.
     *
     * @return const std::optional<Covariance>& The optional covariance matrix.
     */
    const std::optional<Covariance>& get_covariance() const { return _covariance; }

    /**
     * @brief Gets the gravitational parameter (mu) derived from the origin of the current elements' frame.
     *
     * @return GravParam The gravitational parameter of the central body.
     */
    GravParam get_mu() const
    {
        return std::visit(
            []<typename ElemT>(const ElemT&) -> GravParam {
                return astrea::astro::get_mu<decltype(ElemT::frame)::origin>();
            },
            _elements.extract()
        );
    }

    /**
     * @brief Converts the orbital elements to a different type.
     *
     * @tparam T The type to convert the orbital elements to.
     */
    template <IsOrbitalElements T>
    void convert_to_set()
    {
        _elements.convert_to_set<T>(_epoch, get_mu());
    }

    /**
     * @brief Converts the orbital elements to a different type based on index.
     *
     * @param idx The index of the orbital element type to convert to.
     */
    State& convert_to_set(const std::size_t idx)
    {
        _elements.convert_to_set(idx, _epoch, get_mu());
        return *this;
    }

    /**
     * @brief Converts the state to a different type of orbital elements based on index.
     *
     * @param idx The index of the orbital element type to convert to.
     * @return State A new State object with the converted orbital elements.
     */
    State convert_to_set(const std::size_t idx) const
    {
        State newState = *this;
        newState._elements.convert_to_set(idx, _epoch, get_mu());
        return newState;
    }

    /**
     * @brief Converts the state to a different type of orbital elements.
     *
     * @tparam T The type to convert the state to.
     * @return State A new State object with the converted orbital elements.
     */
    template <IsOrbitalElements T>
    State convert_to_set() const
    {
        return { in_element_set<T>(), _epoch, _attitude, _userDefinedState, _covariance, _stm };
    }

    /**
     * @brief Converts the current orbital elements to a specified orbital elements type.
     *
     * The state is stored in the primary frame. When T is in another frame, the elements are
     * converted through Cartesian<primary> -> Cartesian<T::frame> -> T, so the result is always
     * in exactly T::frame. (OrbitalElements::in_element_set deliberately does not change frames.)
     *
     * @tparam T The orbital elements type, in any frame, to convert to.
     * @return The converted orbital elements.
     */
    template <IsOrbitalElements T>
    T in_element_set() const
    {
        if constexpr (equivalent(T::frame, frames::primary) || equivalent(T::frame, frames::primary_fixed)) {
            return _elements.template in_element_set<T>(_epoch, get_mu());
        }
        else {
            const auto cartesianPrimary = _elements.template in_element_set<Cartesian<frames::primary>>(_epoch, get_mu());
            const auto cartesianTarget = cartesianPrimary.template in_frame<T::frame>(_epoch);
            return T(cartesianTarget, get_mu());
        }
    }

    /**
     * @brief Gets the position vector from the state.
     *
     * @return RadiusVector<frames::primary> The position vector of the state.
     */
    RadiusVector<frames::primary> get_position() const
    {
        return in_element_set<Cartesian<frames::primary>>().get_position();
    }

    /**
     * @brief Gets the position vector in a specified frame from the state.
     *
     * @tparam _frame_ The frame to get the position vector in.
     * @return RadiusVector<_frame_> The position vector of the state in the specified frame.
     */
    template <IsFrame auto _frame_>
    RadiusVector<_frame_> get_position_in_frame() const
    {
        return get_position().template in_frame<_frame_>(_epoch);
    }

    /**
     * @brief Gets the velocity vector from the state.
     *
     * @return VelocityVector<frames::primary> The velocity vector of the state.
     */
    VelocityVector<frames::primary> get_velocity() const
    {
        return in_element_set<Cartesian<frames::primary>>().get_velocity();
    }

    /**
     * @brief Gets the velocity vector in a specified frame from the state.
     *
     * @tparam _frame_ The frame to get the velocity vector in.
     * @return VelocityVector<_frame_> The velocity vector of the state in the specified frame.
     */
    template <IsFrame auto _frame_>
    VelocityVector<_frame_> get_velocity_in_frame(const Date& date) const
    {
        return get_velocity().template in_frame<_frame_>(date);
    }

    /**
     * @brief Sets the orbital elements of the state.
     *
     * @param elements The new orbital elements to set.
     */
    template <IsOrbitalElements T>
    void set_elements(const T& elements, const bool convertToOriginal = false)
    {
        std::size_t originalIndex = _elements.index();
        _elements                 = elements;
        if (convertToOriginal) { _elements.convert_to_set(originalIndex, _epoch, get_mu()); }
    }

    /**
     * @brief Sets the attitude of the state.
     *
     * @param attitude The new attitude to set.
     */
    void set_attitude(const Attitude& attitude) { _attitude = attitude; }

    /**
     * @brief Sets the epoch of the state.
     *
     * @param epoch The new epoch to set.
     */
    void set_epoch(const Date& epoch) { _epoch = epoch; }

    /**
     * @brief Sets the user-defined state payload.
     *
     * @param userDefinedState The user-defined payload to set.
     */
    void set_user_defined_state(const UserDefinedState& userDefinedState) { _userDefinedState = userDefinedState; }

    /**
     * @brief Sets the state transition matrix (STM) of the state.
     *
     * @param stm The state transition matrix to set.
     */
    void set_stm(const StateTransitionMatrix& stm) { _stm = stm; }

    /**
     * @brief Sets the covariance matrix of the state.
     *
     * @param covariance The covariance matrix to set.
     */
    void set_covariance(const Covariance& covariance) { _covariance = covariance; }

    /**
     * @brief Checks if the state has an attitude.
     *
     * @return true if the state has an attitude, false otherwise.
     */
    bool has_attitude() const { return _attitude.has_value(); }

    /**
     * @brief Checks if the state has a user-defined state.
     *
     * @return true if the state has a user-defined state, false otherwise.
     */
    bool has_user_defined_state() const { return _userDefinedState.has_value(); }

    /**
     * @brief Checks if the state has a state transition matrix (STM).
     *
     * @return true if the state has an STM, false otherwise.
     */
    bool has_stm() const { return _stm.has_value(); }

    /**
     * @brief Checks if the state has a covariance matrix.
     *
     * @return true if the state has a covariance matrix, false otherwise.
     */
    bool has_covariance() const { return _covariance.has_value(); }

    /**
     * @brief Interpolates the state to a target time using linear interpolation.
     *
     * @param thisTime The current time of the state.
     * @param otherTime The time of the other state to interpolate with.
     * @param other The other state to interpolate with.
     * @param targetTime The target time to interpolate to.
     * @return State The interpolated state at the target time.
     */
    State interpolate(const Time& thisTime, const Time& otherTime, const State& other, const Time& targetTime) const;

    /**
     * @brief Initializes the state transition matrix (STM) to the identity matrix.
     */
    void initialize_stm() { _stm = StateTransitionMatrix::identity(*this); }

  private:
    OrbitalElements _elements; //!< The orbital elements of the state, defining the shape and attitude of the orbit.
    Date _epoch; //!< The epoch of the state, representing the time at which the orbital elements are defined.
    std::optional<Attitude> _attitude;                 //!< The attitude of the state, represented as a quaternion.
    std::optional<UserDefinedState> _userDefinedState; //!< Optional user-defined state payload.
    std::optional<Covariance> _covariance;             //!< Optional covariance matrix of the state.
    std::optional<StateTransitionMatrix> _stm;         //!< Optional state transition matrix (STM) if propagating STM.

    /**
     * @brief Converts the State to a vector of Unitless values.
     *
     * @return std::vector<Unitless> Vector containing the orbital elements as unitless values.
     */
    std::vector<double> force_to_double_vector() const
    {
        auto retval = _elements.force_to_double_vector();
        if (_attitude.has_value()) {
            const auto& attitudeVector = _attitude->force_to_double_vector();
            retval.insert(retval.end(), attitudeVector.begin(), attitudeVector.end());
        }
        if (_userDefinedState.has_value()) {
            const auto& userDefinedVector = _userDefinedState->force_to_double_vector();
            retval.insert(retval.end(), userDefinedVector.begin(), userDefinedVector.end());
        }
        if (_covariance.has_value()) {
            const auto& covarianceVector = _covariance->force_to_double_vector();
            retval.insert(retval.end(), covarianceVector.begin(), covarianceVector.end());
        }
        return retval;
    }

    /**
     * @brief Adds two State objects together.
     *
     * @param other The other State object to add.
     * @return State The resulting State after addition.
     */
    State operator+(const State& other) const;

    /**
     * @brief Adds another State object to this State object in place.
     *
     * @param other The other State object to add.
     * @return Reference to the current State object after addition.
     */
    State& operator+=(const State& other);

    /**
     * @brief Subtracts another State object from this State object.
     *
     * @param other The other State object to subtract.
     * @return State The resulting State after subtraction.
     */
    State operator-(const State& other) const;

    /**
     * @brief Subtracts another State object from this State object in place.
     *
     * @param other The other State object to subtract.
     * @return Reference to the current State object after subtraction.
     */
    State& operator-=(const State& other);

    /**
     * @brief Multiplies the State by a scalar.
     *
     * @param scalar The scalar to multiply with.
     * @return State The resulting State after multiplication.
     */
    State operator*(const Unitless& scalar) const;

    /**
     * @brief Multiplies the State by a scalar in place.
     *
     * @param scalar The scalar to multiply with.
     * @return Reference to the current State object after multiplication.
     */
    State& operator*=(const Unitless& scalar);

    /**
     * @brief Divides the State by a scalar.
     *
     * @param scalar The scalar to divide by.
     * @return State The resulting State after division.
     */
    State operator/(const Unitless& scalar) const;

    /**
     * @brief Divides the State by a scalar in place.
     *
     * @param scalar The scalar to divide by.
     * @return Reference to the current State object after division.
     */
    State& operator/=(const Unitless& scalar);

    /**
     * @brief Divides the State by a Time to get a StatePartial.
     *
     * @param divisor The Time to divide by.
     * @return StatePartial The resulting StatePartial after division.
     */
    StatePartial operator/(const Time& divisor) const;
};

class StatePartial {

  public:
    /**
     * @brief Default constructor for StatePartial.
     */
    StatePartial() = default;

    /**
     * @brief Constructs a StatePartial with given orbital element partials and astrodynamics system.
     *
     * @param epoch The epoch of the state.
     * @param sys The astrodynamics system associated with the state.
     * @param elementPartials The orbital element partials of the state.
     * @param attitudePartial The attitude partial of the state, represented as a quaternion derivative.
     * @param userDefinedStatePartial The user-defined state partial of the state.
     */
    StatePartial(
        const Date& epoch,
        const OrbitalElementPartials& elementPartials,
        const std::optional<AttitudePartials>& attitudePartial                = std::nullopt,
        const std::optional<UserDefinedStatePartial>& userDefinedStatePartial = std::nullopt,
        const std::optional<CovarianceRate>& covarianceRate                   = std::nullopt,
        const std::optional<StateTransitionMatrixRate>& stmRate               = std::nullopt
    ) :
        _epoch(epoch),
        _elementPartials(elementPartials),
        _attitudePartial(attitudePartial),
        _userDefinedStatePartial(userDefinedStatePartial),
        _covarianceRate(covarianceRate),
        _stmRate(stmRate)
    {
    }

    /**
     * @brief Multiplies the StatePartial by a time to get a State.
     *
     * @param time The time to multiply with.
     * @return State The resulting State after multiplication.
     */
    State operator*(const Time& time) const;

    /**
     * @brief Gets the epoch of the state partial.
     *
     * @return const Date& Reference to the epoch of the state partial.
     */
    const Date& get_epoch() const { return _epoch; }

    /**
     * @brief Gets the orbital element partials of the state partial.
     *
     * @return const OrbitalElementPartials& Reference to the orbital element partials of the state partial.
     */
    const OrbitalElementPartials& get_element_partials() const { return _elementPartials; }

    /**
     * @brief Gets the attitude partial of the state partial.
     *
     * @return const std::optional<AttitudePartials>& The optional attitude partial of the state partial.
     */
    const std::optional<AttitudePartials>& get_attitude_partial() const { return _attitudePartial; }

    /**
     * @brief Gets the user-defined state partial of the state partial.
     *
     * @return const std::optional<UserDefinedStatePartial>& The optional user-defined state partial of the state partial.
     */
    const std::optional<UserDefinedStatePartial>& get_user_defined_state_partial() const
    {
        return _userDefinedStatePartial;
    }

    /**
     * @brief Gets the state transition matrix rate (STM rate) of the state partial.
     *
     * @return const std::optional<StateTransitionMatrixRate>& The optional STM rate of the state partial.
     */
    const std::optional<StateTransitionMatrixRate>& get_stm_rate() const { return _stmRate; }

    /**
     * @brief Gets the covariance rate of the state partial.
     *
     * @return const std::optional<CovarianceRate>& The optional covariance rate of the state partial.
     */
    const std::optional<CovarianceRate>& get_covariance_rate() const { return _covarianceRate; }

    /**
     * @brief Converts the State to a vector of Unitless values.
     *
     * @return std::vector<Unitless> Vector containing the orbital element partials and attitude partials as unitless values.
     */
    std::vector<double> force_to_double_vector() const
    {
        auto retval = _elementPartials.force_to_double_vector();
        if (_attitudePartial.has_value()) {
            const auto& attitudeVector = _attitudePartial->force_to_double_vector();
            retval.insert(retval.end(), attitudeVector.begin(), attitudeVector.end());
        }
        if (_userDefinedStatePartial.has_value()) {
            const auto& userDefinedVector = _userDefinedStatePartial->force_to_double_vector();
            retval.insert(retval.end(), userDefinedVector.begin(), userDefinedVector.end());
        }
        if (_stmRate.has_value()) {
            const auto& stmRateVector = _stmRate->force_to_double_vector();
            retval.insert(retval.end(), stmRateVector.begin(), stmRateVector.end());
        }
        if (_covarianceRate.has_value()) {
            const auto& covarianceRateVector = _covarianceRate->force_to_double_vector();
            retval.insert(retval.end(), covarianceRateVector.begin(), covarianceRateVector.end());
        }
        return retval;
    }

  private:
    Date _epoch; //!< The epoch of the state partial, representing the time at which the orbital elements are defined.
    OrbitalElementPartials _elementPartials; //!< The orbital element partials of the state, defining the shape and attitude of the orbit.
    std::optional<AttitudePartials> _attitudePartial; //!< The attitude partial of the state, represented as a quaternion derivative.
    std::optional<UserDefinedStatePartial> _userDefinedStatePartial; //!< The user-defined state partial of the state.
    std::optional<CovarianceRate> _covarianceRate; //!< Optional covariance rate if propagating covariance.
    std::optional<StateTransitionMatrixRate> _stmRate; //!< Optional state transition matrix rate (STM rate) if propagating STM.
};

} // namespace astro
} // namespace astrea