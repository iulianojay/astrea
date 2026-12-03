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

#include <stdexcept>
#include <string>

#include <gtest/gtest.h>

#include <astro/astro.hpp>
#include <trace/analysis/TraceConfig.hpp>
#include <trace/trace.hpp>

using namespace astrea;
using namespace trace;
using mp_units::si::unit_symbols::deg;

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

namespace {

bool contains(const GeoRegion& region, const double lat, const double lon) { return region.contains(lat * deg, lon * deg); }

std::string error_message(const std::function<void()>& action)
{
    try {
        action();
    }
    catch (const std::exception& error) {
        return error.what();
    }
    return "";
}

} // namespace

TEST(GeoRegionTest, PolygonWithHoleUsesTheEvenOddRule)
{
    const GeoRegion square({ { { { 0, 0 }, { 10, 0 }, { 10, 10 }, { 0, 10 }, { 0, 0 } },
                               { { 4, 4 }, { 6, 4 }, { 6, 6 }, { 4, 6 }, { 4, 4 } } } },
                           "square with hole");
    EXPECT_TRUE(contains(square, 2.0, 2.0));
    EXPECT_FALSE(contains(square, 5.0, 5.0)); // in the hole
    EXPECT_FALSE(contains(square, 15.0, 5.0));
    EXPECT_FALSE(contains(square, 5.0, -1.0));
    EXPECT_TRUE(contains(square, 2.0, 362.0)); // longitude wraps
}

TEST(GeoRegionTest, RejectsMalformedPolygons)
{
    EXPECT_THROW(GeoRegion({ { { { 0, 0 }, { 1, 1 } } } }, "line"), std::invalid_argument);
    EXPECT_THROW(GeoRegion({ { { { 0, 0 }, { 1, 95 }, { 2, 0 } } } }, "past the pole"), std::invalid_argument);
    EXPECT_THROW(GeoRegion::from_geojson({ { "type", "Point" }, { "coordinates", { 0, 0 } } }, "point"), std::invalid_argument);
    EXPECT_THROW(GeoRegion().lat_bounds(), std::logic_error);
}

TEST(GeoRegionTest, CountriesMatchByNameLongNameOrIsoCodeIgnoringCase)
{
    for (const std::string name : { "Brazil", "brazil", "BRA" }) {
        const GeoRegion brazil = GeoRegion::country(name);
        EXPECT_EQ(brazil.get_name(), "Brazil");
        EXPECT_TRUE(contains(brazil, -15.79, -47.88));  // Brasilia
        EXPECT_TRUE(contains(brazil, -3.12, -60.02));   // Manaus
        EXPECT_FALSE(contains(brazil, -12.05, -77.04)); // Lima
        EXPECT_FALSE(contains(brazil, -20.0, -30.0));   // Atlantic
    }
    EXPECT_TRUE(contains(GeoRegion::country("United States of America"), 39.74, -104.99)); // Denver
}

TEST(GeoRegionTest, EnclavesAreHoles)
{
    const GeoRegion southAfrica = GeoRegion::country("South Africa");
    EXPECT_TRUE(contains(southAfrica, -26.20, 28.05));  // Johannesburg
    EXPECT_FALSE(contains(southAfrica, -29.31, 27.48)); // Maseru, Lesotho
    EXPECT_TRUE(contains(GeoRegion::country("Lesotho"), -29.31, 27.48));
}

TEST(GeoRegionTest, RegionsSplitAtTheAntimeridianOrClosedAtThePoles)
{
    const GeoRegion russia = GeoRegion::country("Russia");
    EXPECT_TRUE(contains(russia, 55.75, 37.62));   // Moscow
    EXPECT_TRUE(contains(russia, 66.0, -172.0));   // Chukotka, east of the antimeridian
    EXPECT_FALSE(contains(russia, 64.0, -150.0));  // Alaska
    EXPECT_EQ(russia.lon_bounds().first, -180.0 * deg);

    EXPECT_TRUE(contains(GeoRegion::country("Antarctica"), -89.9, 123.0));
    EXPECT_TRUE(contains(GeoRegion::ocean("Arctic Ocean"), 89.5, 50.0));
}

TEST(GeoRegionTest, OceansMatchByNameIgnoringCase)
{
    const GeoRegion northAtlantic = GeoRegion::ocean("north atlantic ocean");
    EXPECT_TRUE(contains(northAtlantic, 30.0, -40.0));
    EXPECT_FALSE(contains(northAtlantic, -30.0, -20.0));
    EXPECT_FALSE(contains(northAtlantic, 40.0, -100.0)); // land
    EXPECT_TRUE(contains(GeoRegion::ocean("South Atlantic Ocean"), -30.0, -20.0));
    EXPECT_TRUE(contains(GeoRegion::ocean("Indian Ocean"), -20.0, 80.0));
    EXPECT_TRUE(contains(GeoRegion::ocean("Gulf of Mexico"), 25.0, -90.0));
}

TEST(GeoRegionTest, UnknownNamesSuggestNearMatches)
{
    const std::string message = error_message([] { GeoRegion::ocean("Atlantic"); });
    EXPECT_NE(message.find("North Atlantic Ocean"), std::string::npos) << message;
    EXPECT_NE(message.find("South Atlantic Ocean"), std::string::npos) << message;
    EXPECT_THROW(GeoRegion::country("Atlantis"), std::invalid_argument);
}

TEST(GeoRegionTest, UnionContainsBothRegions)
{
    GeoRegion region = GeoRegion::country("Brazil");
    region |= GeoRegion::country("Argentina");
    EXPECT_EQ(region.get_name(), "Brazil, Argentina");
    EXPECT_TRUE(contains(region, -15.79, -47.88));  // Brasilia
    EXPECT_TRUE(contains(region, -34.60, -58.38));  // Buenos Aires
    EXPECT_FALSE(contains(region, -33.45, -70.67)); // Santiago
}

TEST(GeoRegionTest, GridKeepsOnlyPointsInsideTheRegion)
{
    const GeoRegion brazil = GeoRegion::country("Brazil");
    const Grid<astro::planets::Earth> grid(brazil, GridType::UNIFORM, 1.0 * deg);

    // Brazil covers about 8.5 million km^2, roughly 700 one-degree cells this close to the equator
    EXPECT_GT(grid.size(), 600u);
    EXPECT_LT(grid.size(), 800u);
    EXPECT_EQ(grid.get_grid_type(), GridType::UNIFORM);
    for (const auto& point : grid) { EXPECT_TRUE(brazil.contains(point.get_latitude(), point.get_longitude())); }

    // Ranges limit the grid to part of the region
    const Grid<astro::planets::Earth> south(brazil, GridType::UNIFORM, 1.0 * deg, 0.0 * mp_units::one, LatRange{ -35.0 * deg, -20.0 * deg });
    EXPECT_GT(south.size(), 0u);
    EXPECT_LT(south.size(), grid.size());
    for (const auto& point : south) { EXPECT_LE(point.get_latitude(), -20.0 * deg); }

    EXPECT_THROW(Grid<astro::planets::Earth>(GeoRegion(), GridType::UNIFORM), std::invalid_argument);
}

TEST(GeoRegionTest, GridSettingsAcceptRegionsInPlaceOfRanges)
{
    const auto settings = GridSettings(nlohmann::json::parse(R"({
        "type": "Uniform", "spacing_deg": 2, "country": ["Brazil", "Argentina"], "ocean": "South Atlantic Ocean"
    })"));
    EXPECT_EQ(settings.type, GridType::UNIFORM);
    EXPECT_FALSE(settings.latRange.has_value());
    EXPECT_EQ(settings.region.get_name(), "Brazil, Argentina, South Atlantic Ocean");

    // A box still works, a region needs no box, and either is required
    EXPECT_NO_THROW(GridSettings(nlohmann::json::parse(R"({"type": "uniform", "spacing_deg": 1, "lat_range_deg": [0, 1], "lon_range_deg": [0, 1]})")));
    EXPECT_THROW(GridSettings(nlohmann::json::parse(R"({"type": "uniform", "spacing_deg": 1})")), std::runtime_error);
    EXPECT_THROW(GridSettings(nlohmann::json::parse(R"({"type": "uniform", "spacing_deg": 1, "country": "Brazill"})")), std::invalid_argument);
    EXPECT_THROW(GridSettings(nlohmann::json::parse(R"({"type": "uniform", "spacing_deg": 1, "country": 5})")), std::runtime_error);
    EXPECT_THROW(GridSettings(nlohmann::json::parse(R"({"type": "manual", "spacing_deg": 1, "country": "Brazil"})")), std::runtime_error);
    EXPECT_EQ(
        GridSettings(nlohmann::json::parse(R"({"type": "weighted_ns", "weight": 0.5, "spacing_deg": 1, "country": "Chile"})")).type,
        GridType::WEIGHTED_NS
    );
}
