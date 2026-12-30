/**
 * @file OsculatingDsstCoordinates.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief An osculating state written in the nonsingular DSST equinoctial coordinates (a, h, k, p, q, lambda)
 * @date 2026-12-30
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
#include <astro/state/orbital_elements/Cartesian.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {

/**
 * @brief An osculating state in the direct DSST equinoctial coordinates, in a given frame
 *
 * These are coordinates of an instantaneous position and velocity, not mean elements: converting them to and from a
 * Cartesian state is exact. h = e sin(omega + Omega), k = e cos(omega + Omega), p = tan(i/2) sin(Omega),
 * q = tan(i/2) cos(Omega) and lambda = Omega + omega + M, so they are nonsingular for circular and equatorial
 * (prograde) orbits. Averaging works in these coordinates: first-order averaged dynamics evaluate the forces on the
 * osculating state whose coordinates equal the mean elements. Convert back with Cartesian<frame>(coordinates, mu).
 *
 * @tparam _frame_ The reference frame of the coordinates
 */
template <IsFrame auto _frame_>
class OsculatingDsstCoordinates {
  public:
    static constexpr auto frame = _frame_; //!< The reference frame of the coordinates

    /**
     * @brief Construct the coordinates from their values
     *
     * @param semimajor The semimajor axis
     * @param h e sin(omega + Omega)
     * @param k e cos(omega + Omega)
     * @param p tan(i/2) sin(Omega)
     * @param q tan(i/2) cos(Omega)
     * @param meanLongitude Omega + omega + M
     */
    OsculatingDsstCoordinates(const Distance& semimajor, const Unitless& h, const Unitless& k, const Unitless& p, const Unitless& q, const Angle& meanLongitude) :
        _semimajor(semimajor),
        _h(h),
        _k(k),
        _p(p),
        _q(q),
        _meanLongitude(meanLongitude)
    {
    }

    /**
     * @brief Write a Cartesian state in DSST equinoctial coordinates
     *
     * The mean longitude is wrapped to [0, 2 pi).
     *
     * @param cartesian The Cartesian state
     * @param mu The gravitational parameter of the central body
     * @throws std::invalid_argument For retrograde equatorial orbits, where the direct coordinates are singular
     */
    OsculatingDsstCoordinates(const Cartesian<_frame_>& cartesian, const GravParam& mu);

    /**
     * @brief Get the semimajor axis
     *
     * @return const Distance& The semimajor axis
     */
    const Distance& get_semimajor() const { return _semimajor; }

    /**
     * @brief Get h = e sin(omega + Omega)
     *
     * @return const Unitless& h
     */
    const Unitless& get_h() const { return _h; }

    /**
     * @brief Get k = e cos(omega + Omega)
     *
     * @return const Unitless& k
     */
    const Unitless& get_k() const { return _k; }

    /**
     * @brief Get p = tan(i/2) sin(Omega)
     *
     * @return const Unitless& p
     */
    const Unitless& get_p() const { return _p; }

    /**
     * @brief Get q = tan(i/2) cos(Omega)
     *
     * @return const Unitless& q
     */
    const Unitless& get_q() const { return _q; }

    /**
     * @brief Get the mean longitude lambda = Omega + omega + M
     *
     * @return const Angle& The mean longitude
     */
    const Angle& get_mean_longitude() const { return _meanLongitude; }

  private:
    Distance _semimajor;  //!< The semimajor axis
    Unitless _h;          //!< e sin(omega + Omega)
    Unitless _k;          //!< e cos(omega + Omega)
    Unitless _p;          //!< tan(i/2) sin(Omega)
    Unitless _q;          //!< tan(i/2) cos(Omega)
    Angle _meanLongitude; //!< Omega + omega + M
};

} // namespace astro
} // namespace astrea

#include <astro/state/orbital_elements/OsculatingDsstCoordinates.ipp>
