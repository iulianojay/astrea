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

#include <numbers>
#include <stdexcept>

#include <mp-units/math.h>

#include <astro/platforms/Vehicle.hpp>
#include <astro/state/State.hpp>
#include <astro/state/orbital_elements/OsculatingDsstCoordinates.hpp>
#include <astro/utilities/conversions.hpp>

namespace astrea {
namespace astro {

using mp_units::one;
using mp_units::si::unit_symbols::rad;

namespace {

constexpr double VELOCITY_STEP_FRACTION = 1.0e-4; //!< Central-difference velocity change, as a fraction of the speed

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

    Velocity semimajorRate            = Velocity::zero();
    UnitlessPerTime hRate             = UnitlessPerTime::zero();
    UnitlessPerTime kRate             = UnitlessPerTime::zero();
    UnitlessPerTime pRate             = UnitlessPerTime::zero();
    UnitlessPerTime qRate             = UnitlessPerTime::zero();
    AngularVelocity meanLongitudeRate = AngularVelocity::zero();

    for (std::size_t sample = 0; sample < _quadraturePoints; ++sample) {
        // Equally spaced in mean longitude, so equally spaced in time
        // First order: the forces act on the osculating state whose coordinates equal the mean elements
        const OsculatingDsstCoordinates<frames::primary> osculating(
            mean.get_semimajor(),
            mean.get_h(),
            mean.get_k(),
            mean.get_p(),
            mean.get_q(),
            mean.get_mean_longitude() + 2.0 * std::numbers::pi * static_cast<double>(sample) / static_cast<double>(_quadraturePoints) * rad
        );
        const Cartesian<frames::primary> cartesian(osculating, _mu);
        const State state(cartesian, set.get_epoch());

        // Perturbing acceleration: the force model plus whatever the vehicle commands
        const Perturbation perturbation = (_forces.size() > 0) ? _forces.compute_perturbations(state, vehicle) : Perturbation();
        const Perturbation control = vehicle.get_control_authority(state);
        const AccelerationVector<frames::primary> acceleration = (perturbation.force + control.force) / vehicle.get_mass(state);
        const Acceleration magnitude = acceleration.norm();
        if (magnitude == Acceleration::zero()) { continue; }

        // Gauss variations: the element change per unit velocity change along the acceleration, times its magnitude
        const VelocityVector<frames::primary> velocity = cartesian.get_velocity();
        const Time step                                = VELOCITY_STEP_FRACTION * velocity.norm() / magnitude;
        const VelocityVector<frames::primary> deltaV   = acceleration * step;
        const OsculatingDsstCoordinates<frames::primary> plus(Cartesian<frames::primary>(cartesian.get_position(), velocity + deltaV), _mu);
        const OsculatingDsstCoordinates<frames::primary> minus(Cartesian<frames::primary>(cartesian.get_position(), velocity - deltaV), _mu);
        const Time span = 2.0 * step;

        semimajorRate += (plus.get_semimajor() - minus.get_semimajor()) / span;
        hRate += (plus.get_h() - minus.get_h()) / span;
        kRate += (plus.get_k() - minus.get_k()) / span;
        pRate += (plus.get_p() - minus.get_p()) / span;
        qRate += (plus.get_q() - minus.get_q()) / span;
        meanLongitudeRate += wrap_to_pm_pi(plus.get_mean_longitude() - minus.get_mean_longitude()) / span;
    }

    const double count = static_cast<double>(_quadraturePoints);
    return MeanElementSetPartial(semimajorRate / count, hRate / count, kRate / count, pRate / count, qRate / count, meanMotion + meanLongitudeRate / count);
}

} // namespace astro
} // namespace astrea
