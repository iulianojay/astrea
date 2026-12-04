

# File GeoRegion.cpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**trace**](dir_e30098dbada9bbfb44888190c04e2af0.md) **>** [**trace**](dir_f04035ba8afac2675c737f654641e7b5.md) **>** [**platforms**](dir_4dbda61db413396ce1d3b920f98dbf93.md) **>** [**ground**](dir_f1cb7431ef00eaab1d7c5caeb9788760.md) **>** [**GeoRegion.cpp**](GeoRegion_8cpp.md)

[Go to the documentation of this file](GeoRegion_8cpp.md)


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

#include <trace/platforms/ground/GeoRegion.hpp>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <limits>
#include <sstream>
#include <stdexcept>

#include <mp-units/systems/si.h>

#include <trace/trace.macros.hpp>

namespace astrea {
namespace trace {

namespace {

using mp_units::si::unit_symbols::deg;

std::string lowercase(std::string text)
{
    std::transform(text.begin(), text.end(), text.begin(), [](const unsigned char c) { return std::tolower(c); });
    return text;
}

struct NaturalEarthLayer {
    const char* file;
    const char* kind;
    std::vector<const char*> nameProperties;
};

const NaturalEarthLayer COUNTRIES{ "ne_110m_admin_0_countries.geojson", "country", { "NAME", "NAME_LONG", "ADMIN", "ISO_A3" } };
const NaturalEarthLayer OCEANS{ "ne_110m_geography_marine_polys.geojson", "ocean or sea", { "name", "name_en" } };

const nlohmann::json& load_layer(const NaturalEarthLayer& layer)
{
    // Each layer is parsed once per process; the function-local statics make that thread-safe
    static const auto load = [](const char* file) {
        const std::filesystem::path path = std::filesystem::path(_TRACE_ROOT_) / "data" / "natural_earth" / file;
        std::ifstream stream(path);
        if (!stream) { throw std::runtime_error("Cannot open Natural Earth data file: " + path.string()); }
        return nlohmann::json::parse(stream);
    };
    if (&layer == &COUNTRIES) {
        static const nlohmann::json countries = load(COUNTRIES.file);
        return countries;
    }
    static const nlohmann::json oceans = load(OCEANS.file);
    return oceans;
}

GeoRegion find_feature(const NaturalEarthLayer& layer, const std::string& name)
{
    const std::string wanted = lowercase(name);
    std::vector<std::string> nearMatches;
    for (const auto& feature : load_layer(layer).at("features")) {
        const auto& properties = feature.at("properties");
        for (const char* property : layer.nameProperties) {
            if (!properties.contains(property) || !properties.at(property).is_string()) { continue; }
            const std::string value = properties.at(property).get<std::string>();
            if (lowercase(value) == wanted) {
                // Report the canonical name, not whichever alias matched
                const std::string display = properties.at(layer.nameProperties.front()).get<std::string>();
                return GeoRegion::from_geojson(feature.at("geometry"), display);
            }
            if (!wanted.empty() && lowercase(value).find(wanted) != std::string::npos &&
                std::find(nearMatches.begin(), nearMatches.end(), value) == nearMatches.end()) {
                nearMatches.push_back(value);
            }
        }
    }

    std::ostringstream message;
    message << "No " << layer.kind << " named '" << name << "' in the Natural Earth data";
    if (!nearMatches.empty()) {
        message << ". Did you mean:";
        for (std::size_t ii = 0; ii < nearMatches.size(); ++ii) { message << (ii == 0 ? " " : ", ") << "'" << nearMatches[ii] << "'"; }
        message << "?";
    }
    throw std::invalid_argument(message.str());
}

GeoRegion::Polygon parse_polygon(const nlohmann::json& coordinates)
{
    GeoRegion::Polygon polygon;
    for (const auto& ring : coordinates) {
        GeoRegion::Ring vertices;
        vertices.reserve(ring.size());
        for (const auto& vertex : ring) { vertices.emplace_back(vertex.at(0).get<double>(), vertex.at(1).get<double>()); }
        polygon.push_back(std::move(vertices));
    }
    return polygon;
}

bool ring_crossings_odd(const GeoRegion::Ring& ring, const double lon, const double lat)
{
    bool inside = false;
    for (std::size_t ii = 0, jj = ring.size() - 1; ii < ring.size(); jj = ii++) {
        const auto& [lonI, latI] = ring[ii];
        const auto& [lonJ, latJ] = ring[jj];
        if ((latI > lat) != (latJ > lat)) {
            const double crossingLon = lonI + (lat - latI) / (latJ - latI) * (lonJ - lonI);
            if (lon < crossingLon) { inside = !inside; }
        }
    }
    return inside;
}

} // namespace

GeoRegion::GeoRegion(std::vector<Polygon> polygons, std::string name) :
    _name(std::move(name))
{
    for (auto& polygon : polygons) { add_polygon(std::move(polygon)); }
}

GeoRegion GeoRegion::country(const std::string& name) { return find_feature(COUNTRIES, name); }

GeoRegion GeoRegion::ocean(const std::string& name) { return find_feature(OCEANS, name); }

GeoRegion GeoRegion::from_geojson(const nlohmann::json& geometry, std::string name)
{
    const std::string type = geometry.at("type").get<std::string>();
    std::vector<Polygon> polygons;
    if (type == "Polygon") { polygons.push_back(parse_polygon(geometry.at("coordinates"))); }
    else if (type == "MultiPolygon") {
        for (const auto& coordinates : geometry.at("coordinates")) { polygons.push_back(parse_polygon(coordinates)); }
    }
    else {
        throw std::invalid_argument("Region '" + name + "' must be a GeoJSON Polygon or MultiPolygon, not " + type);
    }
    return GeoRegion(std::move(polygons), std::move(name));
}

GeoRegion& GeoRegion::operator|=(const GeoRegion& other)
{
    _polygons.insert(_polygons.end(), other._polygons.begin(), other._polygons.end());
    if (_name.empty()) { _name = other._name; }
    else if (!other._name.empty()) {
        _name += ", " + other._name;
    }
    return *this;
}

void GeoRegion::add_polygon(Polygon polygon)
{
    BoundedPolygon bounded{ std::move(polygon),
                            std::numeric_limits<double>::infinity(),
                            -std::numeric_limits<double>::infinity(),
                            std::numeric_limits<double>::infinity(),
                            -std::numeric_limits<double>::infinity() };
    for (const auto& ring : bounded.rings) {
        if (ring.size() < 3) { throw std::invalid_argument("Region '" + _name + "' has a ring with fewer than three vertices"); }
        for (const auto& [lon, lat] : ring) {
            if (!(std::abs(lat) <= 90.0) || !(std::abs(lon) <= 180.0)) {
                throw std::invalid_argument("Region '" + _name + "' has a vertex outside [-180, 180] x [-90, 90] deg");
            }
            bounded.minLon = std::min(bounded.minLon, lon);
            bounded.maxLon = std::max(bounded.maxLon, lon);
            bounded.minLat = std::min(bounded.minLat, lat);
            bounded.maxLat = std::max(bounded.maxLat, lat);
        }
    }
    if (!bounded.rings.empty()) { _polygons.push_back(std::move(bounded)); }
}

bool GeoRegion::contains(const Angle& latitude, const Angle& longitude) const
{
    const double lat = latitude.numerical_value_in(deg);
    double lon       = std::fmod(longitude.numerical_value_in(deg) + 180.0, 360.0);
    lon              = (lon < 0.0 ? lon + 360.0 : lon) - 180.0;

    for (const auto& polygon : _polygons) {
        // A point exactly on the antimeridian is also tested at +180, where split polygons keep their eastern edge
        const bool inBoxWest = lon >= polygon.minLon && lon <= polygon.maxLon;
        const bool inBoxEast = lon == -180.0 && polygon.maxLon == 180.0;
        if (lat < polygon.minLat || lat > polygon.maxLat || (!inBoxWest && !inBoxEast)) { continue; }

        for (const double testLon : { lon, inBoxEast ? 180.0 : lon }) {
            bool inside = false;
            for (const auto& ring : polygon.rings) {
                if (ring_crossings_odd(ring, testLon, lat)) { inside = !inside; }
            }
            if (inside) { return true; }
        }
    }
    return false;
}

LatRange GeoRegion::lat_bounds() const
{
    if (empty()) { throw std::logic_error("Cannot take the bounds of an empty region"); }
    double minLat = 90.0, maxLat = -90.0;
    for (const auto& polygon : _polygons) {
        minLat = std::min(minLat, polygon.minLat);
        maxLat = std::max(maxLat, polygon.maxLat);
    }
    return { minLat * deg, maxLat * deg };
}

LonRange GeoRegion::lon_bounds() const
{
    if (empty()) { throw std::logic_error("Cannot take the bounds of an empty region"); }
    double minLon = 180.0, maxLon = -180.0;
    for (const auto& polygon : _polygons) {
        minLon = std::min(minLon, polygon.minLon);
        maxLon = std::max(maxLon, polygon.maxLon);
    }
    return { minLon * deg, maxLon * deg };
}

} // namespace trace
} // namespace astrea
```


