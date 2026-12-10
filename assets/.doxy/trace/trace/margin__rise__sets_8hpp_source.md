

# File margin\_rise\_sets.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**trace**](dir_e30098dbada9bbfb44888190c04e2af0.md) **>** [**trace**](dir_f04035ba8afac2675c737f654641e7b5.md) **>** [**risesets**](dir_3852194babc4edab798292ba09c53d6d.md) **>** [**margin\_rise\_sets.hpp**](margin__rise__sets_8hpp.md)

[Go to the documentation of this file](margin__rise__sets_8hpp.md)


```C++

#pragma once

#include <algorithm>
#include <cmath>
#include <numbers>
#include <optional>
#include <vector>

#include <mp-units/math.h>

#include <units/units.hpp>

#include <trace/risesets/RiseSetArray.hpp>

namespace astrea {
namespace trace {

template <typename Margin>
struct MarginSample {
    Time time;     
    Margin margin; 
};

template <typename Margin>
bool is_visible(const Margin& margin)
{
    return margin >= Margin::zero();
}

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
    using namespace mp_units;

    // Orient the margin so it is non-negative in the current state and an excursion is a dip below zero
    const bool visible  = is_visible(start.margin);
    const auto oriented = [visible](const Margin& margin) { return visible ? margin : -margin; };
    const auto flipped  = [visible](const Margin& margin) { return is_visible(margin) != visible; };

    const Margin gPrevious = oriented(previous.margin);
    const Margin gStart    = oriented(start.margin);
    const Margin gEnd      = oriented(end.margin);
    const Margin gNext     = oriented(next.margin);
    if (!isfinite(gPrevious) || !isfinite(gStart) || !isfinite(gEnd) || !isfinite(gNext)) { return std::nullopt; }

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

    static constexpr double GOLDEN_SECTION = 2.0 - std::numbers::phi;

    Time lower    = start.time;
    Time upper    = end.time;
    Time left     = lower + GOLDEN_SECTION * (upper - lower);
    Time right    = upper - GOLDEN_SECTION * (upper - lower);
    Margin gLeft  = marginAt(left);
    Margin gRight = marginAt(right);
    while (true) {
        if (flipped(gLeft)) { return MarginSample<Margin>{ left, gLeft }; }
        if (flipped(gRight)) { return MarginSample<Margin>{ right, gRight }; }
        if (upper - lower <= 2.0 * tolerance) { break; }

        if (oriented(gLeft) < oriented(gRight)) {
            upper  = right;
            right  = left;
            gRight = gLeft;
            left   = lower + GOLDEN_SECTION * (upper - lower);
            gLeft  = marginAt(left);
        }
        else {
            lower  = left;
            left   = right;
            gLeft  = gRight;
            right  = upper - GOLDEN_SECTION * (upper - lower);
            gRight = marginAt(right);
        }
    }
    return std::nullopt;
}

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
```


