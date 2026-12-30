/**
 * @file CalibratedSecularDrift.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Secular drift measured from the caller's own dynamics by flying node to node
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

#include <vector>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/secular/SecularDrift.hpp>
#include <hermes/secular/node_crossings.hpp>

namespace astrea {
namespace hermes {
namespace secular {

/**
 * @brief Secular drift measured with the caller's integrator, force model and spacecraft
 *
 * Every force the dynamics include (drag, higher harmonics, third bodies, ...) shows up in the measured rates, so a
 * plan built on this model accounts for them without a separate model of each.
 *
 * Between samples, nodal precession and nodal period are interpolated as power laws of the semimajor axis (exact for
 * their J2 scaling) and the semimajor axis and inclination rates linearly; outside the samples the nearest two are
 * extrapolated the same way. A single sample is scaled with the J2 laws (precession as a^-3.5, period as a^1.5).
 * Samples are taken at one inclination; precession at other inclinations is scaled by cos(i) / cos(i_sample).
 */
class CalibratedSecularDrift : public SecularDriftModel {
  public:
    /**
     * @brief The measured drift of a circular orbit of one size
     */
    struct Sample {
        Distance semimajorAxis; //!< The mean semimajor axis the rates were measured at (averaged over the crossings)
        SecularRates rates;     //!< The measured rates
    };

    /**
     * @brief Measure the drift of an orbit by flying it node to node
     *
     * The Brouwer mean elements at successive ascending node crossings are fitted with straight lines in time, and the
     * nodal period is the average time between crossings.
     *
     * @param start The ascending node crossing to start from
     * @param integrator The integrator (and force model) to fly with
     * @param spacecraft The spacecraft flown
     * @param mu The gravitational parameter of the central body
     * @param revolutions How many revolutions to fly (at least two)
     * @return Sample The crossing-averaged mean semimajor axis and the measured rates
     * @throws std::invalid_argument If fewer than two revolutions are requested
     * @throws std::runtime_error If a node crossing cannot be found
     */
    static Sample measure_sample(
        const NodeCrossing& start,
        astro::Integrator& integrator,
        const astro::Spacecraft& spacecraft,
        const GravParam& mu,
        std::size_t revolutions = 5
    );

    /**
     * @brief Measure the drift at a set of semimajor axes by flying scaled copies of a reference orbit node to node
     *
     * Each sample starts from the reference crossing's state scaled self-similarly to the sampled size (position by
     * a / a_ref, velocity by sqrt(a_ref / a)), at its epoch, and is measured with measure_sample(). Scaling keeps the
     * reference's eccentricity and short-period phase, whose effect on the nodal period and precession would otherwise
     * bias the model against the orbit it is used for.
     *
     * @param reference The crossing the samples are scaled from
     * @param semimajorAxes The mean semimajor axes to sample, relative to the reference's (at least one)
     * @param integrator The integrator (and force model) to fly with
     * @param spacecraft The spacecraft flown
     * @param mu The gravitational parameter of the central body
     * @param revolutions How many revolutions to fly per sample (at least two)
     * @return CalibratedSecularDrift The calibrated model
     * @throws std::invalid_argument If no semimajor axes are given or fewer than two revolutions are requested
     * @throws std::runtime_error If a node crossing cannot be found
     */
    static CalibratedSecularDrift calibrate(
        const NodeCrossing& reference,
        const std::vector<Distance>& semimajorAxes,
        astro::Integrator& integrator,
        const astro::Spacecraft& spacecraft,
        const GravParam& mu,
        std::size_t revolutions = 5
    );

    /**
     * @brief Construct a model from measured samples
     *
     * @param samples The measured samples (at least one; sorted by semimajor axis on construction)
     * @param sampleInclination The inclination the samples were measured at
     * @throws std::invalid_argument If there are no samples
     */
    CalibratedSecularDrift(std::vector<Sample> samples, const Angle& sampleInclination);

    /**
     * @brief Interpolate the measured rates
     *
     * @param semimajorAxis The mean semimajor axis
     * @param inclination The mean inclination
     * @return SecularRates The interpolated (or extrapolated) rates
     */
    SecularRates compute_rates(const Distance& semimajorAxis, const Angle& inclination) const override;

    /**
     * @brief Get the measured samples
     *
     * @return const std::vector<Sample>& The samples, sorted by semimajor axis
     */
    const std::vector<Sample>& get_samples() const { return _samples; }

  private:
    std::vector<Sample> _samples; //!< The measured samples, sorted by semimajor axis
    Angle _sampleInclination;     //!< The inclination the samples were measured at
};

} // namespace secular
} // namespace hermes
} // namespace astrea
