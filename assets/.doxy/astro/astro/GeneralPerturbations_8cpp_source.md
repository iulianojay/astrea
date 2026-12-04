

# File GeneralPerturbations.cpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**orbital\_data\_formats**](dir_dce17fbadb9e43f0864b0608daddb5e0.md) **>** [**GeneralPerturbations.cpp**](GeneralPerturbations_8cpp.md)

[Go to the documentation of this file](GeneralPerturbations_8cpp.md)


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

#include <astro/state/orbital_data_formats/GeneralPerturbations.hpp>

#include <iostream>
#include <numbers>
#include <stdexcept>

#include <mp-units/systems/si.h>

#include <utilities/json_util.hpp>
#include <utilities/string_util.hpp>

namespace astrea {
namespace astro {

using utilities::extract_from_json;
using utilities::extract_optional_from_json;
using utilities::extract_optional_string_from_json;
using utilities::extract_string_from_json;

template <typename T>
std::ostream& operator<<(std::ostream& os, const std::optional<T>& opt)
{
    return opt ? os << opt.value() : os << "Unassigned";
}

GeneralPerturbations::GeneralPerturbations(const nlohmann::json& data) :
    DB_ID(-1),
    APOAPSIS(extract_optional_from_json<double>(data, "APOAPSIS")),
    ARG_OF_PERICENTER(extract_optional_from_json<long double>(data, "ARG_OF_PERICENTER")),
    BSTAR(extract_optional_from_json<long double>(data, "BSTAR")),
    CCSDS_OMM_VERS(extract_string_from_json(data, "CCSDS_OMM_VERS")),
    CENTER_NAME(extract_string_from_json(data, "CENTER_NAME")),
    CLASSIFICATION_TYPE(extract_optional_from_json<char>(data, "CLASSIFICATION_TYPE")),
    COMMENT(extract_string_from_json(data, "COMMENT")),
    COUNTRY_CODE(extract_optional_string_from_json(data, "COUNTRY_CODE")),
    CREATION_DATE(extract_optional_string_from_json(data, "CREATION_DATE")),
    DECAY_DATE(extract_optional_string_from_json(data, "DECAY_DATE")),
    ECCENTRICITY(extract_optional_from_json<long double>(data, "ECCENTRICITY")),
    ELEMENT_SET_NO(extract_optional_from_json<short>(data, "ELEMENT_SET_NO")),
    EPHEMERIS_TYPE(extract_optional_from_json<short unsigned>(data, "EPHEMERIS_TYPE")),
    EPOCH(extract_optional_string_from_json(data, "EPOCH")),
    FILE(extract_optional_from_json<long unsigned>(data, "FILE")),
    GP_ID(extract_from_json<unsigned>(data, "GP_ID")),
    INCLINATION(extract_optional_from_json<long double>(data, "INCLINATION")),
    LAUNCH_DATE(extract_optional_string_from_json(data, "LAUNCH_DATE")),
    MEAN_ANOMALY(extract_optional_from_json<double>(data, "MEAN_ANOMALY")),
    MEAN_ELEMENT_THEORY(extract_string_from_json(data, "MEAN_ELEMENT_THEORY")),
    MEAN_MOTION(extract_optional_from_json<long double>(data, "MEAN_MOTION")),
    MEAN_MOTION_DDOT(extract_optional_from_json<long double>(data, "MEAN_MOTION_DDOT")),
    MEAN_MOTION_DOT(extract_optional_from_json<long double>(data, "MEAN_MOTION_DOT")),
    NORAD_CAT_ID(extract_from_json<unsigned>(data, "NORAD_CAT_ID")),
    OBJECT_ID(extract_optional_string_from_json(data, "OBJECT_ID")),
    OBJECT_NAME(extract_optional_string_from_json(data, "OBJECT_NAME")),
    OBJECT_TYPE(extract_optional_string_from_json(data, "OBJECT_TYPE")),
    ORIGINATOR(extract_string_from_json(data, "ORIGINATOR")),
    PERIAPSIS(extract_optional_from_json<double>(data, "PERIAPSIS")),
    PERIOD(extract_optional_from_json<double>(data, "PERIOD")),
    RA_OF_ASC_NODE(extract_optional_from_json<long double>(data, "RA_OF_ASC_NODE")),
    RCS_SIZE(extract_optional_string_from_json(data, "RCS_SIZE")),
    REF_FRAME(extract_string_from_json(data, "REF_FRAME")),
    REV_AT_EPOCH(extract_optional_from_json<unsigned>(data, "REV_AT_EPOCH")),
    SEMIMAJOR_AXIS(extract_optional_from_json<double>(data, "SEMIMAJOR_AXIS")),
    SITE(extract_optional_string_from_json(data, "SITE")),
    TIME_SYSTEM(extract_string_from_json(data, "TIME_SYSTEM")),
    TLE_LINE0(extract_optional_string_from_json(data, "TLE_LINE0")),
    TLE_LINE1(extract_optional_string_from_json(data, "TLE_LINE1")),
    TLE_LINE2(extract_optional_string_from_json(data, "TLE_LINE2"))
{
}

MeanMotionKeplerian<frames::earth::teme, MeanElementTheory::SGP4> GeneralPerturbations::get_mean_elements() const
{
    using astrea::units::unit_symbols::rev;
    using mp_units::non_si::day;
    using mp_units::si::unit_symbols::deg;

    if (MEAN_ELEMENT_THEORY != "SGP4") {
        throw std::invalid_argument("GP mean elements are only available for the SGP4 mean element theory, not '" + MEAN_ELEMENT_THEORY + "'.");
    }
    if (!MEAN_MOTION || !ECCENTRICITY || !INCLINATION || !RA_OF_ASC_NODE || !ARG_OF_PERICENTER || !MEAN_ANOMALY) {
        throw std::invalid_argument("GP data is missing mean elements.");
    }

    // The GP data publishes the mean motion in revolutions per day
    const AngularVelocity meanMotion = static_cast<double>(*MEAN_MOTION) * rev / day;

    return { meanMotion,
             static_cast<double>(*ECCENTRICITY) * mp_units::one,
             static_cast<double>(*INCLINATION) * deg,
             static_cast<double>(*RA_OF_ASC_NODE) * deg,
             static_cast<double>(*ARG_OF_PERICENTER) * deg,
             *MEAN_ANOMALY * deg };
}

std::ostream& operator<<(std::ostream& os, const GeneralPerturbations& gp)
{
    os << "DB_ID: " << gp.DB_ID << std::endl;
    os << "APOAPSIS: " << gp.APOAPSIS << std::endl;
    os << "ARG_OF_PERICENTER: " << gp.ARG_OF_PERICENTER << std::endl;
    os << "BSTAR: " << gp.BSTAR << std::endl;
    os << "CCSDS_OMM_VERS: " << gp.CCSDS_OMM_VERS << std::endl;
    os << "CENTER_NAME: " << gp.CENTER_NAME << std::endl;
    os << "CLASSIFICATION_TYPE: " << gp.CLASSIFICATION_TYPE << std::endl;
    os << "COMMENT: " << gp.COMMENT << std::endl;
    os << "COUNTRY_CODE: " << gp.COUNTRY_CODE << std::endl;
    os << "CREATION_DATE: " << gp.CREATION_DATE << std::endl;
    os << "DECAY_DATE: " << gp.DECAY_DATE << std::endl;
    os << "ECCENTRICITY: " << gp.ECCENTRICITY << std::endl;
    os << "ELEMENT_SET_NO: " << gp.ELEMENT_SET_NO << std::endl;
    os << "EPHEMERIS_TYPE: " << gp.EPHEMERIS_TYPE << std::endl;
    os << "EPOCH: " << gp.EPOCH << std::endl;
    os << "FILE: " << gp.FILE << std::endl;
    os << "GP_ID: " << gp.GP_ID << std::endl;
    os << "INCLINATION: " << gp.INCLINATION << std::endl;
    os << "LAUNCH_DATE: " << gp.LAUNCH_DATE << std::endl;
    os << "MEAN_ANOMALY: " << gp.MEAN_ANOMALY << std::endl;
    os << "MEAN_ELEMENT_THEORY: " << gp.MEAN_ELEMENT_THEORY << std::endl;
    os << "MEAN_MOTION: " << gp.MEAN_MOTION << std::endl;
    os << "MEAN_MOTION_DDOT: " << gp.MEAN_MOTION_DDOT << std::endl;
    os << "MEAN_MOTION_DOT: " << gp.MEAN_MOTION_DOT << std::endl;
    os << "NORAD_CAT_ID: " << gp.NORAD_CAT_ID << std::endl;
    os << "OBJECT_ID: " << gp.OBJECT_ID << std::endl;
    os << "OBJECT_NAME: " << gp.OBJECT_NAME << std::endl;
    os << "OBJECT_TYPE: " << gp.OBJECT_TYPE << std::endl;
    os << "ORIGINATOR: " << gp.ORIGINATOR << std::endl;
    os << "PERIAPSIS: " << gp.PERIAPSIS << std::endl;
    os << "PERIOD: " << gp.PERIOD << std::endl;
    os << "RA_OF_ASC_NODE: " << gp.RA_OF_ASC_NODE << std::endl;
    os << "RCS_SIZE: " << gp.RCS_SIZE << std::endl;
    os << "REF_FRAME: " << gp.REF_FRAME << std::endl;
    os << "REV_AT_EPOCH: " << gp.REV_AT_EPOCH << std::endl;
    os << "SEMIMAJOR_AXIS: " << gp.SEMIMAJOR_AXIS << std::endl;
    os << "SITE: " << gp.SITE << std::endl;
    os << "TIME_SYSTEM: " << gp.TIME_SYSTEM << std::endl;
    os << "TLE_LINE0: " << gp.TLE_LINE0 << std::endl;
    os << "TLE_LINE1: " << gp.TLE_LINE1 << std::endl;
    os << "TLE_LINE2: " << gp.TLE_LINE2 << std::endl;

    return os;
}


} // namespace astro
} // namespace astrea
```


