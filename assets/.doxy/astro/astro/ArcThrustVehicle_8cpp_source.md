

# File ArcThrustVehicle.cpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**platforms**](dir_2552b27872b33d254ad75ac21654b66a.md) **>** [**vehicles**](dir_6209fec1d31cfd277683fcd634983a45.md) **>** [**ArcThrustVehicle.cpp**](ArcThrustVehicle_8cpp.md)

[Go to the documentation of this file](ArcThrustVehicle_8cpp.md)


```C++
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

#include <astro/platforms/vehicles/ArcThrustVehicle.hpp>

#include <numbers>
#include <stdexcept>

#include <mp-units/math.h>
#include <mp-units/systems/si/math.h>

#include <astro/frames/definitions.hpp>
#include <astro/propagation/force_models/Perturbation.hpp>
#include <astro/state/State.hpp>
#include <astro/state/orbital_elements/Cartesian.hpp>
#include <astro/utilities/conversions.hpp>

namespace astrea {
namespace astro {

using mp_units::one;
using mp_units::si::unit_symbols::rad;

namespace {

struct OrbitPosition {
    Angle argumentOfLatitude; 
    Angle trueAnomaly;        
};

OrbitPosition locate_on_orbit(const Cartesian<frames::primary>& cartesian)
{
    using PrimaryUnitVector = CartesianVector<Unitless, frames::primary>;

    const RadiusVector<frames::primary> position   = cartesian.get_position();
    const VelocityVector<frames::primary> velocity = cartesian.get_velocity();
    const auto angularMomentum                     = position.cross(velocity);
    const auto momentumNorm                        = angularMomentum.norm();
    const PrimaryUnitVector normal{ angularMomentum.get_x() / momentumNorm,
                                    angularMomentum.get_y() / momentumNorm,
                                    angularMomentum.get_z() / momentumNorm };

    // Ascending node direction z x h; equatorial orbits measure from the x axis instead
    const Unitless nodeX            = -normal.get_y();
    const Unitless nodeY            = normal.get_x();
    const Unitless nodeNorm         = mp_units::sqrt(nodeX * nodeX + nodeY * nodeY);
    const PrimaryUnitVector node    = nodeNorm > 1.0e-12 * one ?
                                          PrimaryUnitVector{ nodeX / nodeNorm, nodeY / nodeNorm, 0.0 * one } :
                                          PrimaryUnitVector{ 1.0 * one, 0.0 * one, 0.0 * one };
    const PrimaryUnitVector inPlane = normal.cross(node);
    const Angle argumentOfLatitude  = mp_units::si::atan2(position.dot(inPlane), position.dot(node));

    // True anomaly from the eccentricity vector (zero when it vanishes)
    const GravParam mu    = get_mu<frames::primary.origin>();
    const auto vCrossH    = velocity.cross(angularMomentum);
    const Distance radius = position.norm();
    const PrimaryUnitVector eccentricity{ vCrossH.get_x() / mu - position.get_x() / radius,
                                          vCrossH.get_y() / mu - position.get_y() / radius,
                                          vCrossH.get_z() / mu - position.get_z() / radius };
    const Angle trueAnomaly =
        eccentricity.norm() > 1.0e-12 * one ?
            mp_units::si::atan2(normal.dot(eccentricity.cross(position)) / radius, eccentricity.dot(position) / radius) :
            Angle::zero();

    return { .argumentOfLatitude = argumentOfLatitude, .trueAnomaly = trueAnomaly };
}

Angle compute_offset_from_centre(const ArcCentre centre, const OrbitPosition& position)
{
    switch (centre) {
        case ArcCentre::ASCENDING_NODE: return wrap_to_pm_pi(position.argumentOfLatitude);
        case ArcCentre::NORTH_ANTINODE:
            return wrap_to_pm_pi(position.argumentOfLatitude - 0.5 * std::numbers::pi * rad);
        case ArcCentre::DESCENDING_NODE: return wrap_to_pm_pi(position.argumentOfLatitude - std::numbers::pi * rad);
        case ArcCentre::SOUTH_ANTINODE:
            return wrap_to_pm_pi(position.argumentOfLatitude - 1.5 * std::numbers::pi * rad);
        case ArcCentre::PERIGEE: return wrap_to_pm_pi(position.trueAnomaly);
        case ArcCentre::APOGEE: return wrap_to_pm_pi(position.trueAnomaly - std::numbers::pi * rad);
        default: throw std::invalid_argument("Unknown thrust arc centre.");
    }
}

} // namespace

ArcThrustVehicle::ArcThrustVehicle(const Spacecraft& spacecraft, std::vector<ThrustArc> arcs) :
    Spacecraft(spacecraft),
    _arcs(std::move(arcs))
{
    for (const ThrustArc& arc : _arcs) {
        if (arc.halfWidth < Angle::zero() || arc.acceleration < Acceleration::zero()) {
            throw std::invalid_argument("Thrust arcs need a nonnegative half-width and acceleration.");
        }
    }
}

Perturbation ArcThrustVehicle::get_control_authority(const State& state) const
{
    Perturbation control = Spacecraft::get_control_authority(state);
    if (_arcs.empty()) { return control; }

    const Cartesian<frames::primary> cartesian = state.in_element_set<Cartesian<frames::primary>>();
    const OrbitPosition position               = locate_on_orbit(cartesian);
    const auto ricFrame = frames::dynamic::ric.instantaneous(cartesian.get_position(), cartesian.get_velocity());

    for (const ThrustArc& arc : _arcs) {
        if (mp_units::abs(compute_offset_from_centre(arc.centre, position)) > arc.halfWidth) { continue; }
        const ForceVector<frames::dynamic::ric> thrust = arc.direction * (arc.acceleration * get_mass(state));
        control.force += ricFrame.rotate_out_of_this_frame(thrust, state.get_epoch());
    }
    return control;
}

} // namespace astro
} // namespace astrea
```


