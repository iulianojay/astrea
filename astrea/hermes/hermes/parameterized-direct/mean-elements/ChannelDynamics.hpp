/**
 * @file ChannelDynamics.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Averaged dynamics of thrust channels time-shared across orbits
 * @date 2026-12-31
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

#include <array>
#include <cstddef>
#include <memory>
#include <vector>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/parameterized-direct/mean-elements/channels.hpp>

namespace astrea {
namespace hermes {
namespace mean_elements {

using ChannelDuties = std::array<Unitless, ALL_CHANNELS.size()>; //!< A signed duty per channel, indexed by ThrustChannel

/**
 * @brief Averaged dynamics of thrust channels time-shared across orbits
 *
 * Each channel fires its full arc pair on a share of the orbits: a signed duty d means a fraction |d| of the orbits,
 * fired in the channel's positive (d > 0) or reversed (d < 0) sense. Averaged over those orbits, the rates are the
 * averaged natural forces plus d times each channel's averaged thrust rate, which is linear in the duties because
 * reversing a channel negates its (first-order) effect.
 */
class ChannelDynamics : public astro::AveragedEquationsOfMotion {
  public:
    /**
     * @brief Construct a new ChannelDynamics
     *
     * @param forces The natural forces to average
     * @param spacecraft The spacecraft that carries the thruster
     * @param thrustAcceleration The thrust acceleration while an arc is on
     * @param arcHalfWidth The half-width of every channel arc
     * @param quadraturePoints The averaging quadrature points per orbit
     */
    ChannelDynamics(
        const astro::ForceModel& forces,
        const astro::Spacecraft& spacecraft,
        const Acceleration& thrustAcceleration,
        const Angle& arcHalfWidth,
        std::size_t quadraturePoints = 64
    );

    /**
     * @brief Set the channel duties
     *
     * @param duties The signed duty of each channel
     */
    void set_duties(const ChannelDuties& duties) { _duties = duties; }

    /**
     * @brief Get the channel duties
     *
     * @return const ChannelDuties& The signed duty of each channel
     */
    const ChannelDuties& get_duties() const { return _duties; }

    /**
     * @brief Compute one channel's averaged thrust rate (fired in its positive sense on every orbit)
     *
     * @param set The mean elements and their epoch
     * @param channel The channel
     * @return astro::MeanElementSetPartial The averaged rate the channel's thrust adds
     */
    astro::MeanElementSetPartial compute_channel_rates(const astro::MeanElementSet& set, ThrustChannel channel) const;

    /**
     * @brief Compute the averaged rates: natural forces plus the duty-weighted channel thrust
     *
     * @param set The mean elements and their epoch
     * @param vehicle The vehicle the natural forces act on
     * @return astro::MeanElementSetPartial The averaged rates
     */
    astro::MeanElementSetPartial compute_rates(const astro::MeanElementSet& set, const astro::Vehicle& vehicle) const override;

    /**
     * @brief Create a deep copy
     *
     * @return std::unique_ptr<astro::AveragedEquationsOfMotion> The copy
     */
    std::unique_ptr<astro::AveragedEquationsOfMotion> clone() const override
    {
        return std::make_unique<ChannelDynamics>(*this);
    }

  private:
    astro::NumericallyAveragedEquationsOfMotion _natural; //!< Averages the natural forces (and the Keplerian motion)
    astro::NumericallyAveragedEquationsOfMotion _thrust;  //!< Averages a channel's thrust alone
    std::vector<astro::Vehicle> _channelVehicles;         //!< Each channel's arc vehicle, in its positive sense
    ChannelDuties _duties;                                //!< The signed duty of each channel
};

} // namespace mean_elements
} // namespace hermes
} // namespace astrea
