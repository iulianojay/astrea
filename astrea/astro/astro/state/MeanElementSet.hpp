/**
 * @file MeanElementSet.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Mean (orbit-averaged) elements at an epoch, the value integrated by MeanElementIntegrator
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

#include <iosfwd>

#include <units/units.hpp>

#include <astro/frames.hpp>
#include <astro/state/mean_elements/MeanDsstEquinoctial.hpp>
#include <astro/time/Date.hpp>
#include <astro/types/enums.hpp>

namespace astrea {
namespace astro {

template <class Derived, class Value, class Rate>
class RungeKuttaIntegrator;

class MeanElementSetPartial;

/**
 * @brief The mean element set integrated by averaged propagation: DSST mean equinoctial elements in the primary frame
 *
 * The mean longitude is kept unwrapped so it can be integrated and interpolated continuously.
 */
using AveragedElements = MeanDsstEquinoctial<frames::primary, MeanElementTheory::DSST>;

/**
 * @brief Mean (orbit-averaged) elements at an epoch
 *
 * Unlike a State, a mean element set is not a position and velocity: it is the outcome of averaging the motion over
 * an orbit, and only maps to an osculating state through a short-periodic model. It carries its epoch so it can be
 * integrated in time by MeanElementIntegrator, which (like Integrator for State) is the only user of its arithmetic.
 */
class MeanElementSet {

    friend class MeanElementSetPartial;
    template <class Derived, class Value, class Rate>
    friend class RungeKuttaIntegrator;
    friend std::ostream& operator<<(std::ostream& os, const MeanElementSet& set);

  public:
    /**
     * @brief Default constructor
     */
    MeanElementSet() = default;

    /**
     * @brief Construct a mean element set
     *
     * @param elements The mean elements
     * @param epoch The epoch the elements describe
     */
    MeanElementSet(const AveragedElements& elements, const Date& epoch);

    /**
     * @brief Get the mean elements
     *
     * @return const AveragedElements& The mean elements
     */
    const AveragedElements& get_elements() const { return _elements; }

    /**
     * @brief Get the epoch
     *
     * @return const Date& The epoch the elements describe
     */
    const Date& get_epoch() const { return _epoch; }

    /**
     * @brief Set the epoch
     *
     * @param epoch The epoch the elements describe
     */
    void set_epoch(const Date& epoch) { _epoch = epoch; }

  private:
    AveragedElements _elements; //!< The mean elements
    Date _epoch;                //!< The epoch the elements describe

    /**
     * @brief Add another set's elements (the epoch is kept)
     *
     * @param other The set to add
     * @return MeanElementSet The sum
     */
    MeanElementSet operator+(const MeanElementSet& other) const;

    /**
     * @brief Add another set's elements in place (the epoch is kept)
     *
     * @param other The set to add
     * @return MeanElementSet& This set
     */
    MeanElementSet& operator+=(const MeanElementSet& other);

    /**
     * @brief Scale the elements (the epoch is kept)
     *
     * @param scalar The scale factor
     * @return MeanElementSet The scaled set
     */
    MeanElementSet operator*(const Unitless& scalar) const;

    /**
     * @brief Divide the elements by a duration, giving their average rate
     *
     * @param time The duration
     * @return MeanElementSetPartial The rates
     */
    MeanElementSetPartial operator/(const Time& time) const;
};

/**
 * @brief The time derivative of a mean element set
 */
class MeanElementSetPartial {

    friend class MeanElementSet;
    template <class Derived, class Value, class Rate>
    friend class RungeKuttaIntegrator;

  public:
    /**
     * @brief Default constructor
     */
    MeanElementSetPartial() = default;

    /**
     * @brief Construct the rates of each element
     *
     * @param semimajorRate The semimajor axis rate
     * @param hRate The rate of h = e sin(omega + Omega)
     * @param kRate The rate of k = e cos(omega + Omega)
     * @param pRate The rate of p = tan(i / 2) sin(Omega)
     * @param qRate The rate of q = tan(i / 2) cos(Omega)
     * @param meanLongitudeRate The mean longitude rate
     */
    MeanElementSetPartial(
        const Velocity& semimajorRate,
        const UnitlessPerTime& hRate,
        const UnitlessPerTime& kRate,
        const UnitlessPerTime& pRate,
        const UnitlessPerTime& qRate,
        const AngularVelocity& meanLongitudeRate
    );

    /**
     * @brief Get the semimajor axis rate
     *
     * @return const Velocity& da/dt
     */
    const Velocity& get_semimajor_rate() const { return _semimajorRate; }

    /**
     * @brief Get the rate of h = e sin(omega + Omega)
     *
     * @return const UnitlessPerTime& dh/dt
     */
    const UnitlessPerTime& get_h_rate() const { return _hRate; }

    /**
     * @brief Get the rate of k = e cos(omega + Omega)
     *
     * @return const UnitlessPerTime& dk/dt
     */
    const UnitlessPerTime& get_k_rate() const { return _kRate; }

    /**
     * @brief Get the rate of p = tan(i / 2) sin(Omega)
     *
     * @return const UnitlessPerTime& dp/dt
     */
    const UnitlessPerTime& get_p_rate() const { return _pRate; }

    /**
     * @brief Get the rate of q = tan(i / 2) cos(Omega)
     *
     * @return const UnitlessPerTime& dq/dt
     */
    const UnitlessPerTime& get_q_rate() const { return _qRate; }

    /**
     * @brief Get the mean longitude rate
     *
     * @return const AngularVelocity& d(lambda)/dt
     */
    const AngularVelocity& get_mean_longitude_rate() const { return _meanLongitudeRate; }

    /**
     * @brief Add another set of rates
     *
     * @param other The rates to add
     * @return MeanElementSetPartial The sum
     */
    MeanElementSetPartial operator+(const MeanElementSetPartial& other) const;

    /**
     * @brief Scale the rates
     *
     * @param scalar The scale factor
     * @return MeanElementSetPartial The scaled rates
     */
    MeanElementSetPartial operator*(const Unitless& scalar) const;

  private:
    Velocity _semimajorRate            = Velocity::zero();        //!< da/dt
    UnitlessPerTime _hRate             = UnitlessPerTime::zero(); //!< dh/dt
    UnitlessPerTime _kRate             = UnitlessPerTime::zero(); //!< dk/dt
    UnitlessPerTime _pRate             = UnitlessPerTime::zero(); //!< dp/dt
    UnitlessPerTime _qRate             = UnitlessPerTime::zero(); //!< dq/dt
    AngularVelocity _meanLongitudeRate = AngularVelocity::zero(); //!< d(lambda)/dt

    /**
     * @brief Integrate the rates over a duration, giving the element change (with a default epoch)
     *
     * @param time The duration
     * @return MeanElementSet The element change
     */
    MeanElementSet operator*(const Time& time) const;
};

/**
 * @brief Print a mean element set
 *
 * @param os The stream
 * @param set The mean element set
 * @return std::ostream& The stream
 */
std::ostream& operator<<(std::ostream& os, const MeanElementSet& set);

} // namespace astro
} // namespace astrea
