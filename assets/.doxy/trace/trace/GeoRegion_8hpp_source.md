

# File GeoRegion.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**trace**](dir_e30098dbada9bbfb44888190c04e2af0.md) **>** [**trace**](dir_f04035ba8afac2675c737f654641e7b5.md) **>** [**platforms**](dir_4dbda61db413396ce1d3b920f98dbf93.md) **>** [**ground**](dir_f1cb7431ef00eaab1d7c5caeb9788760.md) **>** [**GeoRegion.hpp**](GeoRegion_8hpp.md)

[Go to the documentation of this file](GeoRegion_8hpp.md)


```C++

#pragma once

#include <string>
#include <utility>
#include <vector>

#include <nlohmann/json.hpp>

#include <units/units.hpp>

#include <trace/types/typedefs.hpp>

namespace astrea {
namespace trace {

class GeoRegion {
  public:
    using Ring = std::vector<std::pair<double, double>>;

    using Polygon = std::vector<Ring>;

    GeoRegion() = default;

    GeoRegion(std::vector<Polygon> polygons, std::string name);

    static GeoRegion country(const std::string& name);

    static GeoRegion ocean(const std::string& name);

    static GeoRegion from_geojson(const nlohmann::json& geometry, std::string name);

    GeoRegion& operator|=(const GeoRegion& other);

    bool contains(const Angle& latitude, const Angle& longitude) const;

    LatRange lat_bounds() const;

    LonRange lon_bounds() const;

    const std::string& get_name() const { return _name; }

    bool empty() const { return _polygons.empty(); }

  private:
    struct BoundedPolygon {
        Polygon rings;
        double minLon, maxLon, minLat, maxLat;
    };

    std::vector<BoundedPolygon> _polygons; 
    std::string _name;                     

    void add_polygon(Polygon polygon);
};

} // namespace trace
} // namespace astrea
```


