/**
 * @file ArcThrustVehicle.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief A spacecraft that thrusts in arcs fixed to positions on its orbit (nodes, antinodes, apses)
 * @date 2026-12-31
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

#include <vector>

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/frames/definitions/dynamic_frames/tags.hpp>
#include <astro/platforms/vehicles/Spacecraft.hpp>
#include <astro/types/enums.hpp>

namespace astrea {
namespace astro {

/**
 * @brief Where on the orbit a thrust arc is centred
 */
enum class ArcCentre : EnumType {
    ASCENDING_NODE,  //!< Argument of latitude 0
    NORTH_ANTINODE,  //!< Argument of latitude 90 deg (the northernmost point)
    DESCENDING_NODE, //!< Argument of latitude 180 deg
    SOUTH_ANTINODE,  //!< Argument of latitude 270 deg (the southernmost point)
    PERIGEE,         //!< True anomaly 0
    APOGEE           //!< True anomaly 180 deg
};

/**
 * @brief A constant-acceleration thrust arc centred on a point of the orbit
 *
 * The arc is on while the orbit position (argument of latitude for nodes and antinodes, true anomaly for apses) is
 * within the half-width of its centre. A half-width of 180 deg or more thrusts over the whole orbit.
 */
struct ThrustArc {
    ArcCentre centre;                          //!< Where the arc is centred
    Angle halfWidth;                           //!< Half the arc's angular extent
    Acceleration acceleration;                 //!< Thrust acceleration magnitude (thrust divided by mass)
    Direction<frames::dynamic::ric> direction; //!< Unit thrust direction in the local RIC frame
};

/**
 * @brief A spacecraft that thrusts in arcs fixed to positions on its orbit
 *
 * The thrust depends only on where the spacecraft is on its (osculating) orbit, not on time, which suits orbit-averaged
 * planning: the same vehicle is flown by Integrator and averaged by AveragedEquationsOfMotion. Arcs that overlap add.
 * Apsis-centred arcs need a measurably eccentric orbit, since the true anomaly is undefined on a circular one.
 */
class ArcThrustVehicle : public Spacecraft {
  public:
    /**
     * @brief Default constructor (no arcs)
     */
    ArcThrustVehicle() = default;

    /**
     * @brief Construct a new ArcThrustVehicle
     *
     * @param spacecraft The spacecraft (mass, drag and radiation properties)
     * @param arcs The thrust arcs
     * @throws std::invalid_argument If an arc has a negative half-width or acceleration
     */
    ArcThrustVehicle(const Spacecraft& spacecraft, std::vector<ThrustArc> arcs);

    /**
     * @brief Get the control force of every arc the state is inside (plus the spacecraft's own)
     *
     * @param state The state
     * @return Perturbation The control force in the primary frame
     */
    Perturbation get_control_authority(const State& state) const;

    /**
     * @brief Get the thrust arcs
     *
     * @return const std::vector<ThrustArc>& The arcs
     */
    const std::vector<ThrustArc>& get_arcs() const { return _arcs; }

  private:
    std::vector<ThrustArc> _arcs; //!< The thrust arcs
};

} // namespace astro
} // namespace astrea
