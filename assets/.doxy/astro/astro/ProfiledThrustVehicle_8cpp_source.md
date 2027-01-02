

# File ProfiledThrustVehicle.cpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**platforms**](dir_2552b27872b33d254ad75ac21654b66a.md) **>** [**vehicles**](dir_6209fec1d31cfd277683fcd634983a45.md) **>** [**ProfiledThrustVehicle.cpp**](ProfiledThrustVehicle_8cpp.md)

[Go to the documentation of this file](ProfiledThrustVehicle_8cpp.md)


```C++
/*
 * The GNU Lesser General Public License (LGPL)
 *
 * Copyright (c) 2026 Jay Iuliano
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 */

#include <astro/platforms/vehicles/ProfiledThrustVehicle.hpp>

#include <astro/frames/definitions.hpp>
#include <astro/propagation/force_models/Perturbation.hpp>
#include <astro/state/State.hpp>
#include <astro/state/orbital_elements/Cartesian.hpp>

namespace astrea {
namespace astro {

ProfiledThrustVehicle::ProfiledThrustVehicle(const Spacecraft& spacecraft, const ThrustProfile& thrustProfile) :
    Spacecraft(spacecraft),
    _thrustProfile(thrustProfile)
{
}

Perturbation ProfiledThrustVehicle::get_control_authority(const State& state) const
{
    Perturbation control = Spacecraft::get_control_authority(state);

    const auto interval = _thrustProfile.find_interval_at_epoch(state.get_epoch());
    if (!interval) { return control; }

    // F = m * a in RIC, then rotate into the primary frame using the RIC axes of the current state
    const ForceVector<frames::dynamic::ric> thrust = interval->direction * (interval->acceleration * get_mass(state));
    const Cartesian<frames::primary> cartesian     = state.in_element_set<Cartesian<frames::primary>>();
    const auto ricFrame = frames::dynamic::ric.instantaneous(cartesian.get_position(), cartesian.get_velocity());

    control.force += ricFrame.rotate_out_of_this_frame(thrust, state.get_epoch());
    return control;
}

} // namespace astro
} // namespace astrea
```


