/*
 * The GNU Lesser General Public License (LGPL)
 *
 * Copyright (c) 2026 Jay Iuliano
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 */

#include <astro/state/mean_elements/mean_element_averaging.hpp>

#include <numbers>
#include <stdexcept>
#include <vector>

#include <mp-units/math.h>

#include <astro/platforms/Vehicle.hpp>
#include <astro/propagation/numerical/Integrator.hpp>
#include <astro/state/State.hpp>
#include <astro/state/orbital_elements/OsculatingDsstCoordinates.hpp>
#include <astro/utilities/conversions.hpp>

namespace astrea {
namespace astro {

using mp_units::one;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;

namespace {

constexpr int AVERAGING_PASSES = 2; //!< The first pass uses the osculating period, the second the fitted mean motion

/**
 * @brief The result of one averaging pass
 */
struct AveragingPass {
    AveragedElements elements;  //!< The averaged elements at the epoch
    AngularVelocity meanMotion; //!< The fitted mean longitude rate
};

/**
 * @brief Average the trajectory over a window centred on the state's epoch
 *
 * @param state The state
 * @param integrator The integrator
 * @param vehicle The vehicle
 * @param window The window length (whole revolutions)
 * @param sampleCount The number of equally spaced samples
 * @param mu The gravitational parameter of the central body
 * @return AveragingPass The averaged elements and the fitted mean motion
 */
AveragingPass
    average_window(const State& state, Integrator& integrator, const Vehicle& vehicle, const Time& window, std::size_t sampleCount, const GravParam& mu)
{
    Distance semimajorSum = Distance::zero();
    Unitless hSum         = Unitless::zero();
    Unitless kSum         = Unitless::zero();
    Unitless pSum         = Unitless::zero();
    Unitless qSum         = Unitless::zero();

    // The mean longitude is unwrapped sample to sample (each step is well under half a turn) and fitted with a line
    std::vector<Time> times;
    std::vector<Angle> longitudes;
    times.reserve(sampleCount);
    longitudes.reserve(sampleCount);

    for (std::size_t sample = 0; sample < sampleCount; ++sample) {
        const Time offset = -0.5 * window + static_cast<double>(sample) / static_cast<double>(sampleCount) * window;
        const State flown = (offset == Time::zero()) ? state : integrator.propagate_no_storage(state, offset, vehicle);
        const OsculatingDsstCoordinates<frames::primary> coordinates(flown.in_element_set<Cartesian<frames::primary>>(), mu);

        semimajorSum += coordinates.get_semimajor();
        hSum += coordinates.get_h();
        kSum += coordinates.get_k();
        pSum += coordinates.get_p();
        qSum += coordinates.get_q();

        const Angle longitude = longitudes.empty() ?
                                    coordinates.get_mean_longitude() :
                                    longitudes.back() + wrap_to_pm_pi(coordinates.get_mean_longitude() - longitudes.back());
        times.push_back(offset);
        longitudes.push_back(longitude);
    }

    // Least-squares line through the mean longitude; its value at the epoch (offset zero) is the mean longitude
    Time meanTime       = Time::zero();
    Angle meanLongitude = Angle::zero();
    for (std::size_t sample = 0; sample < sampleCount; ++sample) {
        meanTime += times[sample];
        meanLongitude += longitudes[sample];
    }
    const double count = static_cast<double>(sampleCount);
    meanTime /= count;
    meanLongitude /= count;

    auto covariance = (times.front() - meanTime) * (longitudes.front() - meanLongitude) * 0.0;
    auto variance   = (times.front() - meanTime) * (times.front() - meanTime) * 0.0;
    for (std::size_t sample = 0; sample < sampleCount; ++sample) {
        covariance += (times[sample] - meanTime) * (longitudes[sample] - meanLongitude);
        variance += (times[sample] - meanTime) * (times[sample] - meanTime);
    }
    const AngularVelocity meanMotion = covariance / variance;

    return AveragingPass{ .elements = AveragedElements(
                              semimajorSum / count, hSum / count, kSum / count, pSum / count, qSum / count, wrap_angle(meanLongitude - meanMotion * meanTime)
                          ),
                          .meanMotion = meanMotion };
}

} // namespace

MeanElementSet
    compute_mean_element_set(const State& state, Integrator& integrator, const Vehicle& vehicle, std::size_t revolutions, std::size_t samplesPerRevolution, const GravParam& mu)
{
    if (revolutions < 1 || samplesPerRevolution < 8) {
        throw std::invalid_argument("Mean element averaging needs at least one revolution and eight samples per revolution.");
    }
    const std::size_t sampleCount = revolutions * samplesPerRevolution;

    // First pass over the osculating period, then over the fitted mean motion's period
    const OsculatingDsstCoordinates<frames::primary> osculating(state.in_element_set<Cartesian<frames::primary>>(), mu);
    const Distance& semimajor = osculating.get_semimajor();
    Time period               = 2.0 * std::numbers::pi * mp_units::sqrt(semimajor * semimajor * semimajor / mu);

    AveragingPass pass{ .elements = AveragedElements(), .meanMotion = AngularVelocity::zero() };
    for (int iteration = 0; iteration < AVERAGING_PASSES; ++iteration) {
        pass   = average_window(state, integrator, vehicle, static_cast<double>(revolutions) * period, sampleCount, mu);
        period = 2.0 * std::numbers::pi * rad / pass.meanMotion;
    }
    return MeanElementSet(pass.elements, state.get_epoch());
}

} // namespace astro
} // namespace astrea
