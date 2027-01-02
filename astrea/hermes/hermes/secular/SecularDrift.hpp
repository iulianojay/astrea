/**
 * @file SecularDrift.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Orbit-averaged (secular) drift of the mean elements a targeting plan is built on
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

#include <astro/astro.hpp>
#include <units/units.hpp>

namespace astrea {
namespace hermes {
namespace secular {

/**
 * @brief The natural (unpowered) secular drift of a near-circular orbit's mean elements
 */
struct SecularRates {
    Velocity semimajorAxisRate;         //!< Mean semimajor axis rate (negative under drag)
    AngularVelocity inclinationRate;    //!< Mean inclination rate
    AngularVelocity rightAscensionRate; //!< Mean right ascension (nodal precession) rate
    Time nodalPeriod;                   //!< Time between successive ascending node crossings
};

/**
 * @brief How a near-circular orbit's mean elements drift without thrust, as a function of its size and inclination
 *
 * Targeting plans are built on these rates: they set how fast the ground track drifts and how much of each
 * semimajor-axis change the thrust has to supply.
 */
class SecularDriftModel {
  public:
    /**
     * @brief Destroy the SecularDriftModel
     */
    virtual ~SecularDriftModel() = default;

    /**
     * @brief Compute the natural secular rates of a near-circular orbit
     *
     * @param semimajorAxis The mean semimajor axis
     * @param inclination The mean inclination
     * @return SecularRates The natural drift of the mean elements and the nodal period
     */
    virtual SecularRates compute_rates(const Distance& semimajorAxis, const Angle& inclination) const = 0;
};

/**
 * @brief Analytic first-order J2 drift of a circular orbit, plus prescribed semimajor-axis and inclination rates
 *
 * Nodal precession is -3/2 J2 (R/a)^2 n cos(i), and the nodal period is the Keplerian period corrected by
 * 1 - 3/4 J2 (R/a)^2 (6 - 8 sin^2 i). Drag and other effects enter only through the prescribed rates, which makes this
 * the classic orbit-averaged model for repeat-ground-track planning.
 */
class J2SecularDrift : public SecularDriftModel {
  public:
    /**
     * @brief Construct a new J2SecularDrift for the primary body
     *
     * @param semimajorAxisRate The prescribed mean semimajor axis rate (e.g. the drag decay rate)
     * @param inclinationRate The prescribed mean inclination rate
     */
    explicit J2SecularDrift(const Velocity& semimajorAxisRate = Velocity::zero(), const AngularVelocity& inclinationRate = AngularVelocity::zero());

    /**
     * @brief Compute the J2 secular rates of a circular orbit
     *
     * @param semimajorAxis The mean semimajor axis
     * @param inclination The mean inclination
     * @return SecularRates The prescribed semimajor axis and inclination rates, the J2 nodal precession and the
     * J2-corrected nodal period
     */
    SecularRates compute_rates(const Distance& semimajorAxis, const Angle& inclination) const override;

  private:
    Velocity _semimajorAxisRate;      //!< The prescribed mean semimajor axis rate
    AngularVelocity _inclinationRate; //!< The prescribed mean inclination rate
    GravParam _mu;                    //!< The gravitational parameter of the primary body
    Distance _equatorialRadius;       //!< The equatorial radius of the primary body
    Unitless _j2;                     //!< The J2 coefficient of the primary body
};

} // namespace secular
} // namespace hermes
} // namespace astrea
