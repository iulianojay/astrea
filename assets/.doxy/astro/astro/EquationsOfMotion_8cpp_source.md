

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

#include <optional>

#include <mp-units/systems/si.h>

#include <astro/platforms/Vehicle.hpp>
#include <astro/propagation/equations_of_motion/StateTransitionMatrix.hpp>
#include <astro/propagation/force_models/ForceModel.hpp>
#include <astro/propagation/force_models/Perturbation.hpp>
#include <astro/state/State.hpp>
#include <astro/state/attitude/Attitude.hpp>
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

    return StatePartial(state.get_epoch(), dynamics, kinematics, udsPartial);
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

StateTransitionMatrix EquationsOfMotion::compute_stm(const State& state, const Vehicle& vehicle) const
{
    // Default to numerical STM using finite differences if not overridden by the specific equations of motion implementation
    return StateTransitionMatrix(*this, state, vehicle);
}

} // namespace astro
} // namespace astrea
```


