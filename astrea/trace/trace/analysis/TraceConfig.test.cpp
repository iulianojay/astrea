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

#include <cmath>
#include <numbers>
#include <stdexcept>

#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

#include <astro/astro.hpp>
#include <trace/analysis/TraceConfig.hpp>

using namespace astrea;
using namespace trace;

using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

namespace {

double boresight_component(const SensorSettings& sensor, const std::size_t index)
{
    return sensor.boresight[index].numerical_value_in(km) / sensor.boresight.norm().numerical_value_in(km);
}

} // namespace

TEST(SensorSettingsTest, CircularSensorDefaultsToNadir)
{
    const SensorSettings sensor(nlohmann::json::parse(R"({"name": "cone", "fov": {"type": "circular", "half_cone_angle_deg": 30}})"));
    EXPECT_EQ(sensor.name, "cone");
    EXPECT_EQ(sensor.type, "circular");
    EXPECT_EQ(sensor.halfConeAngle, 30.0 * deg);
    EXPECT_DOUBLE_EQ(boresight_component(sensor, 0), -1.0);
    EXPECT_DOUBLE_EQ(boresight_component(sensor, 1), 0.0);
    EXPECT_DOUBLE_EQ(boresight_component(sensor, 2), 0.0);
}

TEST(SensorSettingsTest, RectangularSensorReadsBothHalfAngles)
{
    const SensorSettings sensor(nlohmann::json::parse(R"({
        "name": "imager", "fov": {"type": "rectangular", "half_cross_track_deg": 10, "half_along_track_deg": 7.5}
    })"));
    EXPECT_EQ(sensor.type, "rectangular");
    EXPECT_EQ(sensor.halfCrossTrack, 10.0 * deg);
    EXPECT_EQ(sensor.halfAlongTrack, 7.5 * deg);

    // Each shape requires its own keys
    EXPECT_ANY_THROW(SensorSettings(nlohmann::json::parse(R"({"name": "s", "fov": {"type": "rectangular", "half_cone_angle_deg": 10}})")));
    EXPECT_ANY_THROW(SensorSettings(nlohmann::json::parse(R"({"name": "s", "fov": {"type": "circular", "half_cross_track_deg": 10}})")));
}

TEST(SensorSettingsTest, UnknownFieldOfViewTypeIsRejected)
{
    EXPECT_THROW(SensorSettings(nlohmann::json::parse(R"({"name": "s", "fov": {"type": "hexagonal", "half_cone_angle_deg": 10}})")), std::runtime_error);
}

TEST(SensorSettingsTest, OffNadirAngleTiltsTheBoresightTowardCrossTrack)
{
    for (const double angle : { 25.0, -25.0, 0.0 }) {
        const SensorSettings sensor(
            nlohmann::json::parse(
                R"({"name": "s", "fov": {"type": "circular", "half_cone_angle_deg": 5}, "off_nadir_cross_track_deg": )" +
                std::to_string(angle) + "}"
            )
        );
        const double radians = angle * std::numbers::pi / 180.0;
        EXPECT_NEAR(boresight_component(sensor, 0), -std::cos(radians), 1.0e-12) << angle;
        EXPECT_NEAR(boresight_component(sensor, 1), 0.0, 1.0e-12) << angle;
        EXPECT_NEAR(boresight_component(sensor, 2), std::sin(radians), 1.0e-12) << angle;
    }
}

TEST(SensorSettingsTest, ExplicitBoresightTakesPrecedenceAndMustHaveThreeElements)
{
    const SensorSettings sensor(nlohmann::json::parse(R"({
        "name": "s", "fov": {"type": "circular", "half_cone_angle_deg": 5},
        "boresight": [1, 0, 0], "off_nadir_cross_track_deg": 45
    })"));
    EXPECT_DOUBLE_EQ(boresight_component(sensor, 0), 1.0);
    EXPECT_DOUBLE_EQ(boresight_component(sensor, 2), 0.0);

    EXPECT_THROW(
        SensorSettings(nlohmann::json::parse(R"({"name": "s", "fov": {"type": "circular", "half_cone_angle_deg": 5}, "boresight": [1, 0]})")),
        std::runtime_error
    );
}

TEST(TraceConfigTest, ReadsEverySensor)
{
    const TraceConfig config(nlohmann::json::parse(R"({
        "analysis": {"sim_time_days": 1, "resolution_min": 1, "epoch": "2026-06-01 00:00:00"},
        "constellation": {"altitude_km": 555, "inclination_deg": 97.7, "n_sats": 2, "n_planes": 1, "phasing": 1,
                          "anchor_raan_deg": 0, "anchor_true_anomaly_deg": 0},
        "sensors": [
            {"name": "left", "fov": {"type": "rectangular", "half_cross_track_deg": 10, "half_along_track_deg": 7.5},
             "off_nadir_cross_track_deg": -25},
            {"name": "right", "fov": {"type": "rectangular", "half_cross_track_deg": 10, "half_along_track_deg": 7.5},
             "off_nadir_cross_track_deg": 25},
            {"name": "cone", "fov": {"type": "circular", "half_cone_angle_deg": 20}}
        ],
        "grounds": {"grids": [{"type": "equal_area", "spacing_deg": 2, "lat_range_deg": [-10, 10], "lon_range_deg": [0, 20]}]},
        "output": {"outdir": "out", "db_name": "out.db", "print_progress": false, "run_plotter": false, "save_results": false}
    })"));

    ASSERT_EQ(config.sensorSettings.size(), 3);
    EXPECT_EQ(config.sensorSettings[0].name, "left");
    EXPECT_EQ(config.sensorSettings[1].name, "right");
    EXPECT_EQ(config.sensorSettings[2].name, "cone");
    EXPECT_LT(boresight_component(config.sensorSettings[0], 2), 0.0);
    EXPECT_GT(boresight_component(config.sensorSettings[1], 2), 0.0);

    const auto& grid = config.groundSettings.gridSettings;
    EXPECT_EQ(grid.type, GridType::EQUAL_AREA);
    EXPECT_TRUE(grid.region.empty());
    ASSERT_TRUE(grid.latRange.has_value());
    ASSERT_TRUE(grid.lonRange.has_value());
}
