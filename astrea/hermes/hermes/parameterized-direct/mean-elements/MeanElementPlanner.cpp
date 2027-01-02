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

#include <hermes/parameterized-direct/mean-elements/MeanElementPlanner.hpp>

#include <algorithm>
#include <cmath>
#include <numbers>
#include <numeric>
#include <stdexcept>

#include <mp-units/math.h>

#include <hermes/parameterized-direct/mean-elements/least_squares.hpp>

namespace astrea {
namespace hermes {
namespace mean_elements {

using mp_units::one;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::rad;

namespace {

const Unitless INITIAL_DAMPING = 1.0e-3 * one; //!< Levenberg-Marquardt damping of the first step
const Unitless DAMPING_GROWTH = 10.0 * one; //!< Damping multiplier after a rejected step (and divisor after an accepted one)
constexpr int MAX_REJECTED_STEPS = 8;       //!< Damping increases tried before an iteration gives up

/**
 * @brief The planner's objective: half the squared residuals plus the weighted squared decisions
 *
 * @param residuals The tolerance-scaled residuals
 * @param decisions The decisions
 * @param weights The decision weights
 * @return Unitless The cost
 */
Unitless compute_cost(const std::vector<Unitless>& residuals, const std::vector<Unitless>& decisions, const std::vector<Unitless>& weights)
{
    Unitless cost = Unitless::zero();
    for (const Unitless& residual : residuals) {
        cost += 0.5 * residual * residual;
    }
    for (std::size_t index = 0; index < decisions.size(); ++index) {
        cost += 0.5 * weights[index] * decisions[index] * decisions[index];
    }
    return cost;
}

/**
 * @brief Check whether every residual is within its tolerance
 *
 * @param residuals The tolerance-scaled residuals
 * @return true If all are within +/- 1
 */
bool are_goals_met(const std::vector<Unitless>& residuals)
{
    return std::all_of(residuals.begin(), residuals.end(), [](const Unitless& residual) {
        return mp_units::abs(residual) <= 1.0 * one;
    });
}

} // namespace

Time DutyPlan::get_total_duration() const
{
    return std::accumulate(segmentDurations.begin(), segmentDurations.end(), Time::zero());
}

MeanElementPlanner::MeanElementPlanner(
    const astro::MeanElementSet& start,
    const MeanElementTarget& target,
    const astro::Spacecraft& spacecraft,
    const Acceleration& thrustAcceleration,
    const PlannerSettings& settings
) :
    _start(start),
    _target(target),
    _spacecraft(spacecraft),
    _thrustAcceleration(thrustAcceleration),
    _settings(settings),
    _dynamics(settings.forces, spacecraft, thrustAcceleration, settings.arcHalfWidth, settings.quadraturePoints)
{
    if (_settings.segmentDurations.empty() || _settings.channels.empty() || count_goals(_target) == 0) {
        throw std::invalid_argument("The mean-element planner needs segments, channels and at least one goal.");
    }
    for (const Time& duration : _settings.segmentDurations) {
        if (duration <= Time::zero()) {
            throw std::invalid_argument("Every planning segment needs a positive duration.");
        }
    }
    if (_settings.arcHalfWidth <= Angle::zero() || _settings.arcHalfWidth > 45.0 * deg) {
        throw std::invalid_argument("Channel arcs need a half-width in (0, 45] deg so the arcs of an orbit never overlap.");
    }
    if (_settings.maxDuty <= 0.0 * one || _settings.maxDuty > 1.0 * one || _thrustAcceleration <= Acceleration::zero()) {
        throw std::invalid_argument("The planner needs a maximum duty in (0, 1] and a positive thrust acceleration.");
    }
}

astro::MeanElementHistory MeanElementPlanner::propagate(const DutyPlan& plan) const
{
    astro::MeanElementHistory history;
    astro::MeanElementSet set = _start;
    history.append(set);
    const astro::Vehicle vehicle(_spacecraft);
    for (std::size_t segment = 0; segment < plan.segmentDurations.size(); ++segment) {
        ChannelDynamics dynamics = _dynamics;
        dynamics.set_duties(plan.duties[segment]);
        astro::MeanElementIntegrator integrator;
        integrator.set_equations_of_motion(dynamics);
        const astro::MeanElementHistory segmentHistory = integrator.propagate(set, plan.segmentDurations[segment], vehicle);
        for (std::size_t index = 1; index < segmentHistory.get_sets().size(); ++index) {
            history.append(segmentHistory.get_sets()[index]);
        }
        set = segmentHistory.get_last();
    }
    return history;
}

Velocity MeanElementPlanner::compute_delta_v(const DutyPlan& plan) const
{
    Time thrustTime = Time::zero();
    for (std::size_t segment = 0; segment < plan.segmentDurations.size(); ++segment) {
        Unitless total = Unitless::zero();
        for (const Unitless& duty : plan.duties[segment]) {
            total += mp_units::abs(duty);
        }
        thrustTime += total * plan.segmentDurations[segment];
    }
    return _thrustAcceleration * compute_thrust_fraction(_settings.arcHalfWidth) * thrustTime;
}

std::vector<Unitless> MeanElementPlanner::flatten(const DutyPlan& plan) const
{
    std::vector<Unitless> decisions;
    decisions.reserve(plan.segmentDurations.size() * _settings.channels.size());
    for (const ChannelDuties& duties : plan.duties) {
        for (const ThrustChannel channel : _settings.channels) {
            decisions.push_back(duties[static_cast<std::size_t>(channel)]);
        }
    }
    return decisions;
}

DutyPlan MeanElementPlanner::unflatten(const std::vector<Unitless>& decisions) const
{
    DutyPlan plan{ .segmentDurations = _settings.segmentDurations, .duties = {} };
    std::size_t index = 0;
    for (std::size_t segment = 0; segment < _settings.segmentDurations.size(); ++segment) {
        ChannelDuties duties;
        duties.fill(Unitless::zero());
        for (const ThrustChannel channel : _settings.channels) {
            duties[static_cast<std::size_t>(channel)] = decisions[index++];
        }
        plan.duties.push_back(duties);
    }
    return plan;
}

std::vector<Unitless> MeanElementPlanner::compute_residuals(const std::vector<Unitless>& decisions) const
{
    return compute_goal_residuals(_target, propagate(unflatten(decisions)).get_last().get_elements());
}

void MeanElementPlanner::limit_segment_budgets(std::vector<Unitless>& decisions) const
{
    const std::size_t channels = _settings.channels.size();
    const Unitless& maxDuty    = _settings.maxDuty;
    for (std::size_t start = 0; start < decisions.size(); start += channels) {
        Unitless total = Unitless::zero();
        for (std::size_t index = start; index < start + channels; ++index) {
            total += mp_units::abs(decisions[index]);
        }
        if (total <= maxDuty) { continue; }
        for (std::size_t index = start; index < start + channels; ++index) {
            decisions[index] *= maxDuty / total;
        }
    }
}

PlanResult MeanElementPlanner::plan(const std::optional<DutyPlan>& initial) const
{
    const std::size_t decisionCount = _settings.segmentDurations.size() * _settings.channels.size();
    std::vector<Unitless> decisions = initial ? flatten(*initial) : std::vector<Unitless>(decisionCount, Unitless::zero());
    if (decisions.size() != decisionCount) {
        throw std::invalid_argument("The initial plan does not match the planner's segments and channels.");
    }

    // The delta-v proxy weights each duty by its segment's share of the transfer
    const Time totalDuration =
        std::accumulate(_settings.segmentDurations.begin(), _settings.segmentDurations.end(), Time::zero());
    std::vector<Unitless> weights;
    weights.reserve(decisionCount);
    for (const Time& duration : _settings.segmentDurations) {
        weights.insert(weights.end(), _settings.channels.size(), _settings.costWeight * (duration / totalDuration));
    }
    const Unitless& maxDuty = _settings.maxDuty;

    std::vector<Unitless> residuals = compute_residuals(decisions);
    Unitless cost                   = compute_cost(residuals, decisions, weights);
    Unitless damping                = INITIAL_DAMPING;
    std::size_t iteration           = 0;
    bool isStalled                  = false;
    for (; iteration < _settings.maxIterations && !isStalled; ++iteration) {
        // Finite-difference sensitivities, stepping away from the nearer bound
        std::vector<std::vector<Unitless>> jacobian(residuals.size(), std::vector<Unitless>(decisionCount, Unitless::zero()));
        for (std::size_t column = 0; column < decisionCount; ++column) {
            std::vector<Unitless> stepped = decisions;
            const Unitless step = stepped[column] + _settings.dutyStep <= maxDuty ? _settings.dutyStep : -_settings.dutyStep;
            stepped[column] += step;
            const std::vector<Unitless> steppedResiduals = compute_residuals(stepped);
            for (std::size_t row = 0; row < residuals.size(); ++row) {
                jacobian[row][column] = (steppedResiduals[row] - residuals[row]) / step;
            }
        }

        // Damped steps until one lowers the cost
        bool isAccepted = false;
        for (int attempt = 0; attempt < MAX_REJECTED_STEPS && !isAccepted; ++attempt) {
            LinearisedStep step{ .jacobian    = jacobian,
                                 .residuals   = residuals,
                                 .current     = decisions,
                                 .lower       = std::vector<Unitless>(decisionCount, -maxDuty),
                                 .upper       = std::vector<Unitless>(decisionCount, maxDuty),
                                 .costWeights = weights,
                                 .damping     = damping };
            std::vector<Unitless> candidate = solve_bounded_step(step);
            limit_segment_budgets(candidate);
            const std::vector<Unitless> candidateResiduals = compute_residuals(candidate);
            const Unitless candidateCost                   = compute_cost(candidateResiduals, candidate, weights);
            if (candidateCost < cost) {
                // Once the goals are met, keep lowering the delta-v proxy until the duties settle, so the plan is the
                // cost minimum rather than whichever goal-meeting plan lies nearest the starting duties
                Unitless largestChange = Unitless::zero();
                for (std::size_t index = 0; index < decisionCount; ++index) {
                    largestChange = std::max(largestChange, mp_units::abs(candidate[index] - decisions[index]));
                }
                isStalled  = are_goals_met(candidateResiduals) && largestChange < _settings.settledDutyChange;
                decisions  = std::move(candidate);
                residuals  = candidateResiduals;
                cost       = candidateCost;
                damping    = std::max(damping / DAMPING_GROWTH, 1.0e-12 * one);
                isAccepted = true;
            }
            else {
                damping *= DAMPING_GROWTH;
            }
        }
        if (!isAccepted) { break; }
    }

    const DutyPlan plan                        = unflatten(decisions);
    astro::MeanElementHistory predictedHistory = propagate(plan);
    const astro::MeanElementSet predictedFinal = predictedHistory.get_last();
    return PlanResult{ .plan             = plan,
                       .predictedHistory = std::move(predictedHistory),
                       .predictedFinal   = predictedFinal,
                       .residuals        = residuals,
                       .isConverged      = are_goals_met(residuals),
                       .iterations       = iteration,
                       .deltaV           = compute_delta_v(plan) };
}

} // namespace mean_elements
} // namespace hermes
} // namespace astrea
