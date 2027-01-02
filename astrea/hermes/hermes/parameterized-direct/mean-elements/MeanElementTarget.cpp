/*
 * The GNU Lesser General Public License (LGPL)
 *
 * Copyright (c) 2026 Jay Iuliano
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 */

#include <hermes/parameterized-direct/mean-elements/MeanElementTarget.hpp>

#include <format>

#include <mp-units/math.h>
#include <mp-units/systems/si/math.h>

namespace astrea {
namespace hermes {
namespace mean_elements {

using mp_units::one;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::m;

void MeanElementTarget::set_eccentricity(const Unitless& eccentricity, const Angle& argumentOfPerigee, const Angle& rightAscension)
{
    h = eccentricity * mp_units::si::sin(argumentOfPerigee + rightAscension);
    k = eccentricity * mp_units::si::cos(argumentOfPerigee + rightAscension);
}

Angle compute_inclination(const astro::AveragedElements& elements)
{
    return 2.0 * mp_units::si::atan(mp_units::sqrt(elements.get_p() * elements.get_p() + elements.get_q() * elements.get_q()));
}

Angle compute_right_ascension(const astro::AveragedElements& elements)
{
    return astro::wrap_angle(mp_units::si::atan2(elements.get_p(), elements.get_q()));
}

std::size_t count_goals(const MeanElementTarget& target)
{
    return static_cast<std::size_t>(target.semimajorAxis.has_value()) + static_cast<std::size_t>(target.h.has_value()) +
           static_cast<std::size_t>(target.k.has_value()) + static_cast<std::size_t>(target.inclination.has_value()) +
           static_cast<std::size_t>(target.rightAscension.has_value()) +
           static_cast<std::size_t>(target.meanLongitude.has_value());
}

std::vector<Unitless> compute_goal_residuals(const MeanElementTarget& target, const astro::AveragedElements& elements)
{
    std::vector<Unitless> residuals;
    residuals.reserve(count_goals(target));
    if (target.semimajorAxis) {
        residuals.push_back((elements.get_semimajor() - *target.semimajorAxis) / target.semimajorAxisTolerance);
    }
    if (target.h) { residuals.push_back((elements.get_h() - *target.h) / target.eccentricityTolerance); }
    if (target.k) { residuals.push_back((elements.get_k() - *target.k) / target.eccentricityTolerance); }
    if (target.inclination) {
        residuals.push_back((compute_inclination(elements) - *target.inclination) / target.inclinationTolerance);
    }
    if (target.rightAscension) {
        residuals.push_back(astro::wrap_to_pm_pi(compute_right_ascension(elements) - *target.rightAscension) / target.rightAscensionTolerance);
    }
    if (target.meanLongitude) {
        residuals.push_back(astro::wrap_to_pm_pi(elements.get_mean_longitude() - *target.meanLongitude) / target.meanLongitudeTolerance);
    }
    return residuals;
}

std::string describe_goal_errors(const MeanElementTarget& target, const astro::AveragedElements& elements)
{
    std::string description;
    const auto append = [&description](const std::string& item) {
        description += description.empty() ? item : ", " + item;
    };
    if (target.semimajorAxis) {
        append(std::format("a {:.2f} m", (elements.get_semimajor() - *target.semimajorAxis).numerical_value_in(m)));
    }
    if (target.h) { append(std::format("h {:.3e}", (elements.get_h() - *target.h).numerical_value_in(one))); }
    if (target.k) { append(std::format("k {:.3e}", (elements.get_k() - *target.k).numerical_value_in(one))); }
    if (target.inclination) {
        append(std::format("i {:.5f} deg", (compute_inclination(elements) - *target.inclination).numerical_value_in(deg)));
    }
    if (target.rightAscension) {
        append(
            std::format(
                "RAAN {:.5f} deg", astro::wrap_to_pm_pi(compute_right_ascension(elements) - *target.rightAscension).numerical_value_in(deg)
            )
        );
    }
    if (target.meanLongitude) {
        append(
            std::format("lambda {:.5f} deg", astro::wrap_to_pm_pi(elements.get_mean_longitude() - *target.meanLongitude).numerical_value_in(deg))
        );
    }
    return description;
}

} // namespace mean_elements
} // namespace hermes
} // namespace astrea
