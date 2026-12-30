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

#include <hermes/analytic-heuristic/repeat-ground-track/WaypointTargeting.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>

#include <mp-units/math.h>

namespace astrea {
namespace hermes {
namespace repeat_ground_track {

using mp_units::one;

namespace {

constexpr int MAX_BALANCE_ATTEMPTS = 48; //!< Halvings of the extra time before balancing gives up

/**
 * @brief Check that a ratio is finite and in [0, 1]
 *
 * @param ratio The ratio
 * @param description What the ratio is, for the error message
 * @throws std::invalid_argument If the ratio is outside [0, 1]
 */
void check_unit_ratio(const Unitless& ratio, const char* description)
{
    if (!mp_units::isfinite(ratio) || ratio < 0.0 * one || ratio > 1.0 * one) {
        throw std::invalid_argument(std::string(description) + " must be in [0, 1].");
    }
}

} // namespace

WaypointTargeting::WaypointTargeting(
    RepeatGroundTrackModel model,
    const std::vector<Distance>& waypoints,
    const std::vector<Unitless>& timeWeights,
    const Angle& initialInclination,
    const Velocity& minRate,
    const Velocity& maxRate,
    const Time& deadline
) :
    _model(std::move(model)),
    _initialInclination(initialInclination),
    _deadline(deadline)
{
    if (waypoints.size() < 2 || timeWeights.size() + 1 != waypoints.size()) {
        throw std::invalid_argument("Each plan segment needs two semimajor-axis waypoints and a time weight.");
    }
    if (!(minRate < Velocity::zero() && maxRate > Velocity::zero()) || !(deadline > Time::zero())) {
        throw std::invalid_argument("Waypoint targeting needs semimajor-axis rate bounds of both signs and a positive deadline.");
    }
    const Distance equatorialRadius = astro::get_equatorial_radius<astro::frames::primary.origin>();
    for (const Distance& waypoint : waypoints) {
        if (!mp_units::isfinite(waypoint) || waypoint <= equatorialRadius) {
            throw std::invalid_argument("Semimajor-axis waypoints must be finite and above the primary's surface.");
        }
    }

    _segments.reserve(timeWeights.size());
    for (std::size_t index = 0; index < timeWeights.size(); ++index) {
        if (!mp_units::isfinite(timeWeights[index]) || timeWeights[index] < 0.0 * one) {
            throw std::invalid_argument("Plan time weights must be finite and nonnegative.");
        }
        const Distance change       = waypoints[index + 1] - waypoints[index];
        const Velocity limitingRate = change >= Distance::zero() ? maxRate : minRate;
        const Time minimumDuration  = change / limitingRate;
        _segments.push_back(
            Segment{ .initialSemimajorAxis = waypoints[index],
                     .semimajorAxisChange  = change,
                     .minimumDuration      = minimumDuration,
                     .timeWeight           = timeWeights[index],
                     .groundTrack = _model.build_segment_polynomial(waypoints[index], waypoints[index + 1], initialInclination) }
        );
        _minimumDuration += minimumDuration;
    }
}

std::vector<Time> WaypointTargeting::get_minimum_durations() const
{
    std::vector<Time> durations;
    durations.reserve(_segments.size());
    for (const Segment& segment : _segments) {
        durations.push_back(segment.minimumDuration);
    }
    return durations;
}

std::vector<Unitless> WaypointTargeting::build_time_direction(const std::vector<Time>& durations, bool isPositive) const
{
    std::vector<Unitless> direction(_segments.size(), Unitless::zero());
    Unitless total = Unitless::zero();
    std::vector<std::size_t> matching;
    for (std::size_t index = 0; index < _segments.size(); ++index) {
        const Velocity gradient = _segments[index].groundTrack.compute_gradient(durations[index]);
        if (isPositive ? gradient > Velocity::zero() : gradient < Velocity::zero()) {
            direction[index] = _segments[index].timeWeight;
            total += direction[index];
            matching.push_back(index);
        }
    }
    if (matching.empty()) { return direction; }

    // Normalise, falling back to equal shares when every selected weight is zero
    const Unitless equalShare = 1.0 / static_cast<double>(matching.size()) * one;
    for (const std::size_t index : matching) {
        direction[index] = total > Unitless::zero() ? direction[index] / total : equalShare;
    }
    return direction;
}

RepeatGroundTrackPolynomial
    WaypointTargeting::build_extension_polynomial(const std::vector<Time>& durations, const std::vector<Unitless>& direction) const
{
    // A segment extended by share * extension contributes gradient * share linearly and quadratic * share^2
    Velocity linearRate                = Velocity::zero();
    Acceleration quadraticAcceleration = Acceleration::zero();
    for (std::size_t index = 0; index < _segments.size(); ++index) {
        const RepeatGroundTrackPolynomial& polynomial = _segments[index].groundTrack;
        linearRate += polynomial.compute_gradient(durations[index]) * direction[index];
        quadraticAcceleration += polynomial.get_quadratic_acceleration() * direction[index] * direction[index];
    }
    return RepeatGroundTrackPolynomial(linearRate, quadraticAcceleration);
}

void WaypointTargeting::extend_durations(std::vector<Time>& durations, const std::vector<Unitless>& direction, const Time& extension) const
{
    for (std::size_t index = 0; index < _segments.size(); ++index) {
        durations[index] += extension * direction[index];
    }
}

bool WaypointTargeting::close_terminal_error(std::vector<Time>& durations, const Distance& initialGroundTrackError) const
{
    Distance residual = initialGroundTrackError;
    for (std::size_t index = 0; index < _segments.size(); ++index) {
        residual += _segments[index].groundTrack.compute_displacement(durations[index]);
    }
    if (residual == Distance::zero()) { return true; }

    // Weighted groups of either sign, and each segment on its own, so a plan may move away before returning
    std::vector<std::vector<Unitless>> directions{ build_time_direction(durations, residual < Distance::zero()),
                                                   build_time_direction(durations, residual >= Distance::zero()) };
    for (std::size_t index = 0; index < _segments.size(); ++index) {
        std::vector<Unitless> direction(_segments.size(), Unitless::zero());
        direction[index] = 1.0 * one;
        directions.push_back(std::move(direction));
    }

    std::optional<Time> shortestExtension;
    std::size_t shortestDirection = 0;
    for (std::size_t index = 0; index < directions.size(); ++index) {
        const std::optional<Time> extension =
            build_extension_polynomial(durations, directions[index]).find_nonnegative_root(residual);
        if (extension && (!shortestExtension || *extension < *shortestExtension)) {
            shortestExtension = extension;
            shortestDirection = index;
        }
    }
    if (!shortestExtension) { return false; }
    extend_durations(durations, directions[shortestDirection], *shortestExtension);
    return true;
}

void WaypointTargeting::allocate_balanced_extra_time(std::vector<Time>& durations, Time extraTime) const
{
    const std::vector<Unitless> positive                 = build_time_direction(durations, true);
    const std::vector<Unitless> negative                 = build_time_direction(durations, false);
    const RepeatGroundTrackPolynomial positivePolynomial = build_extension_polynomial(durations, positive);
    const RepeatGroundTrackPolynomial negativePolynomial = build_extension_polynomial(durations, negative);

    // Without drift both ways nothing can be balanced; a segment without drift absorbs the time instead
    if (positivePolynomial.get_linear_rate() <= Velocity::zero() || negativePolynomial.get_linear_rate() >= Velocity::zero()) {
        for (std::size_t index = 0; index < _segments.size(); ++index) {
            const RepeatGroundTrackPolynomial& polynomial = _segments[index].groundTrack;
            if (polynomial.get_linear_rate() == Velocity::zero() &&
                polynomial.get_quadratic_acceleration() == Acceleration::zero()) {
                durations[index] += extraTime;
                break;
            }
        }
        return;
    }

    // Split the time so the positive group's displacement P(tp) cancels the negative group's N(T - tp)
    for (int attempt = 0; attempt < MAX_BALANCE_ATTEMPTS && extraTime > Time::zero(); ++attempt) {
        const RepeatGroundTrackPolynomial balance(
            positivePolynomial.get_linear_rate() - negativePolynomial.get_linear_rate() -
                2.0 * negativePolynomial.get_quadratic_acceleration() * extraTime,
            positivePolynomial.get_quadratic_acceleration() + negativePolynomial.get_quadratic_acceleration()
        );
        if (const std::optional<Time> positiveTime =
                balance.find_nonnegative_root(negativePolynomial.compute_displacement(extraTime), extraTime)) {
            extend_durations(durations, positive, *positiveTime);
            extend_durations(durations, negative, extraTime - *positiveTime);
            return;
        }
        extraTime *= 0.5;
    }
}

RepeatGroundTrackPlan WaypointTargeting::build_plan(const std::vector<Time>& durations, const Distance& initialGroundTrackError) const
{
    RepeatGroundTrackPlan plan{ .segments                = {},
                                .initialSemimajorAxis    = _segments.front().initialSemimajorAxis,
                                .initialInclination      = _initialInclination,
                                .initialGroundTrackError = initialGroundTrackError };
    plan.segments.reserve(_segments.size());
    for (std::size_t index = 0; index < _segments.size(); ++index) {
        const Time duration = durations[index];
        const Velocity rate = duration > Time::zero() ? _segments[index].semimajorAxisChange / duration : Velocity::zero();
        plan.segments.push_back(PlanSegment{ .duration = duration, .semimajorAxisRate = rate });
    }
    return plan;
}

std::optional<RepeatGroundTrackPlan>
    WaypointTargeting::find_closed_plan(const Distance& initialGroundTrackError, const Unitless& extraTimeRatio) const
{
    check_unit_ratio(extraTimeRatio, "The extra time ratio");

    std::vector<Time> durations = get_minimum_durations();
    if (!close_terminal_error(durations, initialGroundTrackError)) { return std::nullopt; }

    const Time closedDuration = std::accumulate(durations.begin(), durations.end(), Time::zero());
    allocate_balanced_extra_time(durations, extraTimeRatio * std::max(Time::zero(), _deadline - closedDuration));
    return build_plan(durations, initialGroundTrackError);
}

std::optional<std::pair<Distance, Distance>> WaypointTargeting::compute_reachable_bounds(const Distance& initialGroundTrackError) const
{
    const Time slack = _deadline - _minimumDuration;
    if (slack < Time::zero()) { return std::nullopt; }

    // Each segment may last anywhere from its minimum duration to that plus all of the slack
    Distance lower = initialGroundTrackError;
    Distance upper = initialGroundTrackError;
    for (const Segment& segment : _segments) {
        const auto [segmentLower, segmentUpper] =
            segment.groundTrack.compute_displacement_bounds(segment.minimumDuration, segment.minimumDuration + slack);
        lower += segmentLower;
        upper += segmentUpper;
    }
    return std::pair{ lower, upper };
}

RepeatSlotSearch::RepeatSlotSearch(WaypointTargeting targeting, const RepeatSlotFamily& slotFamily) :
    _targeting(std::move(targeting)),
    _slotFamily(slotFamily)
{
    if (_slotFamily.modulus == 0 || _slotFamily.residue >= _slotFamily.modulus) {
        throw std::invalid_argument("A repeat-slot family needs a positive modulus and a residue in [0, modulus).");
    }
}

std::optional<RepeatGroundTrackPlan>
    RepeatSlotSearch::close_on_slot(const Distance& initialGroundTrackError, const Unitless& extraTimeRatio, long slot) const
{
    const Distance spacing = _targeting.get_model().get_repeat_spacing();
    std::optional<RepeatGroundTrackPlan> candidate =
        _targeting.find_closed_plan(initialGroundTrackError - static_cast<double>(slot) * spacing, extraTimeRatio);
    if (candidate) { candidate->initialGroundTrackError = initialGroundTrackError; }
    return candidate;
}

std::optional<RepeatGroundTrackPlan>
    RepeatSlotSearch::find_plan(const Distance& initialGroundTrackError, const Unitless& extraTimeRatio, const Unitless& slotChoice) const
{
    check_unit_ratio(slotChoice, "The repeat-slot choice");

    // The fallback is the family member nearest zero (ties go negative), so it still lands on an allowed slot
    const auto residue       = static_cast<long>(_slotFamily.residue);
    const auto modulus       = static_cast<long>(_slotFamily.modulus);
    const long nearestToZero = residue != 0 && 2 * residue >= modulus ? residue - modulus : residue;
    std::optional<RepeatGroundTrackPlan> fallback = close_on_slot(initialGroundTrackError, extraTimeRatio, nearestToZero);

    const std::optional<std::pair<Distance, Distance>> envelope = _targeting.compute_reachable_bounds(initialGroundTrackError);
    if (!envelope) { return fallback; }

    const Distance spacing = _targeting.get_model().get_repeat_spacing();
    const double firstSlot = std::floor((envelope->first / spacing).numerical_value_in(one));
    const double lastSlot  = std::ceil((envelope->second / spacing).numerical_value_in(one));
    if (!std::isfinite(firstSlot) || !std::isfinite(lastSlot) ||
        firstSlot <= static_cast<double>(std::numeric_limits<std::int64_t>::min()) ||
        lastSlot >= static_cast<double>(std::numeric_limits<std::int64_t>::max())) {
        throw std::invalid_argument("The reachable repeat-slot range exceeds the numerical index range.");
    }

    // Close onto every allowed slot in the envelope, keeping those that meet the deadline (to a few ulps)
    const Time deadline = _targeting.get_deadline();
    std::vector<RepeatGroundTrackPlan> candidates;
    for (auto slot = static_cast<std::int64_t>(firstSlot); slot <= static_cast<std::int64_t>(lastSlot); ++slot) {
        if (!_slotFamily.contains(slot)) { continue; }
        std::optional<RepeatGroundTrackPlan> candidate = close_on_slot(initialGroundTrackError, extraTimeRatio, slot);
        if (candidate && candidate->get_total_duration() / deadline <= (1.0 + 16.0 * std::numeric_limits<double>::epsilon()) * one) {
            candidates.push_back(std::move(*candidate));
        }
    }
    if (candidates.empty()) { return fallback; }

    // Fastest first, so a choice of 0 picks the fastest and 1 the slowest
    std::stable_sort(candidates.begin(), candidates.end(), [](const RepeatGroundTrackPlan& lhs, const RepeatGroundTrackPlan& rhs) {
        return lhs.get_total_duration() < rhs.get_total_duration();
    });
    const std::size_t selection = std::min(
        static_cast<std::size_t>(slotChoice.numerical_value_in(one) * static_cast<double>(candidates.size())),
        candidates.size() - 1
    );
    return std::move(candidates[selection]);
}

} // namespace repeat_ground_track
} // namespace hermes
} // namespace astrea
