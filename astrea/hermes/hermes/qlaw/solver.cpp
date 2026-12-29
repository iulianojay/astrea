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

#include <hermes/qlaw/solver.hpp>

#include <algorithm>
#include <limits>
#include <numbers>
#include <stdexcept>
#include <vector>

#include <mp-units/math.h>

namespace astrea {
namespace hermes {
namespace qlaw {

using mp_units::one;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;

namespace {

// The change of Q per unit delta-v
using LyapunovSensitivity = PerVelocity<LyapunovValue>;

// The rate of change of Q
using LyapunovRate = decltype(std::declval<LyapunovValue>() / std::declval<Time>());

// Control steps are never shorter than this
const Time MIN_CONTROL_STEP = 1.0 * s;

/**
 * @brief The Q-Law Lyapunov function and the control it implies, for one element model
 */
template <class ElementModel>
class LyapunovFunction {
  public:
    using Elements = typename ElementModel::Elements;

    LyapunovFunction(const ElementModel& model, const QLawSettings& settings, const Acceleration& thrustAcceleration) :
        _model(model),
        _settings(settings),
        _thrustAcceleration(thrustAcceleration)
    {
        for (std::size_t ii = 0; ii < settings.fastAngleSamples; ++ii) {
            _sampleAngles.push_back(2.0 * std::numbers::pi * static_cast<double>(ii) / static_cast<double>(settings.fastAngleSamples) * rad);
        }
    }

    LyapunovValue compute_value(const Elements& elements) const
    {
        const auto maxSensitivity = _model.compute_max_sensitivity(elements, _sampleAngles);
        const LyapunovValue weightedSum = _model.compute_weighted_time_to_go(elements, maxSensitivity, _thrustAcceleration);
        const Unitless periapsisRatio = _model.compute_periapsis_radius(elements) / _settings.minPeriapsisRadius;
        const Unitless periapsisPenalty = mp_units::exp(_settings.periapsisPenaltySharpness * (1.0 * one - periapsisRatio));
        return (1.0 * one + _settings.periapsisPenaltyWeight * periapsisPenalty) * weightedSum;
    }

    // dQ/d(delta-v) in each RIC direction at the elements' fast angle; the best thrust direction is against it
    RicComponents<LyapunovSensitivity> compute_control_sensitivity(const Elements& elements) const
    {
        const Velocity& step            = _settings.derivativeVelocityStep;
        const auto elementSensitivities = _model.compute_sensitivities(elements);
        RicComponents<LyapunovSensitivity> sensitivity{};
        for (std::size_t ii = 0; ii < 3; ++ii) {
            const LyapunovValue forward = compute_value(_model.apply_targeted_change(elements, elementSensitivities[ii], step));
            const LyapunovValue backward =
                compute_value(_model.apply_targeted_change(elements, elementSensitivities[ii], -step));
            sensitivity[ii] = (forward - backward) / (2.0 * step);
        }
        return sensitivity;
    }

    // The fastest achievable decrease of Q (negative), thrusting against the control sensitivity
    LyapunovRate compute_best_rate(const RicComponents<LyapunovSensitivity>& sensitivity) const
    {
        return -_thrustAcceleration * mp_units::hypot(sensitivity[0], sensitivity[1], sensitivity[2]);
    }

    // Relative effectivity: 1 at the best place on the orbit to thrust, 0 at the worst
    Unitless compute_relative_effectivity(const Elements& elements, const LyapunovRate& currentRate) const
    {
        LyapunovRate bestRate  = std::numeric_limits<LyapunovRate>::max();
        LyapunovRate worstRate = std::numeric_limits<LyapunovRate>::lowest();
        for (const Angle& fastAngle : _sampleAngles) {
            const LyapunovRate rate =
                compute_best_rate(compute_control_sensitivity(_model.move_to_fast_angle(elements, fastAngle)));
            bestRate  = std::min(bestRate, rate);
            worstRate = std::max(worstRate, rate);
        }
        if (bestRate == worstRate) { return 1.0 * one; }
        return std::clamp<Unitless>((currentRate - worstRate) / (bestRate - worstRate), 0.0 * one, 1.0 * one);
    }

  private:
    const ElementModel& _model;
    QLawSettings _settings;
    Acceleration _thrustAcceleration;
    std::vector<Angle> _sampleAngles;
};

template <class ElementModel>
QLawTransfer fly_qlaw_transfer(
    const ElementModel& model,
    const astro::State& initial,
    const Acceleration& thrustAcceleration,
    astro::Integrator& integrator,
    const astro::Spacecraft& spacecraft,
    const QLawSettings& settings
)
{
    if (thrustAcceleration <= Acceleration::zero()) {
        throw std::invalid_argument("Q-Law needs a positive thrust acceleration.");
    }

    using RicDirection = astro::Direction<astro::frames::dynamic::ric>;
    const LyapunovFunction<ElementModel> lyapunov(model, settings, thrustAcceleration);
    const bool canCoast = settings.effectivityThreshold > 0.0 * one;

    std::vector<QLawControlStep> steps;
    astro::State state = initial;
    bool converged     = false;
    while (true) {
        const auto elements = model.compute_elements(state.in_element_set<astro::Cartesian<astro::frames::primary>>());
        if (model.is_converged(elements)) {
            converged = true;
            break;
        }

        const Time remaining = settings.maxDuration - (state.get_epoch() - initial.get_epoch());
        if (remaining < MIN_CONTROL_STEP) { break; }
        const Time step =
            std::min(std::max(MIN_CONTROL_STEP, settings.controlStepOrbitFraction * model.compute_period(elements)), remaining);

        const auto sensitivity = lyapunov.compute_control_sensitivity(elements);
        const auto magnitude   = mp_units::hypot(sensitivity[0], sensitivity[1], sensitivity[2]);
        if (!mp_units::isfinite(magnitude)) { throw std::runtime_error("Q-Law control became non-finite."); }
        const bool canSteer = magnitude > decltype(magnitude)::zero();

        // With no gradient there is nothing to steer toward; the in-track direction is only a placeholder for the coast
        const RicDirection direction =
            canSteer ? RicDirection{ -sensitivity[0] / magnitude, -sensitivity[1] / magnitude, -sensitivity[2] / magnitude } :
                       RicDirection{ 0.0 * one, 1.0 * one, 0.0 * one };

        // Effectivity is a full orbit scan, so it is only computed when it can switch thrust off
        const Unitless effectivity =
            canCoast && canSteer ? lyapunov.compute_relative_effectivity(elements, lyapunov.compute_best_rate(sensitivity)) :
                                   1.0 * one;
        const bool isThrusting = canSteer && effectivity >= settings.effectivityThreshold;

        const astro::Vehicle vehicle =
            isThrusting ?
                astro::Vehicle(
                    astro::ProfiledThrustVehicle(
                        spacecraft,
                        astro::ThrustProfile(
                            { astro::ThrustInterval{
                                .start = state.get_epoch(), .end = state.get_epoch() + step, .acceleration = thrustAcceleration, .direction = direction } }
                        )
                    )
                ) :
                astro::Vehicle(spacecraft);

        steps.push_back(
            QLawControlStep{ .start         = state.get_epoch(),
                             .duration      = step,
                             .direction     = direction,
                             .isThrusting   = isThrusting,
                             .lyapunovValue = lyapunov.compute_value(elements),
                             .effectivity   = effectivity }
        );
        state = integrator.propagate_no_storage(state, step, vehicle);
    }

    return QLawTransfer(model.describe_targets(), initial, state, thrustAcceleration, std::move(steps), converged);
}

} // namespace

QLawTransfer solve_classical_qlaw_transfer(
    const astro::State& initial,
    const ClassicalQLawTarget& target,
    const Acceleration& thrustAcceleration,
    astro::Integrator& integrator,
    const astro::Spacecraft& spacecraft,
    const QLawSettings& settings,
    const GravParam& mu
)
{
    return fly_qlaw_transfer(ClassicalElementModel(target, mu), initial, thrustAcceleration, integrator, spacecraft, settings);
}

QLawTransfer solve_equinoctial_qlaw_transfer(
    const astro::State& initial,
    const EquinoctialQLawTarget& target,
    const Acceleration& thrustAcceleration,
    astro::Integrator& integrator,
    const astro::Spacecraft& spacecraft,
    const QLawSettings& settings,
    const GravParam& mu
)
{
    return fly_qlaw_transfer(EquinoctialElementModel(target, mu), initial, thrustAcceleration, integrator, spacecraft, settings);
}

} // namespace qlaw
} // namespace hermes
} // namespace astrea
