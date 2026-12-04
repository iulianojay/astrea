

# File TraceConfig.hpp

[**File List**](files.md) **>** [**analysis**](dir_46c4498db40ce3dbd9ced60b5dc27dd1.md) **>** [**TraceConfig.hpp**](TraceConfig_8hpp.md)

[Go to the documentation of this file](TraceConfig_8hpp.md)


```C++

#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <numbers>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

#include <mp-units/systems/si.h>
#include <nlohmann/json.hpp>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <trace/platforms/ground/GeoRegion.hpp>
#include <trace/types/enums.hpp>
#include <trace/types/typedefs.hpp>

namespace astrea {
namespace trace {

struct AnalysisSettings {
    Time simTime;      
    Time resolution;   
    astro::Date epoch; 

    AnalysisSettings() = default;

    AnalysisSettings(const nlohmann::json& json)
    {
        using mp_units::non_si::day;
        using mp_units::si::unit_symbols::min;

        simTime    = json.at("sim_time_days").get<double>() * day;
        resolution = json.at("resolution_min").get<double>() * min;
        epoch      = astro::Date(json.at("epoch").get<std::string>());
    }
};

struct ConstellationSettings {
    Distance altitude;       
    Angle inclination;       
    std::size_t nSats;       
    std::size_t nPlanes;     
    Unitless phasing;        
    Angle anchorRaan;        
    Angle anchorTrueAnomaly; 

    ConstellationSettings() = default;

    ConstellationSettings(const nlohmann::json& json)
    {
        using namespace mp_units;
        using mp_units::si::unit_symbols::deg;
        using mp_units::si::unit_symbols::km;

        altitude          = json.at("altitude_km").get<double>() * km;
        inclination       = json.at("inclination_deg").get<double>() * deg;
        nSats             = json.at("n_sats").get<std::size_t>();
        nPlanes           = json.at("n_planes").get<std::size_t>();
        phasing           = json.at("phasing").get<double>() * one;
        anchorRaan        = json.at("anchor_raan_deg").get<double>() * deg;
        anchorTrueAnomaly = json.at("anchor_true_anomaly_deg").get<double>() * deg;
    }
};

struct SensorSettings {
    std::string name;      
    std::string type;      
    Angle halfConeAngle;   
    Angle halfCrossTrack;  
    Angle halfAlongTrack;  
    astro::RadiusVector<astro::frames::dynamic::ric> boresight = astro::NADIR_RIC; 

    SensorSettings() = default;

    SensorSettings(const nlohmann::json& json)
    {
        using namespace mp_units;
        using mp_units::si::unit_symbols::deg;

        name = json.at("name").get<std::string>();

        const auto& fov = json.at("fov");
        type            = fov.at("type").get<std::string>();
        if (type == "circular") { halfConeAngle = fov.at("half_cone_angle_deg").get<double>() * deg; }
        else if (type == "rectangular") {
            halfCrossTrack = fov.at("half_cross_track_deg").get<double>() * deg;
            halfAlongTrack = fov.at("half_along_track_deg").get<double>() * deg;
        }
        else {
            throw std::runtime_error("Unknown sensor field of view type: " + type);
        }

        constexpr auto unit = astrea::detail::distance_unit;
        if (json.contains("boresight")) {
            const auto& boresightArray = json.at("boresight");
            if (boresightArray.is_array() && boresightArray.size() == 3) {
                boresight = astro::RadiusVector<astro::frames::dynamic::ric>{ boresightArray[0].get<double>() * unit,
                                                                              boresightArray[1].get<double>() * unit,
                                                                              boresightArray[2].get<double>() * unit };
            }
            else {
                throw std::runtime_error("Boresight must be an array of 3 elements.");
            }
        }
        else if (json.contains("off_nadir_cross_track_deg")) {
            const double offNadir = json.at("off_nadir_cross_track_deg").get<double>() * std::numbers::pi / 180.0;
            boresight = astro::RadiusVector<astro::frames::dynamic::ric>{ -std::cos(offNadir) * unit, 0.0 * unit, std::sin(offNadir) * unit };
        }
    }
};

struct GridSettings {
    GridType type   = GridType::UNIFORM; 
    Angle spacing;                       
    Unitless weight = 0.0 * mp_units::one; 
    std::optional<LatRange> latRange;    
    std::optional<LonRange> lonRange;    
    GeoRegion region;                    

    GridSettings() = default;

    GridSettings(const nlohmann::json& json)
    {
        using namespace mp_units;
        using mp_units::si::unit_symbols::deg;

        type    = parse_type(json.at("type").get<std::string>());
        spacing = json.at("spacing_deg").get<double>() * deg;
        if (json.contains("weight")) { weight = json.at("weight").get<double>() * one; }
        if (json.contains("lat_range_deg") && json.at("lat_range_deg").is_array() && json.at("lat_range_deg").size() == 2) {
            latRange = LatRange{ json.at("lat_range_deg")[0].get<double>() * deg, json.at("lat_range_deg")[1].get<double>() * deg };
        }
        if (json.contains("lon_range_deg") && json.at("lon_range_deg").is_array() && json.at("lon_range_deg").size() == 2) {
            lonRange = LonRange{ json.at("lon_range_deg")[0].get<double>() * deg, json.at("lon_range_deg")[1].get<double>() * deg };
        }

        // Look the names up now, so a misspelt region fails when the config is read rather than mid-run
        for (const auto& name : names(json, "country")) { region |= GeoRegion::country(name); }
        for (const auto& name : names(json, "ocean")) { region |= GeoRegion::ocean(name); }

        if (region.empty() && (!latRange || !lonRange)) {
            throw std::runtime_error("A grid needs \"lat_range_deg\" and \"lon_range_deg\", or a \"country\" or \"ocean\".");
        }
    }

  private:
    static GridType parse_type(const std::string& name)
    {
        std::string upper = name;
        std::transform(upper.begin(), upper.end(), upper.begin(), [](const unsigned char c) { return std::toupper(c); });
        for (const auto& [gridType, typeName] : GRID_TYPE_STRINGS) {
            if (typeName == upper && gridType != GridType::MANUAL) { return gridType; }
        }
        throw std::runtime_error("Unknown grid type: " + name + " (use uniform, equal_area, weighted_ns or weighted_ew)");
    }

    static std::vector<std::string> names(const nlohmann::json& json, const char* key)
    {
        if (!json.contains(key)) { return {}; }
        const auto& value = json.at(key);
        if (value.is_string()) { return { value.get<std::string>() }; }
        if (value.is_array() && !value.empty() && std::all_of(value.begin(), value.end(), [](const auto& v) { return v.is_string(); })) {
            return value.get<std::vector<std::string>>();
        }
        throw std::runtime_error(std::string("Grid \"") + key + "\" must be a name or a non-empty list of names.");
    }
};

struct GroundSettings {
    GridSettings gridSettings; 

    GroundSettings() = default;

    GroundSettings(const nlohmann::json& json) { gridSettings = GridSettings(json.at("grids")[0]); }
};

struct OutputSettings {
    std::string outdir; 
    std::string dbName; 
    bool printProgress; 
    bool runPlotter;    
    bool saveResults;   

    OutputSettings() = default;

    OutputSettings(const nlohmann::json& json)
    {
        outdir        = json.at("outdir").get<std::string>();
        dbName        = json.at("db_name").get<std::string>();
        printProgress = json.at("print_progress").get<bool>();
        runPlotter    = json.at("run_plotter").get<bool>();
        saveResults   = json.at("save_results").get<bool>();
    }
};

struct TraceConfig {
    AnalysisSettings analysisSettings;
    ConstellationSettings constellationSettings;
    std::vector<SensorSettings> sensorSettings;
    GroundSettings groundSettings;
    OutputSettings outputSettings;

    TraceConfig() = default;

    TraceConfig(const nlohmann::json& json)
    {
        analysisSettings      = AnalysisSettings(json.at("analysis"));
        constellationSettings = ConstellationSettings(json.at("constellation"));
        for (const auto& sensorJson : json.at("sensors")) {
            sensorSettings.emplace_back(sensorJson);
        }
        groundSettings        = GroundSettings(json.at("grounds"));
        outputSettings        = OutputSettings(json.at("output"));
    }
};

} // namespace trace
} // namespace astrea
```


