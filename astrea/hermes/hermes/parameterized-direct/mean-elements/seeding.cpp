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

#include <hermes/parameterized-direct/mean-elements/seeding.hpp>

#include <algorithm>
#include <array>

#include <mp-units/math.h>

#include <hermes/parameterized-direct/mean-elements/least_squares.hpp>
#include <hermes/trajectory/propagation.hpp>

namespace astrea {
namespace hermes {
namespace mean_elements {

using mp_units::one;
using mp_units::si::unit_symbols::km;

namespace {

const Distance SEMIMAJOR_SCALE = 1.0 * km;     //!< The semimajor-axis change that counts as one unit in the fit
const Unitless ELEMENT_SCALE   = 1.0e-4 * one; //!< The h, k, p or q change that counts as one unit in the fit
const Unitless FIT_WEIGHT = 1.0e-9 * one; //!< Regularisation that only matters for channels the elements cannot see

/**
 * @brief The fitted elements' changes, each scaled to a unitless quantity
 */
using ScaledChange = std::array<Unitless, 5>;

/**
 * @brief Scale the change between two mean element sets
 *
 * @param from The earlier elements
 * @param to The later elements
 * @return ScaledChange The scaled changes in a, h, k, p and q
 */
ScaledChange scale_change(const astro::AveragedElements& from, const astro::AveragedElements& to)
{
    return { (to.get_semimajor() - from.get_semimajor()) / SEMIMAJOR_SCALE,
             (to.get_h() - from.get_h()) / ELEMENT_SCALE,
             (to.get_k() - from.get_k()) / ELEMENT_SCALE,
             (to.get_p() - from.get_p()) / ELEMENT_SCALE,
             (to.get_q() - from.get_q()) / ELEMENT_SCALE };
}

/**
 * @brief Scale the change a rate produces over a duration
 *
 * @param rates The rates
 * @param duration The duration
 * @return ScaledChange The scaled changes in a, h, k, p and q
 */
ScaledChange scale_change(const astro::MeanElementSetPartial& rates, const Time& duration)
{
    return { rates.get_semimajor_rate() * duration / SEMIMAJOR_SCALE,
             rates.get_h_rate() * duration / ELEMENT_SCALE,
             rates.get_k_rate() * duration / ELEMENT_SCALE,
             rates.get_p_rate() * duration / ELEMENT_SCALE,
             rates.get_q_rate() * duration / ELEMENT_SCALE };
}

} // namespace

DutyPlan estimate_seed_duties(
    const Trajectory& seed,
    const std::vector<Time>& segmentDurations,
    const std::vector<ThrustChannel>& channels,
    const Unitless& maxDuty,
    const ChannelDynamics& dynamics,
    astro::Integrator& integrator,
    const astro::Spacecraft& spacecraft,
    std::size_t averagingRevolutions,
    const GravParam& mu
)
{
    const astro::Vehicle coasting(spacecraft);
    const astro::Date seedStart = seed.get_initial_epoch();
    const astro::Date seedEnd   = seed.get_final_epoch();
    const auto measure_at       = [&](const astro::Date& epoch) {
        const astro::State state = get_state_at_epoch(seed, std::min(epoch, seedEnd), integrator, spacecraft);
        return astro::compute_mean_element_set(state, integrator, coasting, averagingRevolutions, 64, mu);
    };

    ChannelDynamics natural = dynamics;
    ChannelDuties zero;
    zero.fill(Unitless::zero());
    natural.set_duties(zero);

    DutyPlan plan{ .segmentDurations = segmentDurations, .duties = {} };
    astro::Date segmentStart        = seedStart;
    astro::MeanElementSet startMean = measure_at(segmentStart);
    for (const Time& duration : segmentDurations) {
        ChannelDuties duties         = zero;
        const astro::Date segmentEnd = segmentStart + duration;
        const Time covered           = std::min(segmentEnd, seedEnd) - segmentStart;
        if (covered > Time::zero()) {
            // What the seed's thrust achieved: its change less the natural drift over the covered time
            const astro::MeanElementSet endMean = measure_at(segmentEnd);
            astro::MeanElementIntegrator naturalIntegrator;
            naturalIntegrator.set_equations_of_motion(natural);
            const astro::MeanElementSet drifted = naturalIntegrator.propagate_no_storage(startMean, covered, coasting);
            const ScaledChange observed         = scale_change(startMean.get_elements(), endMean.get_elements());
            const ScaledChange naturalChange    = scale_change(startMean.get_elements(), drifted.get_elements());

            // Duties d with sum_c d_c x (rate_c x duration) = observed - natural
            LinearisedStep step{ .jacobian = std::vector<std::vector<Unitless>>(5, std::vector<Unitless>(channels.size())),
                                 .residuals   = std::vector<Unitless>(5),
                                 .current     = std::vector<Unitless>(channels.size(), Unitless::zero()),
                                 .lower       = std::vector<Unitless>(channels.size(), -maxDuty),
                                 .upper       = std::vector<Unitless>(channels.size(), maxDuty),
                                 .costWeights = std::vector<Unitless>(channels.size(), FIT_WEIGHT),
                                 .damping     = Unitless::zero() };
            for (std::size_t column = 0; column < channels.size(); ++column) {
                const ScaledChange effect = scale_change(dynamics.compute_channel_rates(startMean, channels[column]), duration);
                for (std::size_t row = 0; row < 5; ++row) {
                    step.jacobian[row][column] = effect[row];
                }
            }
            for (std::size_t row = 0; row < 5; ++row) {
                step.residuals[row] = naturalChange[row] - observed[row];
            }
            const std::vector<Unitless> fitted = solve_bounded_step(step);

            // Keep the segment within the shared-thruster budget
            Unitless total = Unitless::zero();
            for (const Unitless& duty : fitted) {
                total += mp_units::abs(duty);
            }
            const Unitless scale = total > maxDuty ? maxDuty / total : 1.0 * one;
            for (std::size_t column = 0; column < channels.size(); ++column) {
                duties[static_cast<std::size_t>(channels[column])] = fitted[column] * scale;
            }
            startMean = endMean;
        }
        plan.duties.push_back(duties);
        segmentStart = segmentEnd;
    }
    return plan;
}

} // namespace mean_elements
} // namespace hermes
} // namespace astrea
