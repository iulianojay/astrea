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

#include <algorithm>
#include <cmath>
#include <numbers>
#include <vector>

#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

#include <astro/astro.hpp>
#include <trace/trace.hpp>

using namespace astrea;
using namespace trace;

using mp_units::si::unit_symbols::s;

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

namespace {

// A single sun-synchronous satellite over a country-shaped grid, small enough to run in seconds. The resolution must be
// fine enough that a narrow footprint holds a point for at least two samples, or no access windows form.
nlohmann::json base_config()
{
    return nlohmann::json::parse(R"({
        "analysis": {"sim_time_days": 1, "resolution_min": 0.16667, "epoch": "2026-06-01 00:00:00"},
        "constellation": {"altitude_km": 555, "inclination_deg": 97.77, "n_sats": 1, "n_planes": 1, "phasing": 1,
                          "anchor_raan_deg": 98.167, "anchor_true_anomaly_deg": 0},
        "sensors": [{"name": "cone", "fov": {"type": "circular", "half_cone_angle_deg": 10}}],
        "grounds": {"grids": [{"type": "uniform", "country": "Brazil", "spacing_deg": 1}]},
        "output": {"outdir": "unused", "db_name": "unused.db", "print_progress": false, "run_plotter": false, "save_results": false}
    })");
}

struct Coverage {
    std::size_t nPairs   = 0;   //!< Sender/receiver pairs with any access
    double accessSeconds = 0.0; //!< Total access time over every pair
};

Coverage summarize(const AnalysisResult& result)
{
    Coverage coverage;
    for (const auto& [ids, risesets] : result.accesses) {
        if (risesets.empty()) { continue; }
        ++coverage.nPairs;
        for (const auto& duration : risesets.get_access_times()) {
            coverage.accessSeconds += duration.numerical_value_in(s);
        }
    }
    return coverage;
}

std::vector<Coverage> run_sweep(const nlohmann::json& config)
{
    std::vector<Coverage> coverages;
    for (const auto& run : expand_monte_carlo(config)) {
        coverages.push_back(summarize(run_trace_analysis(TraceConfig(run.config))));
    }
    return coverages;
}

} // namespace

TEST(TraceAnalysisRegression, NestedFieldsOfViewGiveNestedCoverage)
{
    // A circle inscribed in a square, inscribed in a circle: each footprint contains the previous one, so coverage
    // can only grow. This runs the rectangular field of view through the whole pipeline against the circular one.
    constexpr double halfAngleDeg = 10.0;
    const double cornerDeg =
        std::atan(std::sqrt(2.0) * std::tan(halfAngleDeg * std::numbers::pi / 180.0)) * 180.0 / std::numbers::pi;

    nlohmann::json config                  = base_config();
    config["monte_carlo"]["sensors-0-fov"] = nlohmann::json::array(
        {
            { { "type", "circular" }, { "half_cone_angle_deg", halfAngleDeg } },
            { { "type", "rectangular" }, { "half_cross_track_deg", halfAngleDeg }, { "half_along_track_deg", halfAngleDeg } },
            { { "type", "circular" }, { "half_cone_angle_deg", cornerDeg + 1.0e-6 } },
        }
    );

    const auto coverages = run_sweep(config);
    ASSERT_EQ(coverages.size(), 3);
    const Coverage& inscribed     = coverages[0];
    const Coverage& square        = coverages[1];
    const Coverage& circumscribed = coverages[2];

    EXPECT_GT(inscribed.nPairs, 0);
    EXPECT_LE(inscribed.nPairs, square.nPairs);
    EXPECT_LE(square.nPairs, circumscribed.nPairs);
    EXPECT_LT(inscribed.accessSeconds, square.accessSeconds);
    EXPECT_LT(square.accessSeconds, circumscribed.accessSeconds);
}

TEST(TraceAnalysisRegression, SideLookingSensorsCombineIntoTheUnionOfTheirCoverage)
{
    const auto sideSensor = [](const char* name, const double offNadirDeg) {
        return nlohmann::json{ { "name", name },
                               { "fov", { { "type", "rectangular" }, { "half_cross_track_deg", 10 }, { "half_along_track_deg", 7.5 } } },
                               { "off_nadir_cross_track_deg", offNadirDeg } };
    };
    const auto left  = sideSensor("left", -25.0);
    const auto right = sideSensor("right", 25.0);

    nlohmann::json config            = base_config();
    config["monte_carlo"]["sensors"] = nlohmann::json::array(
        { nlohmann::json::array({ left }), nlohmann::json::array({ right }), nlohmann::json::array({ left, right }) }
    );

    const auto coverages = run_sweep(config);
    ASSERT_EQ(coverages.size(), 3);
    const Coverage& leftOnly  = coverages[0];
    const Coverage& rightOnly = coverages[1];
    const Coverage& both      = coverages[2];

    EXPECT_GT(leftOnly.nPairs, 0);
    EXPECT_GT(rightOnly.nPairs, 0);
    EXPECT_GE(both.nPairs, std::max(leftOnly.nPairs, rightOnly.nPairs));
    EXPECT_LE(both.nPairs, leftOnly.nPairs + rightOnly.nPairs);

    // The footprints span 15 to 35 deg either side of nadir, so they never overlap and their access time adds up
    EXPECT_NEAR(both.accessSeconds, leftOnly.accessSeconds + rightOnly.accessSeconds, 1.0e-6 * both.accessSeconds);
}
