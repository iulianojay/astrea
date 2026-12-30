/**
 * @file RepeatGroundTrackModel.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Orbit-averaged ground-track error model of a repeat ground track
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

#include <cstddef>
#include <memory>
#include <optional>
#include <utility>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/secular/SecularDrift.hpp>

namespace astrea {
namespace hermes {
namespace repeat_ground_track {

/**
 * @brief A quadratic ground-track error (GTE) displacement as a function of elapsed time: t (linear + quadratic t)
 */
class RepeatGroundTrackPolynomial {
  public:
    /**
     * @brief Construct a new RepeatGroundTrackPolynomial
     *
     * @param linearRate The GTE rate at zero elapsed time
     * @param quadraticAcceleration The second-order coefficient (half the GTE acceleration)
     */
    RepeatGroundTrackPolynomial(const Velocity& linearRate, const Acceleration& quadraticAcceleration);

    /**
     * @brief Compute the GTE displacement after a duration
     *
     * @param duration The elapsed time
     * @return Distance The signed GTE displacement
     */
    Distance compute_displacement(const Time& duration) const;

    /**
     * @brief Compute the GTE rate after a duration
     *
     * @param duration The elapsed time
     * @return Velocity The GTE rate
     */
    Velocity compute_gradient(const Time& duration) const;

    /**
     * @brief Get the linear coefficient
     *
     * @return const Velocity& The GTE rate at zero elapsed time
     */
    const Velocity& get_linear_rate() const { return _linearRate; }

    /**
     * @brief Get the quadratic coefficient
     *
     * @return const Acceleration& The second-order coefficient
     */
    const Acceleration& get_quadratic_acceleration() const { return _quadraticAcceleration; }

    /**
     * @brief Compute the smallest and largest displacement reached over a time interval
     *
     * @param firstTime The start of the interval
     * @param lastTime The end of the interval
     * @return std::pair<Distance, Distance> The {minimum, maximum} displacement
     */
    std::pair<Distance, Distance> compute_displacement_bounds(const Time& firstTime, const Time& lastTime) const;

    /**
     * @brief Find the smallest nonnegative time at which the displacement plus a constant is zero
     *
     * @param constant The constant GTE offset in compute_displacement(t) + constant = 0
     * @param maximum An optional upper bound on the returned time
     * @return std::optional<Time> The smallest admissible root, or std::nullopt if there is none
     */
    std::optional<Time> find_nonnegative_root(const Distance& constant, const std::optional<Time>& maximum = std::nullopt) const;

  private:
    Velocity _linearRate;                //!< The GTE rate at zero elapsed time
    Acceleration _quadraticAcceleration; //!< The second-order coefficient
};

/**
 * @brief A repeat-ground-track reference orbit
 */
struct ReferenceOrbit {
    Distance semimajorAxis;  //!< The mean semimajor axis of the reference orbit
    Angle inclination;       //!< The mean inclination of the reference orbit
    std::size_t revolutions; //!< The number of revolutions in one repeat cycle (distinct ground tracks)
};

/**
 * @brief A family of repeat slots, used to restrict the slots a plan may land on (e.g. to one day of a multi-day cycle)
 */
struct RepeatSlotFamily {
    std::size_t modulus = 1; //!< The number of distinct families, at least 1 (1 accepts every slot)
    std::size_t residue = 0; //!< The accepted residue, in [0, modulus)

    /**
     * @brief Check whether a slot belongs to the family
     *
     * @param slot The repeat slot index (may be negative)
     * @return true If (slot - residue) mod modulus is zero
     */
    bool contains(long slot) const;
};

/**
 * @brief The orbit-averaged ground-track error (GTE) of a near-circular orbit relative to a repeat ground track
 *
 * The GTE is the Earth-fixed longitude of the ascending node relative to the reference track, as an equatorial arc
 * length. Each revolution the node moves by (dOmega/dt - wE) T, and the reference track's nodes by
 * (dOmega* /dt - wE) T*, so the GTE drifts at
 *
 *     g(a, i) = R [(dOmega/dt - wE) - (dOmega* /dt - wE) T* / T]
 *
 * with the precession rate and nodal period from a secular drift model. A plan segment that ramps the mean semimajor
 * axis linearly between two waypoints therefore moves the GTE by the ramp-averaged rate times its duration (whatever
 * the duration), plus a quadratic term from the natural inclination drift. The reference tracks repeat every 2 pi R / N
 * along the equator, so landing on any multiple of that spacing reaches the ground track.
 */
class RepeatGroundTrackModel {
  public:
    /**
     * @brief Construct a new RepeatGroundTrackModel
     *
     * @param drift The secular drift model of the orbit (shared so the model can be copied cheaply)
     * @param reference The repeat-ground-track reference orbit
     * @throws std::invalid_argument If the drift model is null, the reference orbit is below the primary's surface, or
     * the reference has no revolutions
     */
    RepeatGroundTrackModel(std::shared_ptr<const secular::SecularDriftModel> drift, const ReferenceOrbit& reference);

    /**
     * @brief Find the semimajor axis of an exact repeat ground track
     *
     * Solves N T(a, i) (wE - dOmega/dt(a, i)) = 2 pi D: N nodal periods last D nodal days.
     *
     * @param drift The secular drift model
     * @param inclination The mean inclination of the orbit
     * @param revolutions The number of revolutions in one repeat cycle
     * @param days The number of nodal days in one repeat cycle
     * @return Distance The mean semimajor axis of the repeat orbit
     * @throws std::invalid_argument If revolutions or days are zero
     * @throws std::runtime_error If the root search does not converge
     */
    static Distance
        find_repeat_semimajor_axis(const secular::SecularDriftModel& drift, const Angle& inclination, std::size_t revolutions, std::size_t days);

    /**
     * @brief Get the secular drift model
     *
     * @return const secular::SecularDriftModel& The drift model
     */
    const secular::SecularDriftModel& get_drift_model() const { return *_drift; }

    /**
     * @brief Get the reference orbit
     *
     * @return const ReferenceOrbit& The repeat-ground-track reference orbit
     */
    const ReferenceOrbit& get_reference() const { return _reference; }

    /**
     * @brief Get the equatorial spacing between neighbouring reference tracks
     *
     * @return Distance 2 pi R / N
     */
    Distance get_repeat_spacing() const;

    /**
     * @brief Compute the ground-track error of a node longitude, wrapped to half the primary's circumference
     *
     * @param nodeLongitude The Earth-fixed longitude of an ascending node
     * @param targetLongitude The Earth-fixed node longitude of the targeted reference track
     * @return Distance The signed GTE, R wrap(longitude - target)
     */
    Distance compute_ground_track_error(const Angle& nodeLongitude, const Angle& targetLongitude) const;

    /**
     * @brief Compute the distance from a ground-track error to the nearest repeat slot
     *
     * @param groundTrackError The signed GTE
     * @return Distance The residual, in [-spacing / 2, spacing / 2)
     */
    Distance compute_slot_residual(const Distance& groundTrackError) const;

    /**
     * @brief Compute the GTE drift rate of an unpowered orbit
     *
     * @param semimajorAxis The mean semimajor axis
     * @param inclination The mean inclination
     * @return Velocity The GTE rate g(a, i)
     */
    Velocity compute_drift_rate(const Distance& semimajorAxis, const Angle& inclination) const;

    /**
     * @brief Build the GTE polynomial of a segment that ramps the mean semimajor axis linearly between two values
     *
     * The linear coefficient is g averaged over the ramp (composite Simpson's rule), which is independent of the
     * segment's duration; the quadratic coefficient is half of dg/di times the natural inclination rate, both at the
     * middle of the ramp.
     *
     * @param initialSemimajorAxis The mean semimajor axis at the start of the segment
     * @param finalSemimajorAxis The mean semimajor axis at the end of the segment
     * @param inclination The mean inclination at the start of the segment
     * @return RepeatGroundTrackPolynomial The GTE displacement as a function of the segment's duration
     */
    RepeatGroundTrackPolynomial
        build_segment_polynomial(const Distance& initialSemimajorAxis, const Distance& finalSemimajorAxis, const Angle& inclination) const;

    /**
     * @brief Find the semimajor axis at which an orbit of the given inclination holds its ground track (g(a, i) = 0)
     *
     * Equal to the reference semimajor axis when the inclinations match.
     *
     * @param inclination The mean inclination
     * @return Distance The stable mean semimajor axis
     * @throws std::runtime_error If the root search does not converge
     */
    Distance find_stable_semimajor_axis(const Angle& inclination) const;

    /**
     * @brief Find the semimajor axis whose modelled nodal period matches a measured one
     *
     * The ground-track drift depends on the semimajor axis through the nodal period (precession is far less sensitive),
     * so this is the semimajor axis to plan from: it absorbs any bias between a single mean-element conversion and the
     * drift model's own definition of the semimajor axis.
     *
     * @param nodalPeriod The measured nodal period
     * @param inclination The mean inclination
     * @return Distance The semimajor axis with that nodal period
     * @throws std::runtime_error If the root search does not converge
     */
    Distance find_semimajor_axis_for_nodal_period(const Time& nodalPeriod, const Angle& inclination) const;

  private:
    std::shared_ptr<const secular::SecularDriftModel> _drift; //!< The secular drift model
    ReferenceOrbit _reference;                                //!< The reference orbit
    secular::SecularRates _referenceRates;                    //!< The drift rates of the reference orbit
    Distance _equatorialRadius;                               //!< The primary's equatorial radius
    AngularVelocity _rotationRate;                            //!< The primary's rotation rate
};

} // namespace repeat_ground_track
} // namespace hermes
} // namespace astrea
