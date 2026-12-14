/**
 * @file GeoRegion.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Geographic regions (countries, oceans) described by latitude/longitude polygons.
 * @date 2026-12-03
 *
 * @copyright Copyright (c) 2025-2026 Jay Iuliano
 *
 * The GNU Lesser General Public License (LGPL)
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 *
 */
#pragma once

#include <string>
#include <utility>
#include <vector>

#include <nlohmann/json.hpp>

#include <units/units.hpp>

#include <trace/types/typedefs.hpp>

namespace astrea {
namespace trace {

/**
 * @brief A region of the Earth's surface bounded by one or more polygons in geodetic latitude/longitude.
 *
 * Polygons are treated as planar in longitude/latitude, which matches how Natural Earth and GeoJSON data are drawn:
 * features crossing the antimeridian are split into parts on either side of it, and polar caps close along +/-90 deg.
 * Each polygon holds an outer ring followed by any holes, combined with the even-odd rule, and a point is in the region
 * if it lies in any of its polygons.
 *
 * Named countries and oceans are looked up in the bundled Natural Earth 1:110m data (see data/natural_earth).
 */
class GeoRegion {
  public:
    /// A closed ring of (longitude, latitude) vertices in degrees
    using Ring = std::vector<std::pair<double, double>>;

    /// An outer ring followed by any holes
    using Polygon = std::vector<Ring>;

    /**
     * @brief Construct an empty region, which contains no points.
     */
    GeoRegion() = default;

    /**
     * @brief Construct a region from polygons.
     *
     * @param polygons Polygons in (longitude, latitude) degrees; each is an outer ring followed by any holes.
     * @param name Human-readable name of the region.
     * @throws std::invalid_argument If any ring has fewer than three vertices or a coordinate is out of range.
     */
    GeoRegion(std::vector<Polygon> polygons, std::string name);

    /**
     * @brief Look up a country by name in the bundled Natural Earth data.
     *
     * Matches the country's short name, long name, administrative name, or ISO 3166-1 alpha-3 code, ignoring case,
     * e.g. "Brazil", "united states of america" or "BRA".
     *
     * @param name The country to find.
     * @return GeoRegion The country's boundary.
     * @throws std::invalid_argument If no country matches, listing near matches.
     */
    static GeoRegion country(const std::string& name);

    /**
     * @brief Look up an ocean or sea by name in the bundled Natural Earth data, ignoring case.
     *
     * Examples: "North Atlantic Ocean", "Indian Ocean", "Mediterranean Sea", "Gulf of Mexico".
     *
     * @param name The ocean or sea to find.
     * @return GeoRegion The ocean's boundary.
     * @throws std::invalid_argument If no ocean or sea matches, listing near matches.
     */
    static GeoRegion ocean(const std::string& name);

    /**
     * @brief Build a region from a GeoJSON Polygon or MultiPolygon geometry.
     *
     * @param geometry A GeoJSON geometry object.
     * @param name Human-readable name of the region.
     * @return GeoRegion The region.
     * @throws std::invalid_argument If the geometry is not a Polygon or MultiPolygon.
     */
    static GeoRegion from_geojson(const nlohmann::json& geometry, std::string name);

    /**
     * @brief Add another region to this one, so that this region contains the points of both.
     *
     * @param other The region to add.
     * @return GeoRegion& This region.
     */
    GeoRegion& operator|=(const GeoRegion& other);

    /**
     * @brief Check whether a point lies inside the region.
     *
     * @param latitude Geodetic latitude of the point.
     * @param longitude Longitude of the point; any value is wrapped into [-180, 180).
     * @return true If the point is inside the region.
     */
    bool contains(const Angle& latitude, const Angle& longitude) const;

    /**
     * @brief Latitude extent of the region.
     *
     * @return LatRange (minimum, maximum) latitude.
     * @throws std::logic_error If the region is empty.
     */
    LatRange lat_bounds() const;

    /**
     * @brief Longitude extent of the region. Regions crossing the antimeridian span the full [-180, 180] range.
     *
     * @return LonRange (minimum, maximum) longitude.
     * @throws std::logic_error If the region is empty.
     */
    LonRange lon_bounds() const;

    /**
     * @brief Name of the region.
     *
     * @return const std::string& The name.
     */
    const std::string& get_name() const { return _name; }

    /**
     * @brief Whether the region has no polygons.
     *
     * @return true If the region is empty.
     */
    bool empty() const { return _polygons.empty(); }

  private:
    /// A polygon together with its bounding box, so most points are rejected without walking its edges
    struct BoundedPolygon {
        Polygon rings;
        double minLon, maxLon, minLat, maxLat;
    };

    std::vector<BoundedPolygon> _polygons; //!< Polygons making up the region
    std::string _name;                     //!< Human-readable name

    void add_polygon(Polygon polygon);
};

} // namespace trace
} // namespace astrea
