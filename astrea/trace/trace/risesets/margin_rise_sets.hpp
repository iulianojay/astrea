/**
 * @file margin_rise_sets.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Builds rise/set windows from sampled visibility margins, refining each edge to a time tolerance.
 * @date 2026-12-08
 *
 * @copyright Copyright (c) 2025-2026 Jay Iuliano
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

#include <algorithm>
#include <cmath>
#include <optional>
#include <vector>

#include <mp-units/math.h>

#include <units/units.hpp>

#include <trace/risesets/RiseSetArray.hpp>

namespace astrea {
namespace trace {

/**
 * @brief A visibility margin sampled at a time.
 *
 * The margin is any signed quantity that is non-negative when the target is visible and negative when it is not,
 * e.g. the angle by which a target is inside a field of view.
 *
 * @tparam Margin Quantity type of the margin.
 */
template <typename Margin>
struct MarginSample {
    Time time;     //!< Sample time
    Margin margin; //!< Visibility margin at the sample time
};

/**
 * @brief Whether a margin represents a visible target.
 */
template <typename Margin>
bool is_visible(const Margin& margin)
{
    return margin >= Margin::zero();
}

/**
 * @brief Finds the time where the visibility margin changes sign between two samples of opposite visibility.
 *
 * Uses the ITP method (Oliveira & Takahashi, 2020), which keeps bisection's worst-case iteration count but converges
 * superlinearly on smooth margins. Discontinuous margins still converge, at the bisection rate.
 *
 * @param marginAt Callable returning the margin at an arbitrary time within the bracket.
 * @param lower Earlier sample.
 * @param upper Later sample, whose visibility differs from lower.
 * @param tolerance Maximum distance between the returned time and the true transition.
 * @return Time Transition time.
 */
template <typename Margin, typename MarginFunction>
Time find_transition(const MarginFunction& marginAt, const MarginSample<Margin>& lower, const MarginSample<Margin>& upper, const Time& tolerance)
{
    using mp_units::one;

    // Orient the margin so it increases across the bracket, as ITP expects
    const bool lowerVisible = is_visible(lower.margin);
    const auto oriented     = [lowerVisible](const Margin& margin) { return lowerVisible ? -margin : margin; };

    Time a    = lower.time;
    Time b    = upper.time;
    Margin ya = oriented(lower.margin);
    Margin yb = oriented(upper.margin);

    const Time width0 = b - a;
    if (width0 <= 2.0 * tolerance) { return a + width0 / 2.0; }

    // ITP hyper-parameters: kappa1 = 0.2 / width, kappa2 = 2, n0 = 1
    const auto kappa1  = 0.2 / width0;
    const int nHalf    = static_cast<int>(std::ceil(std::log2((width0 / (2.0 * tolerance)).numerical_value_in(one))));
    const int nMax     = nHalf + 1;
    const Time epsilon = tolerance;

    for (int iter = 0; b - a > 2.0 * tolerance; ++iter) {
        const Time half      = b - a;
        const Time mid       = a + half / 2.0;
        const Time radius    = std::max(epsilon * std::ldexp(1.0, nMax - iter) - half / 2.0, Time::zero());
        const Time truncator = kappa1 * half * half;

        // Interpolate (regula falsi), unless an endpoint margin is unbounded
        const bool finite = mp_units::isfinite(ya) && mp_units::isfinite(yb);
        const Time falsi  = finite ? (yb * a - ya * b) / (yb - ya) : mid;

        // Truncate towards the midpoint, then project into the minmax radius around it
        const double sigma = mid >= falsi ? 1.0 : -1.0;
        const Time trial   = truncator <= mp_units::abs(mid - falsi) ? falsi + sigma * truncator : mid;
        const Time next    = mp_units::abs(trial - mid) <= radius ? trial : mid - sigma * radius;

        const Margin margin = marginAt(next);
        if (is_visible(margin) == lowerVisible) {
            a  = next;
            ya = oriented(margin);
        }
        else {
            b  = next;
            yb = oriented(margin);
        }
    }
    return a + (b - a) / 2.0;
}

/**
 * @brief Looks for a short excursion to the opposite visibility between two neighbouring same-visibility samples.
 *
 * The secant lines through the neighbouring intervals, extended into the interval, bound the margin there whenever the
 * margin is convex towards the boundary over the four samples. The search only runs when that bound reaches the
 * boundary, so it finds every such excursion, including ones with kinks (e.g. from combining constraints with min/max).
 *
 * @param marginAt Callable returning the margin at an arbitrary time within the samples.
 * @param previous Sample before the interval.
 * @param start Sample at the start of the interval.
 * @param end Sample at the end of the interval, with the same visibility as start.
 * @param next Sample after the interval.
 * @param tolerance Time tolerance at which to stop searching.
 * @return std::optional<MarginSample<Margin>> A sample of opposite visibility within the interval, if found.
 */
template <typename Margin, typename MarginFunction>
std::optional<MarginSample<Margin>> find_brief_excursion(
    const MarginFunction& marginAt,
    const MarginSample<Margin>& previous,
    const MarginSample<Margin>& start,
    const MarginSample<Margin>& end,
    const MarginSample<Margin>& next,
    const Time& tolerance
)
{
    // Orient the margin so it is non-negative in the current state and an excursion is a dip below zero
    const bool visible  = is_visible(start.margin);
    const auto oriented = [visible](const Margin& margin) { return visible ? margin : -margin; };
    const auto flipped  = [visible](const Margin& margin) { return is_visible(margin) != visible; };

    const Margin gPrevious = oriented(previous.margin);
    const Margin gStart    = oriented(start.margin);
    const Margin gEnd      = oriented(end.margin);
    const Margin gNext     = oriented(next.margin);
    if (!mp_units::isfinite(gPrevious) || !mp_units::isfinite(gStart) || !mp_units::isfinite(gEnd) || !mp_units::isfinite(gNext)) {
        return std::nullopt;
    }

    // The dip can only be inside the interval if the margin falls into it and rises out of it
    const auto slopeIn  = (gStart - gPrevious) / (start.time - previous.time);
    const auto slopeOut = (gNext - gEnd) / (next.time - end.time);
    if (!(slopeIn < decltype(slopeIn)::zero() && slopeOut > decltype(slopeOut)::zero())) { return std::nullopt; }

    // Lowest point of the bound formed by the two extended secant lines
    const Time vertex = (gEnd - gStart + slopeIn * start.time - slopeOut * end.time) / (slopeIn - slopeOut);
    if (vertex <= start.time || vertex >= end.time) { return std::nullopt; }
    const Margin bound = gStart + slopeIn * (vertex - start.time);
    if (bound > Margin::zero()) { return std::nullopt; }

    // Try the bound's vertex directly, then golden-section search the interval for its minimum
    const Margin vertexMargin = marginAt(vertex);
    if (flipped(vertexMargin)) { return MarginSample<Margin>{ vertex, vertexMargin }; }

    static constexpr double kGoldenSection = 0.3819660112501051;
    Time lower                             = start.time;
    Time upper                             = end.time;
    Time left                              = lower + kGoldenSection * (upper - lower);
    Time right                             = upper - kGoldenSection * (upper - lower);
    Margin gLeft                           = marginAt(left);
    Margin gRight                          = marginAt(right);
    while (true) {
        if (flipped(gLeft)) { return MarginSample<Margin>{ left, gLeft }; }
        if (flipped(gRight)) { return MarginSample<Margin>{ right, gRight }; }
        if (upper - lower <= 2.0 * tolerance) { break; }

        if (oriented(gLeft) < oriented(gRight)) {
            upper  = right;
            right  = left;
            gRight = gLeft;
            left   = lower + kGoldenSection * (upper - lower);
            gLeft  = marginAt(left);
        }
        else {
            lower  = left;
            left   = right;
            gLeft  = gRight;
            right  = upper - kGoldenSection * (upper - lower);
            gRight = marginAt(right);
        }
    }
    return std::nullopt;
}

/**
 * @brief Builds rise/set windows from consecutive margin samples, refining every visibility change to a time tolerance.
 *
 * Each sign change between neighbouring samples is refined with find_transition. Brief accesses (and brief losses of
 * access) that fall entirely between two samples, away from the first and last intervals, are recovered with
 * find_brief_excursion. Windows open at the first sample or
 * still open at the last sample are clipped to those sample times.
 *
 * @param samples Margin samples in ascending time order. Every pair of neighbouring samples is treated as adjacent.
 * @param marginAt Callable returning the margin at an arbitrary time between the first and last sample.
 * @param tolerance Time tolerance for each refined edge.
 * @return RiseSetArray Visibility windows.
 */
template <typename Margin, typename MarginFunction>
RiseSetArray find_rise_sets(const std::vector<MarginSample<Margin>>& samples, const MarginFunction& marginAt, const Time& tolerance)
{
    if (samples.empty()) { return {}; }

    std::vector<Time> transitions;
    for (std::size_t ii = 0; ii + 1 < samples.size(); ++ii) {
        const auto& start = samples[ii];
        const auto& end   = samples[ii + 1];
        if (is_visible(start.margin) != is_visible(end.margin)) {
            transitions.push_back(find_transition(marginAt, start, end, tolerance));
        }
        else if (ii > 0 && ii + 2 < samples.size()) {
            const auto excursion = find_brief_excursion(marginAt, samples[ii - 1], start, end, samples[ii + 2], tolerance);
            if (excursion) {
                transitions.push_back(find_transition(marginAt, start, *excursion, tolerance));
                transitions.push_back(find_transition(marginAt, *excursion, end, tolerance));
            }
        }
    }
    std::sort(transitions.begin(), transitions.end());

    RiseSetArray access;
    bool visible = is_visible(samples.front().margin);
    Time rise    = samples.front().time;
    for (const Time& transition : transitions) {
        if (visible && rise < transition) { access.append(rise, transition); }
        rise    = transition;
        visible = !visible;
    }
    if (visible && rise < samples.back().time) { access.append(rise, samples.back().time); }
    return access;
}

} // namespace trace
} // namespace astrea
