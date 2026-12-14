/**
 * @file TraceConfig.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Header file for trace configuration in the astrea trace library.
 * @date 2025-08-03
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
    Time simTime;      //!< Total simulation time
    Time resolution;   //!< Time resolution of the simulation
    astro::Date epoch; //!< Epoch of the simulation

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
    Distance altitude;       //!< Altitude of the constellation
    Angle inclination;       //!< Inclination of the constellation
    std::size_t nSats;       //!< Total number of satellites (Walker T), a multiple of nPlanes
    std::size_t nPlanes;     //!< Number of planes in the constellation
    Unitless phasing;        //!< Phasing parameter for walkers
    Angle anchorRaan;        //!< Right ascension of the ascending node for the anchor satellite
    Angle anchorTrueAnomaly; //!< True anomaly of the anchor satellite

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
    std::string name;      //!< Name of the sensor
    std::string type;      //!< Type of field of view ("circular" or "rectangular")
    Angle halfConeAngle;   //!< Half-angle of a circular field of view
    Angle halfCrossTrack;  //!< Cross-track half-angle of a rectangular field of view
    Angle halfAlongTrack;  //!< Along-track half-angle of a rectangular field of view
    astro::RadiusVector<astro::frames::dynamic::ric> boresight = astro::NADIR_RIC; //!< Boresight direction of the sensor in RIC

    SensorSettings() = default;

    /**
     * The boresight is either "boresight": [r, i, c] in RIC, or "off_nadir_cross_track_deg": the angle from nadir
     * toward +cross-track (negative toward -cross-track). It defaults to nadir.
     */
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
    GridType type   = GridType::UNIFORM; //!< Grid generation algorithm
    Angle spacing;                       //!< Spacing of the grid points
    Unitless weight = 0.0 * mp_units::one; //!< Weighting factor for weighted grid types
    std::optional<LatRange> latRange;    //!< Latitude range of the grid; optional when a region is given
    std::optional<LonRange> lonRange;    //!< Longitude range of the grid; optional when a region is given
    GeoRegion region;                    //!< Countries and oceans to cover; empty for a rectangular grid

    GridSettings() = default;

    /**
     * A grid is either a latitude/longitude box ("lat_range_deg" and "lon_range_deg"), or a region given by "country"
     * and/or "ocean", each a name or a list of names, e.g. "country": ["Brazil", "Argentina"]. With a region, the
     * ranges are optional and limit the grid to part of it. "type" is any grid type ("uniform", "equal_area",
     * "weighted_ns", "weighted_ew"); "weight" applies to the weighted types.
     */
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
    GridSettings gridSettings; //!< Settings for the ground grid

    GroundSettings() = default;

    GroundSettings(const nlohmann::json& json) { gridSettings = GridSettings(json.at("grids")[0]); }
};

struct OutputSettings {
    std::string outdir; //!< Output directory for results
    std::string dbName; //!< Name of the output database
    bool printProgress; //!< Flag to print progress during analysis
    bool runPlotter;    //!< Flag to run the plotter after analysis
    bool saveResults;   //!< Flag to save results to the database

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

/**
 * @brief Configuration for a trace analysis run.
 *
 * All parameters have sensible defaults that replicate the original hard-coded behaviour.
 * The struct can be constructed from a JSON object whose keys follow snake_case field names
 * (see the explicit constructor below).  Any key absent from the JSON retains its default.
 */
struct TraceConfig {
    AnalysisSettings analysisSettings;
    ConstellationSettings constellationSettings;
    std::vector<SensorSettings> sensorSettings;
    GroundSettings groundSettings;
    OutputSettings outputSettings;

    TraceConfig() = default;

    /**
     * @brief Construct a TraceConfig from a JSON object.
     */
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
