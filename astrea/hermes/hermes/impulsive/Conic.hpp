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
 * @brief Rotate a unit vector about an axis (right-handed)
 *
 * @param vector The vector to rotate
 * @param axis The unit rotation axis
 * @param angle The rotation angle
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
     * @throws std::invalid_argument If the state is not on a closed orbit
     */
    static Conic build_from_state(const astro::Cartesian<astro::frames::primary>& state, const GravParam& mu);

    /**
     * @brief Build the conic through two apsides on opposite sides of the central body
     *
     * @param r1 The radius of the apsis along direction
     * @param direction The unit direction of the first apsis (must be perpendicular to normal)
     * @param r2 The radius of the apsis along -direction
     * @param normal The orbit normal
     * @param mu The gravitational parameter
     */
    static Conic build_from_apsides(
        const Distance& r1,
        const astro::Direction<astro::frames::primary>& direction,
        const Distance& r2,
        const astro::Direction<astro::frames::primary>& normal,
        const GravParam& mu
    );

    Distance get_semimajor() const;
    Distance get_periapsis_radius() const;
    Distance get_apoapsis_radius() const;
    Time get_period() const;

    /**
     * @brief The true anomaly of the in-plane point in the given direction
     */
    Angle compute_true_anomaly_of_direction(const astro::Direction<astro::frames::primary>& direction) const;

    Distance compute_radius_at_true_anomaly(const Angle& trueAnomaly) const;
    astro::RadiusVector<astro::frames::primary> compute_position_at_true_anomaly(const Angle& trueAnomaly) const;
    astro::VelocityVector<astro::frames::primary> compute_velocity_at_true_anomaly(const Angle& trueAnomaly) const;
    astro::Cartesian<astro::frames::primary> compute_state_at_true_anomaly(const Angle& trueAnomaly) const;

    /**
     * @brief The radius of the orbit in the given in-plane direction
     */
    Distance compute_radius_along_direction(const astro::Direction<astro::frames::primary>& direction) const;

    /**
     * @brief The velocity on the orbit at the point in the given in-plane direction
     */
    astro::VelocityVector<astro::frames::primary>
        compute_velocity_along_direction(const astro::Direction<astro::frames::primary>& direction) const;

    /**
     * @brief Time to coast forward from one true anomaly to another, in [0, period). Coincident points give zero.
     */
    Time compute_time_between_true_anomalies(const Angle& from, const Angle& to) const;

    /**
     * @brief The true anomaly reached after coasting for a (possibly negative) time
     */
    Angle compute_true_anomaly_after_time(const Angle& from, const Time& dt) const;

    /**
     * @brief This conic with its whole perifocal basis rotated about an axis through the central body
     */
    Conic build_rotated_about_axis(const astro::Direction<astro::frames::primary>& axis, const Angle& angle) const;
};

} // namespace impulsive
} // namespace hermes
} // namespace astrea
