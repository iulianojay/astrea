

# File SpaceWeatherData.cpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**propagation**](dir_55ae0edd352c6621ebfa1115f28a0fff.md) **>** [**force\_models**](dir_0ce51a85166db93c377c5b7f000b236c.md) **>** [**space\_weather**](dir_ba92a5bb4647772267966b3cef944594.md) **>** [**SpaceWeatherData.cpp**](SpaceWeatherData_8cpp.md)

[Go to the documentation of this file](SpaceWeatherData_8cpp.md)


```C++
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
#include <astro/propagation/force_models/space_weather/SpaceWeatherData.hpp>

#include <algorithm>
#include <chrono>
#include <iterator>
#include <stdexcept>

#include <astro/propagation/force_models/space_weather/file_reader.hpp>

namespace astrea {
namespace astro {

std::filesystem::path get_default_space_weather_data()
{
    return std::filesystem::path(_ASTRO_ROOT_) / "data" / "space_weather" / "SpaceWeather-All-v1.2.txt";
}

SpaceWeatherData::SpaceWeatherData(const std::filesystem::path& infile, std::optional<Date> startDate, std::optional<Date> endDate) :
    _infile(infile),
    _startDate(startDate),
    _endDate(endDate),
    _data(read_space_weather_file(infile, startDate, endDate))
{
}

[[nodiscard]] std::size_t SpaceWeatherData::size() const { return _data.size(); }

[[nodiscard]] const std::vector<SpaceWeatherParameters>& SpaceWeatherData::data() const { return _data; }

[[nodiscard]] const std::filesystem::path& SpaceWeatherData::infile() const noexcept { return _infile; }

[[nodiscard]] bool SpaceWeatherData::empty() const noexcept { return _data.empty(); }

[[nodiscard]] const SpaceWeatherParameters& SpaceWeatherData::operator[](std::size_t index) const
{
    return _data[index];
}

[[nodiscard]] SpaceWeatherParameters& SpaceWeatherData::operator[](std::size_t index) { return _data[index]; }

[[nodiscard]] const SpaceWeatherParameters& SpaceWeatherData::at(std::size_t index) const { return _data.at(index); }

[[nodiscard]] SpaceWeatherParameters& SpaceWeatherData::at(std::size_t index) { return _data.at(index); }

[[nodiscard]] const SpaceWeatherParameters& SpaceWeatherData::at(const Date& date) const
{
    return _data[find_index_of_day(date)];
}

[[nodiscard]] SpaceWeatherParameters& SpaceWeatherData::at(const Date& date) { return _data[find_index_of_day(date)]; }

std::size_t SpaceWeatherData::find_index_of_day(const Date& date) const
{
    if (_data.empty()) { throw std::out_of_range("No space weather data for the specified date."); }
    const auto get_day = [](const Date& rowDate) { return std::chrono::sys_days(rowDate.year_month_day()); };
    const std::chrono::sys_days day = get_day(date);

    // Rows are daily, so the day offset from the first row is normally the row index
    const auto offset = (day - get_day(_data.front().date)).count();
    if (offset >= 0 && static_cast<std::size_t>(offset) < _data.size() &&
        get_day(_data[static_cast<std::size_t>(offset)].date) == day) {
        return static_cast<std::size_t>(offset);
    }

    // Otherwise (missing days), binary search the date-ordered rows
    const auto row =
        std::lower_bound(_data.begin(), _data.end(), day, [&](const SpaceWeatherParameters& params, const std::chrono::sys_days& target) {
            return get_day(params.date) < target;
        });
    if (row == _data.end() || get_day(row->date) != day) {
        throw std::out_of_range("No space weather data for the specified date.");
    }
    return static_cast<std::size_t>(std::distance(_data.begin(), row));
}

[[nodiscard]] const std::optional<Date>& SpaceWeatherData::start_date() const noexcept { return _startDate; }

[[nodiscard]] const std::optional<Date>& SpaceWeatherData::end_date() const noexcept { return _endDate; }

} // namespace astro
} // namespace astrea
```


