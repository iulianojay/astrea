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

#include <gtest/gtest.h>

#include <filesystem>
#include <stdexcept>

#include <astro/propagation/force_models/space_weather/SpaceWeatherData.hpp>
#include <astro/time/Date.hpp>

using namespace astrea;
using namespace astro;

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

TEST(SpaceWeatherDataTest, DefaultConstructorCreatesEmptyData)
{
    SpaceWeatherData data;
    EXPECT_TRUE(data.empty());
    EXPECT_EQ(data.size(), 0U);
    EXPECT_TRUE(data.infile().empty());
    EXPECT_FALSE(data.start_date().has_value());
    EXPECT_FALSE(data.end_date().has_value());
}

TEST(SpaceWeatherDataTest, FileConstructorLoadsDataAndStoresMetadata)
{
    const std::filesystem::path infile = get_default_space_weather_data();
    SpaceWeatherData data(infile);

    EXPECT_FALSE(data.empty());
    EXPECT_GT(data.size(), 0U);
    EXPECT_EQ(data.infile(), infile);
    EXPECT_FALSE(data.start_date().has_value());
    EXPECT_FALSE(data.end_date().has_value());
}

TEST(SpaceWeatherDataTest, FileConstructorWithDateRangeFiltersRows)
{
    const Date start("1957 10 10", "%Y %m %d");
    const Date end("1957 10 20", "%Y %m %d");

    SpaceWeatherData data(get_default_space_weather_data(), start, end);
    ASSERT_FALSE(data.empty());

    EXPECT_TRUE(data.start_date().has_value());
    EXPECT_TRUE(data.end_date().has_value());
    EXPECT_EQ(*data.start_date(), start);
    EXPECT_EQ(*data.end_date(), end);

    for (const auto& row : data.data()) {
        EXPECT_GE(row.date, start);
        EXPECT_LE(row.date, end);
    }
}

TEST(SpaceWeatherDataTest, AtDateReturnsTheRowOfThatDay)
{
    SpaceWeatherData data(get_default_space_weather_data());
    ASSERT_GT(data.size(), 2U);

    // Any time within a row's day finds that row
    for (const std::size_t index : { std::size_t{ 0 }, data.size() / 2, data.size() - 1 }) {
        const Date midday = data[index].date + 13.0 * mp_units::si::unit_symbols::h;
        EXPECT_EQ(data.at(midday).date.year_month_day(), data[index].date.year_month_day());
    }
    EXPECT_THROW((void)data.at(data[0].date - 1.0 * mp_units::non_si::day), std::out_of_range);
    EXPECT_THROW((void)data.at(data[data.size() - 1].date + 1.0 * mp_units::non_si::day), std::out_of_range);
}

TEST(SpaceWeatherDataTest, AtDateFindsRowsAcrossMissingDays)
{
    SpaceWeatherData data(get_default_space_weather_data(), Date("1957 10 10", "%Y %m %d"), Date("1957 10 20", "%Y %m %d"));
    ASSERT_GT(data.size(), 5U);

    // Moving the first rows back a day leaves a missing day before row 5, so day offsets no longer equal row indices
    const Date missingDay = data[5].date - 1.0 * mp_units::non_si::day;
    for (std::size_t index = 0; index < 5; ++index) {
        data[index].date -= 1.0 * mp_units::non_si::day;
    }
    for (std::size_t index = 0; index < data.size(); ++index) {
        EXPECT_EQ(data.at(data[index].date).date.year_month_day(), data[index].date.year_month_day());
    }
    EXPECT_THROW((void)data.at(missingDay), std::out_of_range);
}

TEST(SpaceWeatherDataTest, AtThrowsWhenOutOfRange)
{
    SpaceWeatherData data(get_default_space_weather_data());
    ASSERT_FALSE(data.empty());

    EXPECT_THROW((void)data.at(data.size()), std::out_of_range);
}

TEST(SpaceWeatherDataTest, AtReturnsCorrectRow)
{
    SpaceWeatherData data(get_default_space_weather_data());
    ASSERT_FALSE(data.empty());

    const auto& row = data.at(0);
    EXPECT_EQ(row.date, data.data().front().date);
}

TEST(SpaceWeatherDataTest, SizeReturnsCorrectNumberOfRows)
{
    SpaceWeatherData data(get_default_space_weather_data());
    ASSERT_FALSE(data.empty());

    EXPECT_EQ(data.size(), data.data().size());
}

TEST(SpaceWeatherDataTest, EmptyReturnsTrueForEmptyData)
{
    SpaceWeatherData data;
    EXPECT_TRUE(data.empty());

    SpaceWeatherData data2(get_default_space_weather_data());
    EXPECT_FALSE(data2.empty());
}

TEST(SpaceWeatherDataTest, InfileReturnsCorrectPath)
{
    const std::filesystem::path infile = get_default_space_weather_data();
    SpaceWeatherData data(infile);
    EXPECT_EQ(data.infile(), infile);
}

TEST(SpaceWeatherDataTest, AccessOperatorReturnsCorrectRow)
{
    SpaceWeatherData data(get_default_space_weather_data());
    ASSERT_FALSE(data.empty());

    const auto& row = data[0];
    EXPECT_EQ(row.date, data.data().front().date);
}
