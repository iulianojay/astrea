/**
 * @file Conic.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Singularity-free two-body conic geometry used by the impulsive transfer planner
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

#include <astro/astro.hpp>
#include <units/units.hpp>

namespace astrea {
namespace hermes {
namespace impulsive {

/**
 * @brief Rotate a vector about an axis through the origin (right-handed), using Rodrigues' rotation formula
 *
 * @param vector The vector to rotate
 * @param axis The unit rotation axis
 * @param angle The rotation angle (positive is counter-clockwise looking down the axis)
 * @return astro::Direction<astro::frames::primary> The rotated vector
 */
astro::Direction<astro::frames::primary>
    rotate_about_axis(const astro::Direction<astro::frames::primary>& vector, const astro::Direction<astro::frames::primary>& axis, const Angle& angle);

/**
 * @brief A closed (elliptical or circular) two-body orbit described by its shape and an orthonormal perifocal basis
 *
 * Unlike classical elements this stays well defined for circular and equatorial orbits: for a circular orbit the
 * periapsis direction is just a reference direction in the plane, and true anomalies are measured from it.
 */
struct Conic {
    GravParam mu;                                  //!< Gravitational parameter of the central body
    Distance p;                                    //!< Semi-latus rectum
    Unitless e;                                    //!< Eccentricity, in [0, 1)
    astro::Direction<astro::frames::primary> pHat; //!< Periapsis direction (reference direction for circular orbits)
    astro::Direction<astro::frames::primary> qHat; //!< In-plane direction 90 degrees ahead of pHat
    astro::Direction<astro::frames::primary> wHat; //!< Orbit normal, along the angular momentum

    /**
     * @brief Build the conic through a Cartesian state
     *
     * For (near-)circular orbits the periapsis reference direction is the state's radial direction.
     *
     * @param state The Cartesian state on the orbit
     * @param mu The gravitational parameter of the central body
     * @return Conic The orbit through the state
     * @throws std::invalid_argument If the state is not on a closed orbit (eccentricity of 1 or more)
     */
    static Conic build_from_state(const astro::Cartesian<astro::frames::primary>& state, const GravParam& mu);

    /**
     * @brief Build the conic through two apsides on opposite sides of the central body
     *
     * The smaller of the two radii becomes the periapsis. If they are equal the orbit is circular and direction is used
     * as the periapsis reference direction.
     *
     * @param r1 The radius of the apsis along direction
     * @param direction The unit direction of the first apsis (must be perpendicular to normal)
     * @param r2 The radius of the apsis along -direction
     * @param normal The unit orbit normal
     * @param mu The gravitational parameter of the central body
     * @return Conic The orbit with apsides at r1 along direction and r2 along -direction
     */
    static Conic build_from_apsides(
        const Distance& r1,
        const astro::Direction<astro::frames::primary>& direction,
        const Distance& r2,
        const astro::Direction<astro::frames::primary>& normal,
        const GravParam& mu
    );

    /**
     * @brief Get the semimajor axis
     * @return Distance The semimajor axis
     */
    Distance get_semimajor() const;

    /**
     * @brief Get the periapsis radius
     * @return Distance The periapsis radius
     */
    Distance get_periapsis_radius() const;

    /**
     * @brief Get the apoapsis radius
     * @return Distance The apoapsis radius
     */
    Distance get_apoapsis_radius() const;

    /**
     * @brief Get the orbital period
     * @return Time The orbital period
     */
    Time get_period() const;

    /**
     * @brief Compute the true anomaly of the in-plane point in the given direction
     *
     * @param direction The direction from the central body (only its in-plane component is used)
     * @return Angle The true anomaly, in (-pi, pi], measured from pHat
     */
    Angle compute_true_anomaly_of_direction(const astro::Direction<astro::frames::primary>& direction) const;

    /**
     * @brief Compute the orbit radius at a true anomaly
     *
     * @param trueAnomaly The true anomaly
     * @return Distance The radius at that true anomaly
     */
    Distance compute_radius_at_true_anomaly(const Angle& trueAnomaly) const;

    /**
     * @brief Compute the position on the orbit at a true anomaly
     *
     * @param trueAnomaly The true anomaly
     * @return astro::RadiusVector<astro::frames::primary> The position at that true anomaly
     */
    astro::RadiusVector<astro::frames::primary> compute_position_at_true_anomaly(const Angle& trueAnomaly) const;

    /**
     * @brief Compute the velocity on the orbit at a true anomaly
     *
     * @param trueAnomaly The true anomaly
     * @return astro::VelocityVector<astro::frames::primary> The velocity at that true anomaly
     */
    astro::VelocityVector<astro::frames::primary> compute_velocity_at_true_anomaly(const Angle& trueAnomaly) const;

    /**
     * @brief Compute the Cartesian state on the orbit at a true anomaly
     *
     * @param trueAnomaly The true anomaly
     * @return astro::Cartesian<astro::frames::primary> The position and velocity at that true anomaly
     */
    astro::Cartesian<astro::frames::primary> compute_state_at_true_anomaly(const Angle& trueAnomaly) const;

    /**
     * @brief Compute the radius of the orbit in the given in-plane direction
     *
     * @param direction The direction from the central body (only its in-plane component is used)
     * @return Distance The radius of the orbit in that direction
     */
    Distance compute_radius_along_direction(const astro::Direction<astro::frames::primary>& direction) const;

    /**
     * @brief Compute the velocity on the orbit at the point in the given in-plane direction
     *
     * @param direction The direction from the central body (only its in-plane component is used)
     * @return astro::VelocityVector<astro::frames::primary> The velocity at that point
     */
    astro::VelocityVector<astro::frames::primary>
        compute_velocity_along_direction(const astro::Direction<astro::frames::primary>& direction) const;

    /**
     * @brief Compute the time to coast forward from one true anomaly to another
     *
     * @param from The starting true anomaly
     * @param to The final true anomaly
     * @return Time The coast time, in [0, period). Coincident points give zero rather than a full period.
     */
    Time compute_time_between_true_anomalies(const Angle& from, const Angle& to) const;

    /**
     * @brief Compute the true anomaly reached after coasting for a time
     *
     * @param from The starting true anomaly
     * @param dt The coast time (may be negative to coast backward)
     * @return Angle The true anomaly reached
     */
    Angle compute_true_anomaly_after_time(const Angle& from, const Time& dt) const;

    /**
     * @brief Build this conic with its whole perifocal basis rotated about an axis through the central body
     *
     * @param axis The unit rotation axis
     * @param angle The rotation angle (right-handed about axis)
     * @return Conic The rotated conic, with the same size and shape
     */
    Conic build_rotated_about_axis(const astro::Direction<astro::frames::primary>& axis, const Angle& angle) const;
};

} // namespace impulsive
} // namespace hermes
} // namespace astrea
