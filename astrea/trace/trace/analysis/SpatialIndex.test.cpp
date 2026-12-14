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
#include <array>
#include <cmath>
#include <memory>
#include <numbers>
#include <random>
#include <tuple>
#include <unordered_set>
#include <vector>

#include <gtest/gtest.h>

#include <astro/astro.hpp>
#include <trace/analysis/SpatialIndex.hpp>
#include <trace/platforms/ground/GroundPoint.hpp>

using namespace astrea;
using namespace astro;
using namespace trace;

using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

TEST(SpatialIndexTest, IncludesPointsAcrossDateLineAndNearPole)
{
    SpatialIndex index;
    index.add_ground_point(0, 0.0 * deg, -179.0 * deg);
    index.add_ground_point(1, 89.0 * deg, -90.0 * deg);
    index.add_ground_point(2, 85.0 * deg, 40.0 * deg);

    EXPECT_TRUE(index.get_nearby_ground_points(0.0 * deg, 179.0 * deg, 3.0 * deg).contains(0));
    EXPECT_TRUE(index.get_nearby_ground_points(89.0 * deg, 90.0 * deg, 3.0 * deg).contains(1));
    EXPECT_TRUE(index.get_nearby_ground_points(85.0 * deg, 0.0 * deg, 4.0 * deg).contains(2));
}

TEST(SpatialIndexTest, PointsOnTheBoundaryOfTheGridAreFound)
{
    // Latitude 90 and longitude 180 fall one past the last bin and are clamped into it; 7 deg does not divide 360
    SpatialIndex index(7.0 * deg);
    index.add_ground_point(0, 90.0 * deg, 0.0 * deg);
    index.add_ground_point(1, -90.0 * deg, 123.0 * deg);
    index.add_ground_point(2, 0.0 * deg, 180.0 * deg);
    index.add_ground_point(3, 0.0 * deg, -180.0 * deg);

    EXPECT_TRUE(index.get_nearby_ground_points(89.5 * deg, -170.0 * deg, 1.0 * deg).contains(0));
    EXPECT_TRUE(index.get_nearby_ground_points(-89.5 * deg, 10.0 * deg, 1.0 * deg).contains(1));
    for (const double lon : { 179.5, -179.5 }) {
        const auto nearby = index.get_nearby_ground_points(0.0 * deg, lon * deg, 1.0 * deg);
        EXPECT_TRUE(nearby.contains(2)) << lon;
        EXPECT_TRUE(nearby.contains(3)) << lon;
    }

    EXPECT_EQ(index.get_all_ground_points().size(), 4);
    index.clear();
    EXPECT_TRUE(index.get_all_ground_points().empty());
    EXPECT_TRUE(index.get_nearby_ground_points(0.0 * deg, 180.0 * deg, 180.0 * deg).empty());
}

TEST(SpatialIndexTest, NeverMissesAPointWithinTheSearchRadius)
{
    using mp_units::si::unit_symbols::rad;

    // Scattered points, built through the ground-point constructor with a bin size other than the default
    std::mt19937 rng(42);
    std::uniform_real_distribution<double> uniform(-1.0, 1.0);
    GroundPointRefVec points;
    for (int ii = 0; ii < 2000; ++ii) {
        const double lat = std::asin(uniform(rng)) * 180.0 / std::numbers::pi; // uniform over the sphere
        const double lon = 180.0 * uniform(rng);
        points.push_back(std::make_shared<GroundPoint<planets::Earth>>(lat * deg, lon * deg));
    }

    std::vector<std::array<double, 2>> centers; // geocentric (lat, lon) of each point, as the index bins them
    for (const auto& point : points) {
        const auto position = point->get_position();
        centers.push_back(
            { std::asin((position.get_z() / position.norm()).numerical_value_in(mp_units::one)),
              std::atan2(position.get_y().numerical_value_in(km), position.get_x().numerical_value_in(km)) }
        );
    }

    for (const double binSizeDeg : { 3.0, 7.0, 10.0, 25.0 }) {
        const SpatialIndex index(points, binSizeDeg * deg);
        for (int query = 0; query < 300; ++query) {
            // Bias half the queries toward the poles and the date line, where the longitude search widens or wraps
            const double lat =
                query % 2 ? 90.0 * uniform(rng) : std::copysign(75.0 + 15.0 * std::abs(uniform(rng)), uniform(rng));
            const double lon    = query % 4 == 1 ? std::copysign(175.0 + 5.0 * std::abs(uniform(rng)), uniform(rng)) :
                                                   180.0 * uniform(rng);
            const double radius = 1.0 + 29.0 * std::abs(uniform(rng));

            const double latRad = lat * std::numbers::pi / 180.0;
            const double lonRad = lon * std::numbers::pi / 180.0;
            const auto nearby   = index.get_nearby_ground_points(lat * deg, lon * deg, radius * deg);
            for (std::size_t ii = 0; ii < centers.size(); ++ii) {
                const auto [pLat, pLon] = centers[ii];
                const double cosDistance =
                    std::sin(latRad) * std::sin(pLat) + std::cos(latRad) * std::cos(pLat) * std::cos(lonRad - pLon);
                if (std::acos(std::clamp(cosDistance, -1.0, 1.0)) <= radius * std::numbers::pi / 180.0) {
                    ASSERT_TRUE(nearby.contains(ii)) << "bin " << binSizeDeg << " deg, query (" << lat << ", " << lon
                                                     << ") r=" << radius << " missed point " << ii;
                }
            }
        }
    }
}

TEST(SpatialIndexTest, BufferOverloadMatchesSetOverload)
{
    SpatialIndex index(5.0 * deg);
    std::size_t next = 0;
    for (int lat = -85; lat <= 85; lat += 10) {
        for (int lon = -175; lon <= 175; lon += 10) {
            index.add_ground_point(next++, lat * deg, lon * deg);
        }
    }

    // Includes queries that wrap the date line, reach a pole, or span every longitude.
    for (const auto& [lat, lon, radius] : std::vector<std::tuple<double, double, double>>{
             { 0.0, 179.0, 3.0 }, { 40.0, -178.0, 12.0 }, { 89.0, 10.0, 3.0 }, { -60.0, 0.0, 25.0 }, { 10.0, 90.0, 95.0 } }) {
        const auto expected = index.get_nearby_ground_points(lat * deg, lon * deg, radius * deg);
        std::vector<std::size_t> nearby;
        index.get_nearby_ground_points(lat * deg, lon * deg, radius * deg, nearby);
        EXPECT_EQ(std::unordered_set<std::size_t>(nearby.begin(), nearby.end()), expected);
        EXPECT_EQ(nearby.size(), expected.size()) << "buffer overload returned duplicates";
    }
}
