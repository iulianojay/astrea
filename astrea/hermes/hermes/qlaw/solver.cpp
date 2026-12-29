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

#include <hermes/trajectory/propagation.hpp>

namespace astrea {
namespace hermes {
namespace qlaw {

using mp_units::one;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;

namespace {

/**
 * @brief The change of Q per unit delta-v
 */
using LyapunovSensitivity = PerVelocity<LyapunovValue>;

/**
 * @brief The rate of change of Q
 */
using LyapunovRate = decltype(std::declval<LyapunovValue>() / std::declval<Time>());

const Time MIN_CONTROL_STEP = 1.0 * s; //!< Control steps are never shorter than this

/**
 * @brief The Q-Law Lyapunov function and the control it implies, for one element model
 *
 * @tparam ElementModel The element model (ClassicalElementModel or EquinoctialElementModel) Q is built on
 */
template <class ElementModel>
class LyapunovFunction {
  public:
    /**
     * @brief The element set of the model
     */
    using Elements = typename ElementModel::Elements;

    /**
     * @brief Construct a new LyapunovFunction
     *
     * @param model The element model; it must outlive this object, which holds a reference to it
     * @param settings Solver settings (penalty, finite-difference step and fast-angle sample count are used)
     * @param thrustAcceleration The constant thrust acceleration
     */
    LyapunovFunction(const ElementModel& model, const QLawSettings& settings, const Acceleration& thrustAcceleration) :
        _model(model),
        _settings(settings),
        _thrustAcceleration(thrustAcceleration)
    {
        // Evenly spaced fast angles in [0, 2 pi), used for maximum rates and the effectivity scan
        for (std::size_t ii = 0; ii < settings.fastAngleSamples; ++ii) {
            _sampleAngles.push_back(2.0 * std::numbers::pi * static_cast<double>(ii) / static_cast<double>(settings.fastAngleSamples) * rad);
        }
    }

    /**
     * @brief Compute Q = (1 + W_p P) sum_oe W_oe S_oe ((oe - oe_T) / oe_dot_max)^2
     *
     * P = exp(k (1 - r_p / r_p_min)) grows sharply as the periapsis drops below the minimum.
     *
     * @param elements The osculating elements
     * @return LyapunovValue The value of Q
     */
    LyapunovValue compute_value(const Elements& elements) const
    {
        const auto maxSensitivity = _model.compute_max_sensitivity(elements, _sampleAngles);
        const LyapunovValue weightedSum = _model.compute_weighted_time_to_go(elements, maxSensitivity, _thrustAcceleration);

        const Unitless periapsisRatio = _model.compute_periapsis_radius(elements) / _settings.minPeriapsisRadius;
        const Unitless periapsisPenalty = mp_units::exp(_settings.periapsisPenaltySharpness * (1.0 * one - periapsisRatio));
        return (1.0 * one + _settings.periapsisPenaltyWeight * periapsisPenalty) * weightedSum;
    }

    /**
     * @brief Compute dQ/d(delta-v) in each RIC direction at the elements' fast angle
     *
     * Each component is a central difference that applies +/- one derivative step of delta-v to the targeted
     * elements. The best thrust direction is against this gradient.
     *
     * @param elements The osculating elements
     * @return RicComponents<LyapunovSensitivity> The radial, in-track and cross-track components of dQ/d(delta-v)
     */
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

    /**
     * @brief Compute the fastest achievable rate of change of Q, thrusting against the control sensitivity
     *
     * @param sensitivity The control sensitivity, from compute_control_sensitivity
     * @return LyapunovRate The best rate of change of Q (zero or negative)
     */
    LyapunovRate compute_best_rate(const RicComponents<LyapunovSensitivity>& sensitivity) const
    {
        return -_thrustAcceleration * mp_units::hypot(sensitivity[0], sensitivity[1], sensitivity[2]);
    }

    /**
     * @brief Compute the relative effectivity of thrusting now: 1 at the best place on the orbit to thrust, 0 at the worst
     *
     * The best and worst achievable rates are found by scanning every sampled fast angle, so this is expensive.
     *
     * @param elements The osculating elements
     * @param currentRate The best achievable rate of change of Q at the current fast angle
     * @return Unitless The relative effectivity, clamped to [0, 1] (1 if the rate does not vary around the orbit)
     */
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
    const ElementModel& _model;       //!< The element model Q is built on
    QLawSettings _settings;           //!< Solver settings
    Acceleration _thrustAcceleration; //!< The constant thrust acceleration
    std::vector<Angle> _sampleAngles; //!< Fast angles sampled around the orbit
};

/**
 * @brief Fly a Q-Law transfer with any element model
 *
 * Each iteration checks convergence, picks a step of a fixed fraction of the osculating period (never shorter than
 * the minimum control step), holds the Q-minimizing RIC thrust direction (or coasts) for that step, and propagates. The
 * loop stops on convergence or when less than the minimum control step remains of the maximum duration.
 *
 * @tparam ElementModel The element model (ClassicalElementModel or EquinoctialElementModel)
 * @param model The element model holding the targets
 * @param initial The initial state
 * @param thrustAcceleration The constant thrust acceleration (constant mass)
 * @param integrator The integrator used to fly each control step
 * @param spacecraft The spacecraft flown
 * @param settings Solver settings
 * @return QLawTransfer The flown control and whether it converged before maxDuration
 * @throws std::invalid_argument If the thrust acceleration is not positive
 * @throws std::runtime_error If the control becomes non-finite
 */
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
        // Stop as soon as the osculating orbit is within tolerance of the target
        const auto elements = model.compute_elements(state.in_element_set<astro::Cartesian<astro::frames::primary>>());
        if (model.is_converged(elements)) {
            converged = true;
            break;
        }

        // Clip the step to the time left; stop once too little remains for a meaningful step
        const Time remaining = settings.maxDuration - (state.get_epoch() - initial.get_epoch());
        if (remaining < MIN_CONTROL_STEP) { break; }
        const Time step = snap_duration_to_date_resolution(
            state.get_epoch(),
            std::min(std::max(MIN_CONTROL_STEP, settings.controlStepOrbitFraction * model.compute_period(elements)), remaining)
        );

        // Thrust against the gradient of Q in the RIC frame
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

        // Fly the step with a single constant-direction thrust interval, or ballistically when coasting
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

// The public solvers only differ in the element model; the model's constructor validates the targets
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
