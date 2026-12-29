/**
 * @file analytic.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Edelbaum's closed-form solution for low-thrust circle-to-circle transfers with a plane change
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

namespace astrea {
namespace hermes {
namespace edelbaum {

/**
 * @brief Edelbaum's analytic transfer between two circular orbits at constant thrust acceleration
 *
 * The thrust is held at a yaw angle beta out of the orbit plane, whose sign flips at each antinode (argument of
 * latitude 90 and 270 deg) so every half revolution turns the plane the same way. Following Kechichian's
 * constant-acceleration form of Edelbaum's result, with v0 and v1 the initial and final circular speeds, f the
 * acceleration and di the plane change:
 *
 *   tan(beta0) = sin(pi/2 di) / (v0 / v1 - cos(pi/2 di))
 *   dv         = sqrt(v0^2 - 2 v0 v1 cos(pi/2 di) + v1^2),  duration = dv / f
 *   v(t)       = sqrt(v0^2 - 2 v0 f t cos(beta0) + f^2 t^2)
 *   tan(beta)  = v0 sin(beta0) / (v0 cos(beta0) - f t)
 *   di(t)      = 2/pi (atan((f t - v0 cos(beta0)) / (v0 sin(beta0))) + pi/2 - beta0)
 *
 * The yaw angle is measured from the velocity direction, so beta above 90 deg means thrusting partly against the
 * velocity (lowering the orbit).
 */
class EdelbaumSolution {
  public:
    /**
     * @brief Construct the analytic solution between two circular orbits
     *
     * @param initialRadius The radius of the initial circular orbit
     * @param finalRadius The radius of the final circular orbit
     * @param planeChange The magnitude of the plane change; the caller applies its sign when steering
     * @param thrustAcceleration The constant thrust acceleration
     * @param mu The gravitational parameter of the central body
     * @throws std::invalid_argument If a radius or the thrust acceleration is not positive, or the plane change is negative
     */
    EdelbaumSolution(const Distance& initialRadius, const Distance& finalRadius, const Angle& planeChange, const Acceleration& thrustAcceleration, const GravParam& mu);

    /**
     * @brief Get the initial circular speed
     *
     * @return const Velocity& The circular speed of the initial orbit
     */
    const Velocity& get_initial_speed() const { return _initialSpeed; }

    /**
     * @brief Get the final circular speed
     *
     * @return const Velocity& The circular speed of the final orbit
     */
    const Velocity& get_final_speed() const { return _finalSpeed; }

    /**
     * @brief Get the plane change
     *
     * @return const Angle& The magnitude of the plane change
     */
    const Angle& get_plane_change() const { return _planeChange; }

    /**
     * @brief Get the thrust acceleration
     *
     * @return const Acceleration& The constant thrust acceleration
     */
    const Acceleration& get_thrust_acceleration() const { return _thrustAcceleration; }

    /**
     * @brief Get the yaw angle at the start of the transfer
     *
     * @return const Angle& The initial yaw angle, in [0, pi]
     */
    const Angle& get_initial_yaw() const { return _initialYaw; }

    /**
     * @brief Get the total delta-v of the transfer
     *
     * @return const Velocity& The delta-v, which equals the thrust acceleration times the duration
     */
    const Velocity& get_delta_v() const { return _deltaV; }

    /**
     * @brief Get the duration of the transfer
     *
     * @return Time The time spent thrusting, which is the whole transfer
     */
    Time get_duration() const;

    /**
     * @brief Compute the yaw angle at a time into the transfer
     *
     * @param elapsed The time since the start of the transfer
     * @return Angle The yaw angle out of the orbit plane, in [0, pi], measured from the velocity direction
     */
    Angle compute_yaw(const Time& elapsed) const;

    /**
     * @brief Compute the circular speed at a time into the transfer
     *
     * @param elapsed The time since the start of the transfer
     * @return Velocity The circular speed of the osculating orbit
     */
    Velocity compute_speed(const Time& elapsed) const;

    /**
     * @brief Compute the plane change accumulated by a time into the transfer
     *
     * @param elapsed The time since the start of the transfer
     * @return Angle The plane change so far, from 0 at the start to the full plane change at the end
     */
    Angle compute_plane_change(const Time& elapsed) const;

  private:
    Velocity _initialSpeed;           //!< The circular speed of the initial orbit
    Velocity _finalSpeed;             //!< The circular speed of the final orbit
    Angle _planeChange;               //!< The magnitude of the plane change
    Acceleration _thrustAcceleration; //!< The constant thrust acceleration
    Angle _initialYaw;                //!< The yaw angle at the start of the transfer
    Velocity _deltaV;                 //!< The total delta-v of the transfer
};

} // namespace edelbaum
} // namespace hermes
} // namespace astrea
