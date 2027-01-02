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

#include <hermes/parameterized-direct/mean-elements/ChannelDynamics.hpp>

#include <mp-units/math.h>

namespace astrea {
namespace hermes {
namespace mean_elements {

using mp_units::one;
using mp_units::si::unit_symbols::rad;

ChannelDynamics::ChannelDynamics(
    const astro::ForceModel& forces,
    const astro::Spacecraft& spacecraft,
    const Acceleration& thrustAcceleration,
    const Angle& arcHalfWidth,
    std::size_t quadraturePoints
) :
    _natural(forces, quadraturePoints),
    _thrust(astro::ForceModel(), quadraturePoints)
{
    _duties.fill(Unitless::zero());
    _channelVehicles.reserve(ALL_CHANNELS.size());
    for (const ThrustChannel channel : ALL_CHANNELS) {
        _channelVehicles.emplace_back(
            astro::ArcThrustVehicle(spacecraft, build_channel_arcs(channel, true, thrustAcceleration, arcHalfWidth))
        );
    }
}

astro::MeanElementSetPartial ChannelDynamics::compute_channel_rates(const astro::MeanElementSet& set, ThrustChannel channel) const
{
    // The thrust-only average includes the Keplerian mean motion, which belongs to the natural rates
    const Distance& semimajor        = set.get_elements().get_semimajor();
    const GravParam mu               = astro::get_mu<astro::frames::primary.origin>();
    const AngularVelocity meanMotion = mp_units::sqrt(mu / (semimajor * semimajor * semimajor)) * rad;
    const astro::MeanElementSetPartial keplerian(
        Velocity::zero(), UnitlessPerTime::zero(), UnitlessPerTime::zero(), UnitlessPerTime::zero(), UnitlessPerTime::zero(), -meanMotion
    );
    return _thrust.compute_rates(set, _channelVehicles[static_cast<std::size_t>(channel)]) + keplerian;
}

astro::MeanElementSetPartial ChannelDynamics::compute_rates(const astro::MeanElementSet& set, const astro::Vehicle& vehicle) const
{
    astro::MeanElementSetPartial rates = _natural.compute_rates(set, vehicle);
    for (const ThrustChannel channel : ALL_CHANNELS) {
        const Unitless& duty = _duties[static_cast<std::size_t>(channel)];
        if (duty == Unitless::zero()) { continue; }
        rates = rates + compute_channel_rates(set, channel) * duty;
    }
    return rates;
}

} // namespace mean_elements
} // namespace hermes
} // namespace astrea
