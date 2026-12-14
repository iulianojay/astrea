

# File TwoBody.cpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**propagation**](dir_55ae0edd352c6621ebfa1115f28a0fff.md) **>** [**equations\_of\_motion**](dir_0a1395a4617b025941a2198784f446c5.md) **>** [**TwoBody.cpp**](TwoBody_8cpp.md)

[Go to the documentation of this file](TwoBody_8cpp.md)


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

#include <astro/propagation/equations_of_motion/TwoBody.hpp>

#include <mp-units/math.h>
#include <mp-units/systems/si/math.h>

#include <astro/frames/framework/CartesianVector.hpp>
#include <astro/platforms/Vehicle.hpp>
#include <astro/state/State.hpp>
#include <astro/state/dynamics/Jacobian.hpp>
#include <astro/state/orbital_elements/Cartesian.hpp>

namespace astrea {
namespace astro {

using namespace mp_units;

using mp_units::pow;

using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::s;

OrbitalElementPartials TwoBody::compute_dynamics(
    const State& state,
    const Vehicle& vehicle,
    const ForceVector<frames::primary>& perts,
    const ForceVector<frames::primary>& control
) const
{
    // Extract
    const GravParam mu = get_mu<frames::primary.origin>();

    const RadiusVector<frames::primary> r   = state.get_position();
    const VelocityVector<frames::primary> v = state.get_velocity();

    // mu/R^3
    const Distance R    = r.norm();
    const auto muOverR3 = mu / pow<3>(R);

    // Dynamics
    return CartesianPartial<frames::primary>(v, -muOverR3 * r + control / vehicle.get_mass(state));
}


Jacobian TwoBody::compute_jacobian(const State& state, const Vehicle& vehicle) const
{
    /*
        |   0       0       0        1        0        0    |
        |   0       0       0        0        1        0    |
        |   0       0       0        0        0        1    |
        | dax/dx  dax/dy  dax/dz     0        0        0    |
        | day/dx  day/dy  day/dz     0        0        0    |
        | daz/dx  daz/dy  daz/dz     0        0        0    |

        a = -mu/r^3 * r

        ax = -mu*x/r^3
        ay = -mu*y/r^3
        az = -mu*z/r^3

        dax/dx = -mu/r^3 + 3*mu*x^2/r^5
        dax/dy = 3*mu*x*y/r^5
        dax/dz = 3*mu*x*z/r^5
    */
    const GravParam mu = get_mu<frames::primary.origin>();

    const auto r  = state.get_position();
    const auto& x = r[0];
    const auto& y = r[1];
    const auto& z = r[2];
    const auto R  = r.norm();

    const auto muOverR3      = mu / pow<3>(R);
    const auto threeMuOverR5 = 3 * mu / pow<5>(R);

    CartesianJacobian<frames::primary> jacobian;

    jacobian.get<0, 3>() = 1.0 * one;
    jacobian.get<1, 4>() = 1.0 * one;
    jacobian.get<2, 5>() = 1.0 * one;

    jacobian.get<3, 0>() = -muOverR3 + threeMuOverR5 * x * x;
    jacobian.get<3, 1>() = threeMuOverR5 * x * y;
    jacobian.get<3, 2>() = threeMuOverR5 * x * z;

    jacobian.get<4, 0>() = threeMuOverR5 * y * x;
    jacobian.get<4, 1>() = -muOverR3 + threeMuOverR5 * y * y;
    jacobian.get<4, 2>() = threeMuOverR5 * y * z;

    jacobian.get<5, 0>() = threeMuOverR5 * z * x;
    jacobian.get<5, 1>() = threeMuOverR5 * z * y;
    jacobian.get<5, 2>() = -muOverR3 + threeMuOverR5 * z * z;

    return Jacobian(jacobian);
}

} // namespace astro
} // namespace astrea
```


