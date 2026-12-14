

# File EquationsOfMotion.cpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**propagation**](dir_55ae0edd352c6621ebfa1115f28a0fff.md) **>** [**equations\_of\_motion**](dir_0a1395a4617b025941a2198784f446c5.md) **>** [**EquationsOfMotion.cpp**](EquationsOfMotion_8cpp.md)

[Go to the documentation of this file](EquationsOfMotion_8cpp.md)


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

#include <astro/propagation/equations_of_motion/EquationsOfMotion.hpp>

#include <cmath>
#include <optional>
#include <utility>

#include <gcem.hpp>
#include <mp-units/math.h>
#include <mp-units/systems/si.h>

#include <astro/platforms/Vehicle.hpp>
#include <astro/propagation/force_models/ForceModel.hpp>
#include <astro/propagation/force_models/Perturbation.hpp>
#include <astro/state/State.hpp>
#include <astro/state/attitude/Attitude.hpp>
#include <astro/state/dynamics.hpp>
#include <astro/state/orbital_elements/OrbitalElements.hpp>
#include <astro/systems/system_utilities.hpp>
#include <astro/types/typedefs.hpp>

using namespace mp_units;
using mp_units::si::unit_symbols::kg;
using mp_units::si::unit_symbols::m;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;

namespace astrea {
namespace astro {

namespace {

// TODO: Clean up this malarky
template <typename StateT>
struct JacobianTypeFor;

template <IsFrame auto frame>
struct JacobianTypeFor<Cartesian<frame>> {
    using type = CartesianJacobian<frame>;
};

template <IsFrame auto frame>
struct JacobianTypeFor<Keplerian<frame>> {
    using type = KeplerianJacobian<frame>;
};

template <IsFrame auto frame>
struct JacobianTypeFor<Equinoctial<frame>> {
    using type = EquinoctialJacobian<frame>;
};

template <typename StateT>
struct PartialTypeFor;

template <IsFrame auto frame>
struct PartialTypeFor<Cartesian<frame>> {
    using type = CartesianPartial<frame>;
};

template <IsFrame auto frame>
struct PartialTypeFor<Keplerian<frame>> {
    using type = KeplerianPartial<frame>;
};

template <IsFrame auto frame>
struct PartialTypeFor<Equinoctial<frame>> {
    using type = EquinoctialPartial<frame>;
};

template <std::size_t col, typename StateT, typename JacobianT, typename EvalPartial>
void fill_jacobian_column(const StateT& elements0, JacobianT& jacobian, const EvalPartial& eval_partial)
{
    static constexpr const double cbrtEps = gcem::pow(std::numeric_limits<double>::epsilon(), 1.0 / 3.0);

    StateT elementsPlus  = elements0;
    StateT elementsMinus = elements0;

    using ElemenT      = std::remove_cvref_t<decltype(elements0.template get<col>())>;
    const ElemenT x0   = elements0.template get<col>();
    const ElemenT step = cbrtEps * max(1.0 * ElemenT::unit, abs(x0));
    const auto twoStep = 2.0 * step;

    elementsPlus.template get<col>() += step;
    elementsMinus.template get<col>() -= step;

    const auto fPlus  = eval_partial(elementsPlus);
    const auto fMinus = eval_partial(elementsMinus);

    [&]<std::size_t... row>(std::index_sequence<row...>) {
        ((jacobian.template get<row, col>() = (fPlus.template get<row>() - fMinus.template get<row>()) / twoStep), ...);
    }(std::make_index_sequence<JacobianT::size>{});
}

template <typename StateT, typename JacobianT, typename EvalPartial, std::size_t... col>
void fill_jacobian(const StateT& elements0, JacobianT& jacobian, const EvalPartial& eval_partial, std::index_sequence<col...>)
{
    (fill_jacobian_column<col>(elements0, jacobian, eval_partial), ...);
}

} // namespace

EquationsOfMotion::EquationsOfMotion(const ForceModel& forces) :
    forces(forces)
{
}

StatePartial EquationsOfMotion::operator()(const State& state, const Vehicle& vehicle) const
{
    // Find forces and torques caused by perturbations
    const Perturbation perts = (forces.size() > 0) ? forces.compute_perturbations(state, vehicle) : Perturbation();

    // Get vehicle-produced forces and torques
    const Perturbation control = vehicle.get_control_authority(state);

    // Get dynamics
    const OrbitalElementPartials dynamics = compute_dynamics(state, vehicle, perts.force, control.force);

    // Get kinematics
    const std::optional<AttitudePartials> kinematics =
        state.has_attitude() ?
            std::optional<AttitudePartials>(compute_kinematics(state, vehicle, perts.torque, control.torque)) :
            std::nullopt;

    // User-defined state partials
    const std::optional<UserDefinedStatePartial> udsPartial =
        state.has_user_defined_state() ?
            std::optional<UserDefinedStatePartial>(compute_user_defined_state_partials(state, vehicle, perts, control)) :
            std::nullopt;

    // STM and Covariance
    std::optional<Jacobian> jacobian                 = std::nullopt;
    std::optional<StateTransitionMatrixRate> stmRate = std::nullopt;
    if (state.has_stm()) {
        jacobian        = compute_jacobian(state, vehicle);
        const auto& stm = state.get_stm().value();
        stmRate         = jacobian.value() * stm;
    }

    std::optional<CovarianceRate> covRate = std::nullopt;
    if (state.has_covariance()) {
        const auto& covarianceContainer = state.get_covariance().value();
        const auto jacobianContainer    = jacobian.has_value() ? jacobian.value() : compute_jacobian(state, vehicle);

        const auto naturalCovRate = compute_covariance_rate(jacobianContainer, covarianceContainer);
        const auto noise          = compute_process_noise(state, vehicle);
        covRate                   = naturalCovRate + noise;
    }

    return StatePartial(state.get_epoch(), dynamics, kinematics, udsPartial, stmRate, covRate);
}

AttitudePartials EquationsOfMotion::compute_kinematics(
    const State& state,
    const Vehicle& vehicle,
    const TorqueVector<frames::primary>& perts,
    const TorqueVector<frames::primary>& control
) const
{
    // Has value is guaranteed by caller before calling compute_kinematics
    const Attitude& attitude                                  = state.get_attitude().value();
    const BodyQuaternion& q                                   = attitude.get_orientation();
    const BodyAngleVelocities& w                              = attitude.get_angular_velocity();
    const InertiaTensor<frames::dynamic::body>& inertiaTensor = vehicle.get_inertia_tensor(state);

    // Compute angular acceleration
    const DCM<frames::primary, frames::dynamic::body> dcm    = q.to_dcm().transpose();
    const TorqueVector<frames::dynamic::body> externalTorque = dcm * (perts + control);
    const BodyAngularAcceleration angularAcceleration =
        inertiaTensor.inverse_multiply(externalTorque - w.cross(inertiaTensor * w) / pow<2>(rad)) * rad;

    // Compute quaternion rate
    const Unitless& s                         = q.get_scalar_part();
    const Direction<frames::dynamic::body>& u = q.get_vector_part();
    const BodyQuaternionRate quaternionRate{ 0.5 * w.dot(u) / rad, 0.5 * (w * s - w.cross(u)) / rad };

    return AttitudePartials(quaternionRate, angularAcceleration);
}

UserDefinedStatePartial
    EquationsOfMotion::compute_user_defined_state_partials(const State& state, const Vehicle& vehicle, const Perturbation& perts, const Perturbation& control) const
{
    if (udsPartialFunc) { return udsPartialFunc(state, vehicle, perts, control); }
    else {
        throw std::runtime_error("User-defined state partial function not set.");
    }
}

Jacobian EquationsOfMotion::compute_jacobian(const State& state, const Vehicle& vehicle) const
{
    return std::visit(
        [&](const auto& elements) -> Jacobian {
            using StateT = std::remove_cvref_t<decltype(elements)>;

            using JacobianT = typename JacobianTypeFor<StateT>::type;
            using PartialT  = typename PartialTypeFor<StateT>::type;

            const auto eval_partial = [&](const StateT& perturbedElements) -> PartialT {
                State perturbedState = state;
                perturbedState.set_elements(perturbedElements);

                const Perturbation perts   = forces.compute_perturbations(perturbedState, vehicle);
                const Perturbation control = vehicle.get_control_authority(perturbedState);
                const OrbitalElementPartials partials = compute_dynamics(perturbedState, vehicle, perts.force, control.force);

                if (!std::holds_alternative<PartialT>(partials.extract())) {
                    throw std::runtime_error("Dynamics partial type does not match the state element type.");
                }
                return std::get<PartialT>(partials.extract());
            };

            JacobianT jacobian;
            fill_jacobian(elements, jacobian, eval_partial, std::make_index_sequence<JacobianT::size>{});
            return jacobian;
        },
        state.get_elements().extract()
    );
}

CovarianceRate EquationsOfMotion::compute_covariance_rate(const Jacobian& jacobian, const Covariance& covariance) const
{
    // We can't really hide this visit inside the multiplication operators because we need to compute the
    // transpose of the Jacobian, which is not a jacobian.
    return std::visit(
        [&](const auto& jac, const auto& cov) -> CovarianceRate {
            using JacobianT   = std::remove_cvref_t<decltype(jac)>;
            using CovarianceT = std::remove_cvref_t<decltype(cov)>;
            using JacStateT   = typename JacobianT::StateType;
            using CovStateT   = typename CovarianceT::StateType;

            static constexpr auto jacFrame = JacobianT::frame;
            static constexpr auto covFrame = CovarianceT::frame;

            static_assert(equivalent(jacFrame, covFrame), "Cannot multiply Jacobian and Covariance from different frames.");

            // Compute the covariance rate using the formula: dP/dt = J*P + P*J^T + Q, where J is the Jacobian,
            // P is the covariance, and Q is the process noise. The downcasts to the element matrices are safe
            // here because we have already checked that the types and frames match.
            const auto jacMat = jac.force_to_element_matrix();
            const auto covMat = cov.force_to_element_matrix();
            if constexpr (IsSameDerivedType<JacStateT, Cartesian<jacFrame>> && IsSameDerivedType<CovStateT, Cartesian<covFrame>>) {

                const auto result = jacMat * covMat + covMat * jacMat.transpose();

                return CartesianCovarianceRate<jacFrame>(result);
            }
            else if constexpr (IsSameDerivedType<JacStateT, Keplerian<jacFrame>> &&
                               IsSameDerivedType<CovStateT, Keplerian<covFrame>>) {

                const auto result = jacMat * covMat + covMat * jacMat.transpose();

                return KeplerianCovarianceRate<jacFrame>(result);
            }
            else if constexpr (IsSameDerivedType<JacStateT, Equinoctial<jacFrame>> &&
                               IsSameDerivedType<CovStateT, Equinoctial<covFrame>>) {

                const auto result = jacMat * covMat + covMat * jacMat.transpose();

                return EquinoctialCovarianceRate<jacFrame>(result);
            }
            else {
                throw std::runtime_error("Unsupported Jacobian state type for covariance rate computation.");
            }
        },
        jacobian.extract(),
        covariance.extract()
    );
}

CovarianceRate EquationsOfMotion::compute_process_noise(const State& state, const Vehicle& vehicle) const
{
    // Compute the process noise matrix based on the current state and vehicle, somehow
    return CovarianceRate(); // Placeholder implementation, replace with actual computation
}

} // namespace astro
} // namespace astrea
```


