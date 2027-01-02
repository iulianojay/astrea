/**
 * @file ProfiledThrustVehicle.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief A spacecraft that flies a piecewise-constant thrust profile
 * @date 2026-12-29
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

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/frames/definitions/dynamic_frames/tags.hpp>
#include <astro/frames/definitions/primary_frame.hpp>
#include <astro/platforms/vehicles/Spacecraft.hpp>
#include <astro/platforms/vehicles/ThrustProfile.hpp>

namespace astrea {
namespace astro {

/**
 * @brief A spacecraft that also flies a piecewise-constant thrust profile
 *
 * Every physical property comes from the spacecraft. The profile's thrust acceleration is converted to a force with the
 * spacecraft's mass, rotated from the local RIC frame of the current state into the primary frame, and added to the
 * spacecraft's own control authority. Mass is not depleted.
 */
class ProfiledThrustVehicle : public Spacecraft {
  public:
    /**
     * @brief Construct a default spacecraft with an empty (never thrusting) profile
     */
    ProfiledThrustVehicle() = default;

    /**
     * @brief Construct a new ProfiledThrustVehicle
     *
     * @param spacecraft The spacecraft providing every physical property (copied)
     * @param thrustProfile The thrust profile to fly (copied)
     */
    ProfiledThrustVehicle(const Spacecraft& spacecraft, const ThrustProfile& thrustProfile);

    /**
     * @brief Get the spacecraft's control authority plus the profile's thrust at the state's epoch
     *
     * The profile's RIC thrust acceleration is scaled by the spacecraft mass and rotated into the primary frame using
     * the RIC frame built from the state's position and velocity.
     *
     * @param state The current state of the vehicle; its epoch selects the active thrust interval
     * @return Perturbation The spacecraft's own control authority with the profile thrust force (primary frame) added
     */
    Perturbation get_control_authority(const State& state) const;

    /**
     * @brief Get the thrust profile this vehicle flies
     *
     * @return const ThrustProfile& The thrust profile
     */
    const ThrustProfile& get_thrust_profile() const { return _thrustProfile; }

  private:
    ThrustProfile _thrustProfile; //!< The thrust to fly
};

} // namespace astro
} // namespace astrea
