

# File State.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**State.hpp**](State_8hpp.md)

[Go to the documentation of this file](State_8hpp.md)


```C++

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

class State {

    friend std::ostream& operator<<(std::ostream& os, const State& state);
    friend class Integrator;
    template <class Derived, class Value, class Rate>
    friend class RungeKuttaIntegrator;
    friend class StateTransitionMatrix;

  public:
    State() = default;

    State(
        const OrbitalElements& elements,
        const Date& epoch,
        const std::optional<Attitude>& attitude                 = std::nullopt,
        const std::optional<UserDefinedState>& userDefinedState = std::nullopt,
        const std::optional<Covariance>& covariance             = std::nullopt
    ) :
        _elements(elements),
        _epoch(epoch),
        _attitude(attitude),
        _userDefinedState(userDefinedState),
        _covariance(covariance)
    {
    }

    template <IsOrbitalElements T>
    State(
        const T& elements,
        const Date& epoch,
        const std::optional<Attitude>& attitude                 = std::nullopt,
        const std::optional<UserDefinedState>& userDefinedState = std::nullopt,
        const std::optional<Covariance>& covariance             = std::nullopt
    ) :
        _elements(elements.template in_frame<frames::primary>(epoch, astrea::astro::get_mu<T::frame.origin>())),
        _epoch(epoch),
        _attitude(attitude),
        _userDefinedState(userDefinedState),
        _covariance(covariance)
    {
    }

    State(const StateHistory& history);

    bool operator==(const State& other) const;

    const OrbitalElements& get_elements() const { return _elements; }

    const std::optional<Attitude>& get_attitude() const { return _attitude; }

    const Date& get_epoch() const { return _epoch; }

    const std::optional<UserDefinedState>& get_user_defined_state() const { return _userDefinedState; }

    const std::optional<StateTransitionMatrix>& get_stm() const { return _stm; }

    const std::optional<Covariance>& get_covariance() const { return _covariance; }

    GravParam get_mu() const
    {
        return std::visit(
            []<typename ElemT>(const ElemT&) -> GravParam {
                return astrea::astro::get_mu<decltype(ElemT::frame)::origin>();
            },
            _elements.extract()
        );
    }

    template <IsOrbitalElements T>
    void convert_to_set()
    {
        _elements.convert_to_set<T>(_epoch, get_mu());
    }

    State& convert_to_set(const std::size_t idx)
    {
        _elements.convert_to_set(idx, _epoch, get_mu());
        return *this;
    }

    State convert_to_set(const std::size_t idx) const
    {
        State newState = *this;
        newState._elements.convert_to_set(idx, _epoch, get_mu());
        return newState;
    }

    template <IsOrbitalElements T>
    State convert_to_set() const
    {
        return { in_element_set<T>(), _epoch };
    }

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

    RadiusVector<frames::primary> get_position() const
    {
        return in_element_set<Cartesian<frames::primary>>().get_position();
    }

    template <IsFrame auto _frame_>
    RadiusVector<_frame_> get_position_in_frame() const
    {
        return get_position().template in_frame<_frame_>(_epoch);
    }

    VelocityVector<frames::primary> get_velocity() const
    {
        return in_element_set<Cartesian<frames::primary>>().get_velocity();
    }

    template <IsFrame auto _frame_>
    VelocityVector<_frame_> get_velocity_in_frame(const Date& date) const
    {
        return get_velocity().template in_frame<_frame_>(date);
    }

    template <IsOrbitalElements T>
    void set_elements(const T& elements, const bool convertToOriginal = false)
    {
        std::size_t originalIndex = _elements.index();
        _elements                 = elements;
        if (convertToOriginal) { _elements.convert_to_set(originalIndex, _epoch, get_mu()); }
    }

    void set_attitude(const Attitude& attitude) { _attitude = attitude; }

    void set_epoch(const Date& epoch) { _epoch = epoch; }

    void set_user_defined_state(const UserDefinedState& userDefinedState) { _userDefinedState = userDefinedState; }

    void set_stm(const StateTransitionMatrix& stm) { _stm = stm; }

    void set_covariance(const Covariance& covariance) { _covariance = covariance; }

    bool has_attitude() const { return _attitude.has_value(); }

    bool has_user_defined_state() const { return _userDefinedState.has_value(); }

    bool has_stm() const { return _stm.has_value(); }

    bool has_covariance() const { return _covariance.has_value(); }

    State interpolate(const Time& thisTime, const Time& otherTime, const State& other, const Time& targetTime) const;

    void initialize_stm() { _stm = StateTransitionMatrix::identity(*this); }

  private:
    OrbitalElements _elements; 
    Date _epoch; 
    std::optional<Attitude> _attitude;                 
    std::optional<UserDefinedState> _userDefinedState; 
    std::optional<Covariance> _covariance;             
    std::optional<StateTransitionMatrix> _stm;         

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

    State operator+(const State& other) const;

    State& operator+=(const State& other);

    State operator-(const State& other) const;

    State& operator-=(const State& other);

    State operator*(const Unitless& scalar) const;

    State& operator*=(const Unitless& scalar);

    State operator/(const Unitless& scalar) const;

    State& operator/=(const Unitless& scalar);

    StatePartial operator/(const Time& divisor) const;
};

class StatePartial {

  public:
    StatePartial() = default;

    StatePartial(
        const Date& epoch,
        const OrbitalElementPartials& elementPartials,
        const std::optional<AttitudePartials>& attitudePartial                = std::nullopt,
        const std::optional<UserDefinedStatePartial>& userDefinedStatePartial = std::nullopt,
        const std::optional<StateTransitionMatrixRate>& stmRate               = std::nullopt,
        const std::optional<CovarianceRate>& covarianceRate                   = std::nullopt
    ) :
        _epoch(epoch),
        _elementPartials(elementPartials),
        _attitudePartial(attitudePartial),
        _userDefinedStatePartial(userDefinedStatePartial),
        _stmRate(stmRate),
        _covarianceRate(covarianceRate)
    {
    }

    State operator*(const Time& time) const;

    const Date& get_epoch() const { return _epoch; }

    const OrbitalElementPartials& get_element_partials() const { return _elementPartials; }

    const std::optional<AttitudePartials>& get_attitude_partial() const { return _attitudePartial; }

    const std::optional<UserDefinedStatePartial>& get_user_defined_state_partial() const
    {
        return _userDefinedStatePartial;
    }

    const std::optional<StateTransitionMatrixRate>& get_stm_rate() const { return _stmRate; }

    const std::optional<CovarianceRate>& get_covariance_rate() const { return _covarianceRate; }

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
    Date _epoch; 
    OrbitalElementPartials _elementPartials; 
    std::optional<AttitudePartials> _attitudePartial; 
    std::optional<UserDefinedStatePartial> _userDefinedStatePartial; 
    std::optional<StateTransitionMatrixRate> _stmRate; 
    std::optional<CovarianceRate> _covarianceRate; 
};

} // namespace astro
} // namespace astrea
```


