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

#include <hermes/secular/CalibratedSecularDrift.hpp>

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

#include <mp-units/math.h>
#include <mp-units/systems/si/math.h>

#include <astro/utilities/conversions.hpp>

namespace astrea {
namespace hermes {
namespace secular {

using mp_units::one;

namespace {

/**
 * @brief Fit a straight line to samples and return its slope (least squares)
 *
 * @tparam Value The sampled quantity type
 * @param times The sample times, relative to any origin
 * @param values The sampled values
 * @return auto The slope, in Value per Time
 */
template <class Value>
auto fit_slope(const std::vector<Time>& times, const std::vector<Value>& values)
{
    Time meanTime   = Time::zero();
    Value meanValue = values.front() * 0.0;
    for (std::size_t ii = 0; ii < times.size(); ++ii) {
        meanTime += times[ii];
        meanValue += values[ii];
    }
    meanTime /= static_cast<double>(times.size());
    meanValue /= static_cast<double>(values.size());

    auto covariance = (times.front() - meanTime) * (values.front() - meanValue) * 0.0;
    auto variance   = (times.front() - meanTime) * (times.front() - meanTime) * 0.0;
    for (std::size_t ii = 0; ii < times.size(); ++ii) {
        covariance += (times[ii] - meanTime) * (values[ii] - meanValue);
        variance += (times[ii] - meanTime) * (times[ii] - meanTime);
    }
    return covariance / variance;
}

/**
 * @brief Interpolate a quantity as a power law of the semimajor axis between two samples
 *
 * Falls back to linear interpolation when the two values do not share a sign (a power law cannot pass through zero).
 *
 * @tparam Value The interpolated quantity type
 * @param lowerAxis The first sample's semimajor axis
 * @param lowerValue The first sample's value
 * @param upperAxis The second sample's semimajor axis
 * @param upperValue The second sample's value
 * @param semimajorAxis Where to interpolate (or extrapolate)
 * @return Value The interpolated value
 */
template <class Value>
Value interpolate_power_law(const Distance& lowerAxis, const Value& lowerValue, const Distance& upperAxis, const Value& upperValue, const Distance& semimajorAxis)
{
    const double lowerNumber = lowerValue.numerical_value_in(lowerValue.unit);
    const double upperNumber = upperValue.numerical_value_in(lowerValue.unit);
    if (lowerNumber * upperNumber <= 0.0) {
        return lowerValue + (upperValue - lowerValue) * ((semimajorAxis - lowerAxis) / (upperAxis - lowerAxis));
    }

    // value = lowerValue (a / a_lower)^k with k fitted through both samples
    const double exponent = std::log(upperNumber / lowerNumber) / std::log((upperAxis / lowerAxis).numerical_value_in(one));
    return lowerValue * std::pow((semimajorAxis / lowerAxis).numerical_value_in(one), exponent);
}

} // namespace

CalibratedSecularDrift::Sample CalibratedSecularDrift::measure_sample(
    const NodeCrossing& start,
    astro::Integrator& integrator,
    const astro::Spacecraft& spacecraft,
    const GravParam& mu,
    std::size_t revolutions
)
{
    if (revolutions < 2) { throw std::invalid_argument("Measuring the secular drift needs at least two revolutions."); }

    // Mean elements at successive crossings, with the node unwrapped so it can be fitted across 2 pi
    std::vector<Time> times;
    std::vector<Distance> axes;
    std::vector<Angle> inclinations;
    std::vector<Angle> rightAscensions;
    NodeCrossing crossing        = start;
    const astro::Date firstEpoch = crossing.state.get_epoch();
    Angle unwrappedNode          = crossing.meanRightAscension;
    for (std::size_t revolution = 0; revolution <= revolutions; ++revolution) {
        if (revolution > 0) {
            const Angle previousNode = crossing.meanRightAscension;
            crossing                 = find_next_ascending_node(crossing.state, integrator, spacecraft, mu);
            unwrappedNode += astro::wrap_to_pm_pi(crossing.meanRightAscension - previousNode);
        }
        times.push_back(crossing.state.get_epoch() - firstEpoch);
        axes.push_back(crossing.meanSemimajorAxis);
        inclinations.push_back(crossing.meanInclination);
        rightAscensions.push_back(unwrappedNode);
    }

    Distance meanAxis = Distance::zero();
    for (const Distance& axis : axes) {
        meanAxis += axis;
    }
    return Sample{ .semimajorAxis = meanAxis / static_cast<double>(axes.size()),
                   .rates         = { .semimajorAxisRate  = fit_slope(times, axes),
                                      .inclinationRate    = fit_slope(times, inclinations),
                                      .rightAscensionRate = fit_slope(times, rightAscensions),
                                      .nodalPeriod        = times.back() / static_cast<double>(revolutions) } };
}

CalibratedSecularDrift CalibratedSecularDrift::calibrate(
    const NodeCrossing& reference,
    const std::vector<Distance>& semimajorAxes,
    astro::Integrator& integrator,
    const astro::Spacecraft& spacecraft,
    const GravParam& mu,
    std::size_t revolutions
)
{
    if (semimajorAxes.empty()) {
        throw std::invalid_argument("Calibrating the secular drift needs at least one semimajor axis.");
    }
    if (revolutions < 2) {
        throw std::invalid_argument("Calibrating the secular drift needs at least two revolutions per sample.");
    }

    std::vector<Sample> samples;
    for (const Distance& semimajorAxis : semimajorAxes) {
        // The reference state scaled self-similarly to this size keeps its eccentricity and short-period phase
        const Unitless scale = semimajorAxis / reference.meanSemimajorAxis;
        const astro::Cartesian<astro::frames::primary> cartesian =
            reference.state.in_element_set<astro::Cartesian<astro::frames::primary>>();
        const astro::Cartesian<astro::frames::primary> scaled(cartesian.get_position() * scale, cartesian.get_velocity() / mp_units::sqrt(scale));
        const NodeCrossing crossing = describe_node_crossing(astro::State{ scaled, reference.state.get_epoch() }, mu);
        samples.push_back(measure_sample(crossing, integrator, spacecraft, mu, revolutions));
    }
    return CalibratedSecularDrift(std::move(samples), reference.meanInclination);
}

CalibratedSecularDrift::CalibratedSecularDrift(std::vector<Sample> samples, const Angle& sampleInclination) :
    _samples(std::move(samples)),
    _sampleInclination(sampleInclination)
{
    if (_samples.empty()) { throw std::invalid_argument("A calibrated secular drift needs at least one sample."); }
    std::sort(_samples.begin(), _samples.end(), [](const Sample& lhs, const Sample& rhs) {
        return lhs.semimajorAxis < rhs.semimajorAxis;
    });
}

SecularRates CalibratedSecularDrift::compute_rates(const Distance& semimajorAxis, const Angle& inclination) const
{
    SecularRates rates;
    if (_samples.size() == 1) {
        // J2 scaling laws from the single sample
        const Sample& sample = _samples.front();
        const double ratio   = (semimajorAxis / sample.semimajorAxis).numerical_value_in(one);
        rates                = sample.rates;
        rates.rightAscensionRate *= std::pow(ratio, -3.5);
        rates.nodalPeriod *= std::pow(ratio, 1.5);
    }
    else {
        // The bracketing pair, or the nearest pair outside the sampled range
        const auto upperIt =
            std::upper_bound(_samples.begin() + 1, _samples.end() - 1, semimajorAxis, [](const Distance& axis, const Sample& sample) {
                return axis < sample.semimajorAxis;
            });
        const Sample& upper     = *upperIt;
        const Sample& lower     = *(upperIt - 1);
        const Unitless fraction = (semimajorAxis - lower.semimajorAxis) / (upper.semimajorAxis - lower.semimajorAxis);

        rates.semimajorAxisRate =
            lower.rates.semimajorAxisRate + (upper.rates.semimajorAxisRate - lower.rates.semimajorAxisRate) * fraction;
        rates.inclinationRate = lower.rates.inclinationRate + (upper.rates.inclinationRate - lower.rates.inclinationRate) * fraction;
        rates.rightAscensionRate =
            interpolate_power_law(lower.semimajorAxis, lower.rates.rightAscensionRate, upper.semimajorAxis, upper.rates.rightAscensionRate, semimajorAxis);
        rates.nodalPeriod =
            interpolate_power_law(lower.semimajorAxis, lower.rates.nodalPeriod, upper.semimajorAxis, upper.rates.nodalPeriod, semimajorAxis);
    }

    // Nodal precession scales with cos(i) (J2)
    const Unitless sampleCosine = mp_units::si::cos(_sampleInclination);
    if (mp_units::abs(sampleCosine) > 1.0e-12 * one) {
        rates.rightAscensionRate *= mp_units::si::cos(inclination) / sampleCosine;
    }
    return rates;
}

} // namespace secular
} // namespace hermes
} // namespace astrea
