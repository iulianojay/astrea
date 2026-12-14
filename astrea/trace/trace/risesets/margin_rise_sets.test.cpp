/*
 * The GNU Lesser General Public License (LGPL)
 *
 * Copyright (c) 2025-2026 Jay Iuliano
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 */

#include <numbers>
#include <vector>

#include <gtest/gtest.h>

#include <mp-units/math.h>
#include <mp-units/systems/si/math.h>

#include <trace/risesets/margin_rise_sets.hpp>

using namespace astrea;
using namespace trace;

using namespace mp_units;
using namespace mp_units::si;
using mp_units::si::unit_symbols::ms;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;


int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

class MarginRiseSetsTest : public testing::Test {
  public:
    template <typename MarginFunction>
    auto sample(const MarginFunction& marginAt, const Time& step, const Time& end) const
    {
        std::vector<MarginSample<decltype(marginAt(Time::zero()))>> samples;
        for (Time time = Time::zero(); time <= end; time += step) {
            samples.push_back({ time, marginAt(time) });
        }
        return samples;
    }

    void expect_windows(const RiseSetArray& actual, const std::vector<Time>& expected) const
    {
        ASSERT_EQ(actual.size(), expected.size());

        static const auto tol = tolerance.numerical_value_in(s);
        for (std::size_t ii = 0; ii < expected.size(); ++ii) {
            const auto& expectedTime = expected[ii].numerical_value_in(s);
            const auto& actualTime   = actual[ii].numerical_value_in(s);
            EXPECT_NEAR(actualTime, expectedTime, tol);
        }
    }

    Time step      = 60.0 * s;
    Time tolerance = 1.0 * ms;
};

TEST_F(MarginRiseSetsTest, RefinesEdgesOfASmoothMarginToTheTolerance)
{
    const auto marginAt = [](const Time& time) {
        return sin(2.0 * std::numbers::pi * (time - 7.0 * s) / (1000.0 * s) * rad) * rad;
    };

    const RiseSetArray access = find_rise_sets(sample(marginAt, step, 48.0 * step), marginAt, tolerance);

    expect_windows(access, { 7.0 * s, 507.0 * s, 1007.0 * s, 1507.0 * s, 2007.0 * s, 2507.0 * s });
}

TEST_F(MarginRiseSetsTest, RecoversAnAccessShorterThanAStep)
{
    const auto marginAt = [](const Time& time) {
        return (10.0 * s) * (10.0 * s) - (time - 95.0 * s) * (time - 95.0 * s);
    };

    const RiseSetArray access = find_rise_sets(sample(marginAt, step, 3.0 * step), marginAt, tolerance);

    expect_windows(access, { 85.0 * s, 105.0 * s });
}

TEST_F(MarginRiseSetsTest, RecoversAGapShorterThanAStep)
{
    const auto marginAt = [](const Time& time) {
        return (time - 95.0 * s) * (time - 95.0 * s) - (10.0 * s) * (10.0 * s);
    };

    const RiseSetArray access = find_rise_sets(sample(marginAt, step, 3.0 * step), marginAt, tolerance);

    expect_windows(access, { 0.0 * s, 85.0 * s, 105.0 * s, 3.0 * step });
}

TEST_F(MarginRiseSetsTest, LocatesTheEdgeOfADiscontinuousMargin)
{
    const auto marginAt = [](const Time& time) { return (time >= 123.4 * s ? 1.0 : -1.0) * rad; };

    const RiseSetArray access = find_rise_sets(sample(marginAt, step, 4.0 * step), marginAt, tolerance);

    expect_windows(access, { 123.4 * s, 4.0 * step });
}

TEST_F(MarginRiseSetsTest, ClipsWindowsOpenAtTheFirstAndLastSamples)
{
    const auto marginAt = [](const Time&) { return 1.0 * rad; };

    const RiseSetArray access = find_rise_sets(sample(marginAt, step, 4.0 * step), marginAt, tolerance);

    expect_windows(access, { 0.0 * s, 4.0 * step });
}

TEST_F(MarginRiseSetsTest, KeepsAnAccessSeenAtOnlyOneSample)
{
    const auto marginAt = [](const Time& time) {
        return (30.0 * s) * (30.0 * s) - (time - 130.0 * s) * (time - 130.0 * s);
    };

    const RiseSetArray access = find_rise_sets(sample(marginAt, step, 4.0 * step), marginAt, tolerance);

    expect_windows(access, { 100.0 * s, 160.0 * s });
}
