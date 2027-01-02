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

#include <filesystem>
#include <fstream>
#include <string>

#include <gtest/gtest.h>

#include <trace/analysis/MonteCarlo.hpp>
#include <trace/analysis/TraceConfig.hpp>

using namespace astrea::trace;
using nlohmann::json;

namespace {

json base_config()
{
    return json::parse(R"({
        "analysis": { "sim_time_days": 1, "resolution_min": 1, "epoch": "2026-06-01 00:00:00" },
        "constellation": {
            "altitude_km": 555, "inclination_deg": 97.77, "n_sats": 2, "n_planes": 1, "phasing": 1,
            "anchor_raan_deg": 98.167, "anchor_true_anomaly_deg": 0
        },
        "sensors": [
            { "name": "circ", "fov": { "type": "circular", "half_cone_angle_deg": 20 } },
            { "name": "left", "fov": { "type": "rectangular", "half_cross_track_deg": 10, "half_along_track_deg": 7.5 } },
            { "name": "right", "fov": { "type": "rectangular", "half_cross_track_deg": 10, "half_along_track_deg": 7.5 } }
        ],
        "grounds": { "grids": [ { "type": "uniform", "spacing_deg": 1, "lat_range_deg": [-34, 6], "lon_range_deg": [-74, -34] } ] },
        "output": { "outdir": "out/brazil", "db_name": "a.db", "print_progress": false, "run_plotter": false, "save_results": false }
    })");
}

} // namespace

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

TEST(MonteCarloTest, WithoutBlockReturnsTheUnmodifiedConfig)
{
    const auto runs = expand_monte_carlo(base_config());
    ASSERT_EQ(runs.size(), 1u);
    EXPECT_EQ(runs[0].config, base_config());
    EXPECT_TRUE(runs[0].parameters.empty());
}

TEST(MonteCarloTest, EmptyBlockBehavesLikeNoBlock)
{
    json config           = base_config();
    config["monte_carlo"] = json::object();
    const auto runs       = expand_monte_carlo(config);
    ASSERT_EQ(runs.size(), 1u);
    EXPECT_EQ(runs[0].config, base_config());
}

TEST(MonteCarloTest, ProducesEveryCombinationWithTheLastChainVaryingFastest)
{
    json config           = base_config();
    config["monte_carlo"] = { { "constellation-altitude_km", { 550, 555 } }, { "constellation-n_sats", { 1, 2, 3 } } };

    const auto runs = expand_monte_carlo(config);
    ASSERT_EQ(runs.size(), 6u);

    const std::vector<std::pair<int, int>> expected = { { 550, 1 }, { 550, 2 }, { 550, 3 }, { 555, 1 }, { 555, 2 }, { 555, 3 } };
    for (std::size_t ii = 0; ii < runs.size(); ++ii) {
        EXPECT_EQ(runs[ii].index, ii);
        EXPECT_EQ(runs[ii].config.at("constellation").at("altitude_km"), expected[ii].first);
        EXPECT_EQ(runs[ii].config.at("constellation").at("n_sats"), expected[ii].second);
        EXPECT_FALSE(runs[ii].config.contains("monte_carlo"));
        // Untouched values stay as they were
        EXPECT_EQ(runs[ii].config.at("constellation").at("inclination_deg"), 97.77);
    }
}

TEST(MonteCarloTest, RunsShareTheOutputDirectoryAndDatabase)
{
    json config           = base_config();
    config["monte_carlo"] = { { "constellation-altitude_km", { 550, 555, 560 } } };

    const auto runs = expand_monte_carlo(config);
    ASSERT_EQ(runs.size(), 3u);
    for (const auto& run : runs) {
        EXPECT_EQ(run.config.at("output").at("outdir"), "out/brazil");
        EXPECT_EQ(run.config.at("output").at("db_name"), "a.db");
    }
}

TEST(MonteCarloTest, ArraySegmentsBroadcastToElementsThatHaveTheRestOfThePath)
{
    json config           = base_config();
    config["monte_carlo"] = { { "sensors-fov-half_cross_track_deg", { 12, 14 } } };

    const auto runs = expand_monte_carlo(config);
    ASSERT_EQ(runs.size(), 2u);
    for (std::size_t ii = 0; ii < runs.size(); ++ii) {
        const double expected = ii == 0 ? 12 : 14;
        const auto& sensors   = runs[ii].config.at("sensors");
        EXPECT_FALSE(sensors[0].at("fov").contains("half_cross_track_deg")) << "circular sensor must be skipped";
        EXPECT_EQ(sensors[1].at("fov").at("half_cross_track_deg"), expected);
        EXPECT_EQ(sensors[2].at("fov").at("half_cross_track_deg"), expected);
    }
}

TEST(MonteCarloTest, NumericSegmentSelectsOneArrayElement)
{
    json config           = base_config();
    config["monte_carlo"] = { { "sensors-1-fov-half_along_track_deg", { 3, 4 } } };

    const auto runs = expand_monte_carlo(config);
    ASSERT_EQ(runs.size(), 2u);
    EXPECT_EQ(runs[1].config.at("sensors")[1].at("fov").at("half_along_track_deg"), 4);
    EXPECT_EQ(runs[1].config.at("sensors")[2].at("fov").at("half_along_track_deg"), 7.5);
}

TEST(MonteCarloTest, SweptConfigsParseIntoTraceConfig)
{
    json config           = base_config();
    config["monte_carlo"] = { { "constellation-altitude_km", { 600 } }, { "sensors-fov-half_cross_track_deg", { 15 } } };

    const TraceConfig traceConfig(expand_monte_carlo(config).at(0).config);
    using mp_units::si::unit_symbols::km;
    EXPECT_DOUBLE_EQ(traceConfig.constellationSettings.altitude.numerical_value_in(km), 600.0);
    EXPECT_EQ(traceConfig.sensorSettings.size(), 3u);
}

TEST(MonteCarloTest, RejectsChainsThatMatchNothing)
{
    json config           = base_config();
    config["monte_carlo"] = { { "constellation-altitutde_km", { 550 } } };
    EXPECT_THROW(expand_monte_carlo(config), std::runtime_error);

    config["monte_carlo"] = { { "sensors-7-name", { "x" } } };
    EXPECT_THROW(expand_monte_carlo(config), std::runtime_error);
}

namespace {

std::vector<json> swept_values(const json& spec)
{
    json config           = base_config();
    config["monte_carlo"] = { { "constellation-altitude_km", spec } };
    std::vector<json> values;
    for (const auto& run : expand_monte_carlo(config)) { values.push_back(run.config.at("constellation").at("altitude_km")); }
    return values;
}

} // namespace

TEST(MonteCarloTest, RangeMatchesTheEquivalentExplicitList)
{
    const std::vector<json> expected = { 500, 510, 520, 530, 540, 550, 560, 570, 580, 590, 600 };
    EXPECT_EQ(swept_values({ { "start", 500 }, { "end", 600 }, { "spacing", 10 } }), expected);
    EXPECT_EQ(swept_values(json(expected)), expected);
}

TEST(MonteCarloTest, RangeStopsBeforeAnEndThatIsNotOnAStep)
{
    EXPECT_EQ(swept_values({ { "start", 500 }, { "end", 595 }, { "spacing", 10 } }).back(), 590);
}

TEST(MonteCarloTest, RangeOfIntegersYieldsIntegers)
{
    for (const auto& value : swept_values({ { "start", 1 }, { "end", 3 }, { "spacing", 1 } })) { EXPECT_TRUE(value.is_number_integer()); }
}

TEST(MonteCarloTest, FractionalRangeKeepsItsEndWithoutRoundingNoise)
{
    const auto values = swept_values({ { "start", 0.0 }, { "end", 0.5 }, { "spacing", 0.1 } });
    ASSERT_EQ(values.size(), 6u);
    EXPECT_EQ(values[3], 0.3);
    EXPECT_EQ(values[5], 0.5);
}

TEST(MonteCarloTest, DescendingAndSinglePointRanges)
{
    EXPECT_EQ(swept_values({ { "start", 600 }, { "end", 580 }, { "spacing", -10 } }), (std::vector<json>{ 600, 590, 580 }));
    EXPECT_EQ(swept_values({ { "start", 550 }, { "end", 550 }, { "spacing", 5 } }), (std::vector<json>{ 550 }));
}

TEST(MonteCarloTest, RangesCombineWithOtherChains)
{
    json config           = base_config();
    config["monte_carlo"] = { { "constellation-altitude_km", { { "start", 550 }, { "end", 560 }, { "spacing", 5 } } },
                              { "constellation-n_sats", { 1, 2 } } };
    const auto runs = expand_monte_carlo(config);
    ASSERT_EQ(runs.size(), 6u);
    EXPECT_EQ(runs[5].parameters[0].second, 560);
    EXPECT_EQ(runs[5].parameters[1].second, 2);
}

TEST(MonteCarloTest, RejectsMalformedRanges)
{
    for (const json& bad : { json{ { "start", 500 }, { "end", 600 }, { "spacing", 0 } },
                             json{ { "start", 500 }, { "end", 600 }, { "spacing", -10 } },
                             json{ { "start", 600 }, { "end", 500 }, { "spacing", 10 } },
                             json{ { "start", 500 }, { "end", 600 } },
                             json{ { "start", 500 }, { "end", 600 }, { "step", 10 } },
                             json{ { "start", 500 }, { "end", 600 }, { "spacing", 10 }, { "extra", 1 } },
                             json{ { "start", "500" }, { "end", 600 }, { "spacing", 10 } },
                             json{ { "start", 0 }, { "end", 1e12 }, { "spacing", 1 } } }) {
        EXPECT_THROW(swept_values(bad), std::runtime_error) << bad.dump();
    }
}

TEST(MonteCarloTest, BlockCannotTargetItself)
{
    json config           = base_config();
    config["monte_carlo"] = { { "constellation-altitude_km", { 550, 555 } }, { "monte_carlo-constellation-altitude_km", { 1, 2 } } };
    EXPECT_THROW(expand_monte_carlo(config), std::runtime_error);
}

TEST(MonteCarloTest, SweptValuesAreNotExpandedAgain)
{
    json config           = base_config();
    const json nested     = { { "altitude_km", 600 }, { "monte_carlo", { { "constellation-altitude_km", { 1, 2 } } } } };
    config["monte_carlo"] = { { "constellation", { nested } } };

    const auto runs = expand_monte_carlo(config);
    ASSERT_EQ(runs.size(), 1u);
    EXPECT_FALSE(runs[0].config.contains("monte_carlo"));
    EXPECT_EQ(runs[0].config.at("constellation"), nested);
}

TEST(MonteCarloTest, RejectsTheLegacyHyphenatedKey)
{
    json config           = base_config();
    config["monte-carlo"] = { { "constellation-altitude_km", { 550, 555 } } };
    EXPECT_THROW(expand_monte_carlo(config), std::runtime_error);
}

TEST(MonteCarloTest, RejectsMalformedBlocks)
{
    json config = base_config();
    for (const json& bad : { json{ { "constellation-altitude_km", json::array() } },
                             json{ { "constellation-altitude_km", 550 } },
                             json{ { "constellation--altitude_km", { 550 } } },
                             json::array({ 1, 2 }) }) {
        config["monte_carlo"] = bad;
        EXPECT_THROW(expand_monte_carlo(config), std::runtime_error) << bad.dump();
    }
}

namespace fs = std::filesystem;

namespace {

/**
 * @brief Build a temporary path unique to the running test, so tests running in parallel never share files
 *
 * @param stem The file or directory name stem
 * @param extension The extension, including its dot (empty for directories)
 * @return std::filesystem::path The path in the system temporary directory
 */
std::filesystem::path build_test_temp_path(const std::string& stem, const std::string& extension = "")
{
    const testing::TestInfo* test = testing::UnitTest::GetInstance()->current_test_info();
    return std::filesystem::temp_directory_path() / (stem + "_" + test->test_suite_name() + "_" + test->name() + extension);
}

} // namespace

class ClearPreviousResultsTest : public testing::Test {
  protected:
    void SetUp() override
    {
        root = build_test_temp_path("astrea_monte_carlo_clear_test");
        fs::remove_all(root);
        fs::create_directories(root);
    }

    void TearDown() override { fs::remove_all(root); }

    void touch(const fs::path& path) const
    {
        fs::create_directories(path.parent_path());
        std::ofstream(path) << "x";
    }

    void write_manifest(const std::vector<std::string>& outdirs) const
    {
        json manifest = { { "runs", json::array() } };
        for (const auto& outdir : outdirs) { manifest["runs"].push_back({ { "outdir", outdir } }); }
        std::ofstream(root / "monte_carlo_manifest.json") << manifest.dump();
    }

    fs::path root;
};

TEST_F(ClearPreviousResultsTest, RemovesOnlyTheRunsAndPlotsOfThePreviousSweep)
{
    touch(root / "run_0000" / "results.db");
    touch(root / "run_0001" / "plots" / "map.png");
    touch(root / "plots" / "monte_carlo_gap_p95_hours_max.png");
    touch(root / "plots" / "monte_carlo_summary.csv");
    // Not part of the previous sweep: must survive
    touch(root / "run_0099" / "results.db");
    touch(root / "plots" / "notes.txt");
    touch(root / "plots" / "monte_carlo_hand_made.txt");
    touch(root / "notes.txt");
    // The manifest records paths relative to wherever the sweep was launched from
    write_manifest({ "some/other/place/run_0000", "some/other/place/run_0001" });

    EXPECT_EQ(clear_previous_monte_carlo_results(root), 5u);

    EXPECT_FALSE(fs::exists(root / "monte_carlo_manifest.json"));
    EXPECT_FALSE(fs::exists(root / "run_0000"));
    EXPECT_FALSE(fs::exists(root / "run_0001"));
    EXPECT_FALSE(fs::exists(root / "plots" / "monte_carlo_gap_p95_hours_max.png"));
    EXPECT_FALSE(fs::exists(root / "plots" / "monte_carlo_summary.csv"));
    EXPECT_TRUE(fs::exists(root / "run_0099" / "results.db"));
    EXPECT_TRUE(fs::exists(root / "plots" / "notes.txt"));
    EXPECT_TRUE(fs::exists(root / "plots" / "monte_carlo_hand_made.txt"));
    EXPECT_TRUE(fs::exists(root / "notes.txt"));
}

TEST_F(ClearPreviousResultsTest, NeverRemovesAnythingThatIsNotARunDirectory)
{
    touch(root / "important" / "data.db");
    touch(root / "run_" / "data.db");
    touch(root / "run_12ab" / "data.db");
    write_manifest({ "x/important", "x/run_", "x/run_12ab", "x/..", "" });

    // Only the manifest itself goes
    EXPECT_EQ(clear_previous_monte_carlo_results(root), 1u);
    EXPECT_TRUE(fs::exists(root / "important" / "data.db"));
    EXPECT_TRUE(fs::exists(root / "run_" / "data.db"));
    EXPECT_TRUE(fs::exists(root / "run_12ab" / "data.db"));
}

TEST_F(ClearPreviousResultsTest, DoesNothingWithoutAReadableManifest)
{
    touch(root / "run_0000" / "results.db");
    touch(root / "plots" / "monte_carlo_summary.csv");
    EXPECT_EQ(clear_previous_monte_carlo_results(root), 0u);

    std::ofstream(root / "monte_carlo_manifest.json") << "{ not json";
    EXPECT_EQ(clear_previous_monte_carlo_results(root), 0u);
    EXPECT_EQ(clear_previous_monte_carlo_results(root / "missing"), 0u);

    EXPECT_TRUE(fs::exists(root / "run_0000" / "results.db"));
    EXPECT_TRUE(fs::exists(root / "plots" / "monte_carlo_summary.csv"));
}
