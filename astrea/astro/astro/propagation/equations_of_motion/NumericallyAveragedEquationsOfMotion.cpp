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

#include <astro/propagation/equations_of_motion/NumericallyAveragedEquationsOfMotion.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>
#include <stdexcept>
#include <vector>

#include <mp-units/math.h>

#include <astro/frames/definitions.hpp>
#include <astro/platforms/Vehicle.hpp>
#include <astro/state/State.hpp>
#include <astro/state/orbital_elements/OsculatingDsstCoordinates.hpp>
#include <astro/utilities/conversions.hpp>

namespace astrea {
namespace astro {

using mp_units::one;
using mp_units::si::unit_symbols::rad;

namespace {

constexpr double VELOCITY_STEP_FRACTION    = 1.0e-4; //!< Central-difference velocity change, as a fraction of the speed
constexpr std::size_t SWITCH_SEARCH_FACTOR = 4;  //!< Thrust is sampled this many times more finely to find its switches
constexpr int SWITCH_BISECTIONS            = 40; //!< Bisections locating each thrust switch (to ~1e-12 of a turn)
constexpr double MAX_PIECE_FRACTION        = 0.125; //!< Longest Gauss-Legendre span, as a fraction of a turn

//! Gauss-Legendre nodes on [-1, 1] and their weights, for the smooth pieces of the thrust between switches
constexpr std::array<double, 8> LEGENDRE_NODES   = { -0.9602898564975363, -0.7966664774136267, -0.5255324099163290,
                                                     -0.1834346424956498, 0.1834346424956498,  0.5255324099163290,
                                                     0.7966664774136267,  0.9602898564975363 };
constexpr std::array<double, 8> LEGENDRE_WEIGHTS = { 0.1012285362903763, 0.2223810344533745, 0.3137066458778873,
                                                     0.3626837833783620, 0.3626837833783620, 0.3137066458778873,
                                                     0.2223810344533745, 0.1012285362903763 };

/**
 * @brief The osculating state whose DSST coordinates equal the mean elements, at another mean longitude
 *
 * @param mean The mean elements
 * @param meanLongitude The mean longitude to place the state at
 * @param mu The gravitational parameter of the central body
 * @return Cartesian<frames::primary> The osculating-equivalent state
 */
Cartesian<frames::primary> build_osculating_equivalent(const AveragedElements& mean, const Angle& meanLongitude, const GravParam& mu)
{
    return Cartesian<frames::primary>(
        OsculatingDsstCoordinates<frames::primary>(mean.get_semimajor(), mean.get_h(), mean.get_k(), mean.get_p(), mean.get_q(), meanLongitude), mu
    );
}

/**
 * @brief Compute the Gauss variations of the DSST coordinates under an acceleration (without the Keplerian mean motion)
 *
 * The central difference of the coordinate conversion along the velocity change the acceleration produces, which is
 * exact for the linear velocity dependence of the variations.
 *
 * @param cartesian The state
 * @param acceleration The perturbing acceleration
 * @param mu The gravitational parameter of the central body
 * @return MeanElementSetPartial The coordinate rates
 */
MeanElementSetPartial
    compute_gauss_variations(const Cartesian<frames::primary>& cartesian, const AccelerationVector<frames::primary>& acceleration, const GravParam& mu)
{
    const Acceleration magnitude = acceleration.norm();
    if (magnitude == Acceleration::zero()) { return MeanElementSetPartial(); }

    const VelocityVector<frames::primary> velocity = cartesian.get_velocity();
    const Time step                                = VELOCITY_STEP_FRACTION * velocity.norm() / magnitude;
    const VelocityVector<frames::primary> deltaV   = acceleration * step;
    const OsculatingDsstCoordinates<frames::primary> plus(Cartesian<frames::primary>(cartesian.get_position(), velocity + deltaV), mu);
    const OsculatingDsstCoordinates<frames::primary> minus(Cartesian<frames::primary>(cartesian.get_position(), velocity - deltaV), mu);
    const Time span = 2.0 * step;

    return MeanElementSetPartial(
        (plus.get_semimajor() - minus.get_semimajor()) / span,
        (plus.get_h() - minus.get_h()) / span,
        (plus.get_k() - minus.get_k()) / span,
        (plus.get_p() - minus.get_p()) / span,
        (plus.get_q() - minus.get_q()) / span,
        wrap_to_pm_pi(plus.get_mean_longitude() - minus.get_mean_longitude()) / span
    );
}

} // namespace

NumericallyAveragedEquationsOfMotion::NumericallyAveragedEquationsOfMotion(const ForceModel& forces, std::size_t quadraturePoints, const GravParam& mu) :
    _forces(forces),
    _quadraturePoints(quadraturePoints),
    _mu(mu)
{
    if (_quadraturePoints < 4) {
        throw std::invalid_argument("Orbit averaging needs at least four quadrature points.");
    }
}

MeanElementSetPartial NumericallyAveragedEquationsOfMotion::compute_rates(const MeanElementSet& set, const Vehicle& vehicle) const
{
    const AveragedElements& mean     = set.get_elements();
    const Distance& semimajor        = mean.get_semimajor();
    const AngularVelocity meanMotion = mp_units::sqrt(_mu / (semimajor * semimajor * semimajor)) * rad;

    return MeanElementSetPartial(
               Velocity::zero(), UnitlessPerTime::zero(), UnitlessPerTime::zero(), UnitlessPerTime::zero(), UnitlessPerTime::zero(), meanMotion
           ) +
           average_forces(set, vehicle) + average_thrust(set, vehicle);
}

MeanElementSetPartial NumericallyAveragedEquationsOfMotion::average_forces(const MeanElementSet& set, const Vehicle& vehicle) const
{
    if (_forces.size() == 0) { return MeanElementSetPartial(); }

    // Smooth forces: equally spaced mean longitudes (equal time steps), which converges spectrally
    const AveragedElements& mean = set.get_elements();
    MeanElementSetPartial sum;
    for (std::size_t sample = 0; sample < _quadraturePoints; ++sample) {
        const Angle longitude = mean.get_mean_longitude() + 2.0 * std::numbers::pi * static_cast<double>(sample) /
                                                                static_cast<double>(_quadraturePoints) * rad;
        const Cartesian<frames::primary> cartesian = build_osculating_equivalent(mean, longitude, _mu);
        const State state(cartesian, set.get_epoch());
        const AccelerationVector<frames::primary> acceleration =
            _forces.compute_perturbations(state, vehicle).force / vehicle.get_mass(state);
        sum = sum + compute_gauss_variations(cartesian, acceleration, _mu);
    }
    return sum * (1.0 / static_cast<double>(_quadraturePoints) * one);
}

MeanElementSetPartial NumericallyAveragedEquationsOfMotion::average_thrust(const MeanElementSet& set, const Vehicle& vehicle) const
{
    const AveragedElements& mean = set.get_elements();
    const Angle start            = mean.get_mean_longitude();
    const Angle turn             = 2.0 * std::numbers::pi * rad;

    // The vehicle's thrust in the local RIC frame, which is piecewise constant for arc thrust
    const auto sample_thrust = [&](const Angle& longitude) {
        const Cartesian<frames::primary> cartesian = build_osculating_equivalent(mean, longitude, _mu);
        const State state(cartesian, set.get_epoch());
        const auto ricFrame = frames::dynamic::ric.instantaneous(cartesian.get_position(), cartesian.get_velocity());
        return ricFrame.rotate_into_this_frame(vehicle.get_control_authority(state).force / vehicle.get_mass(state), set.get_epoch());
    };
    const auto differs = [](const AccelerationVector<frames::dynamic::ric>& lhs,
                            const AccelerationVector<frames::dynamic::ric>& rhs) {
        const Acceleration scale = std::max(lhs.norm(), rhs.norm());
        return scale > Acceleration::zero() && (lhs - rhs).norm() > 1.0e-9 * scale;
    };

    // Find where the thrust switches, on a fine grid refined by bisection
    const std::size_t searchPoints = SWITCH_SEARCH_FACTOR * _quadraturePoints;
    const Angle spacing            = turn / static_cast<double>(searchPoints);
    std::vector<Angle> switches;
    bool anyThrust                                          = false;
    AccelerationVector<frames::dynamic::ric> previousThrust = sample_thrust(start);
    for (std::size_t sample = 1; sample <= searchPoints; ++sample) {
        const Angle longitude                                 = start + static_cast<double>(sample) * spacing;
        const AccelerationVector<frames::dynamic::ric> thrust = sample_thrust(longitude);
        anyThrust |= thrust.norm() > Acceleration::zero() || previousThrust.norm() > Acceleration::zero();
        if (differs(previousThrust, thrust)) {
            Angle lower = longitude - spacing;
            Angle upper = longitude;
            for (int bisection = 0; bisection < SWITCH_BISECTIONS; ++bisection) {
                const Angle middle = 0.5 * (lower + upper);
                if (differs(previousThrust, sample_thrust(middle))) { upper = middle; }
                else {
                    lower = middle;
                }
            }
            switches.push_back(0.5 * (lower + upper));
        }
        previousThrust = thrust;
    }
    if (!anyThrust) { return MeanElementSetPartial(); }

    const auto evaluate_variations = [&](const Angle& longitude) {
        const Cartesian<frames::primary> cartesian = build_osculating_equivalent(mean, longitude, _mu);
        const State state(cartesian, set.get_epoch());
        const AccelerationVector<frames::primary> acceleration =
            vehicle.get_control_authority(state).force / vehicle.get_mass(state);
        return compute_gauss_variations(cartesian, acceleration, _mu);
    };

    // Without switches the thrust is smooth and periodic, which equally spaced samples integrate spectrally
    MeanElementSetPartial sum;
    if (switches.empty()) {
        for (std::size_t sample = 0; sample < _quadraturePoints; ++sample) {
            sum = sum + evaluate_variations(start + turn * (static_cast<double>(sample) / static_cast<double>(_quadraturePoints)));
        }
        return sum * (1.0 / static_cast<double>(_quadraturePoints) * one);
    }

    // Otherwise integrate each piece between switches with Gauss-Legendre, over spans of at most an eighth of a turn
    std::vector<Angle> edges{ start };
    edges.insert(edges.end(), switches.begin(), switches.end());
    edges.push_back(start + turn);
    for (std::size_t piece = 0; piece + 1 < edges.size(); ++piece) {
        const Angle length = edges[piece + 1] - edges[piece];
        if (length <= Angle::zero()) { continue; }
        const auto spanCount =
            static_cast<std::size_t>(std::ceil((length / (MAX_PIECE_FRACTION * turn)).numerical_value_in(one)));
        const Angle halfLength = 0.5 * length / static_cast<double>(spanCount);
        for (std::size_t span = 0; span < spanCount; ++span) {
            const Angle middle = edges[piece] + (2.0 * static_cast<double>(span) + 1.0) * halfLength;
            for (std::size_t node = 0; node < LEGENDRE_NODES.size(); ++node) {
                sum = sum + evaluate_variations(middle + LEGENDRE_NODES[node] * halfLength) *
                                (LEGENDRE_WEIGHTS[node] * halfLength / turn);
            }
        }
    }
    return sum;
}

} // namespace astro
} // namespace astrea
