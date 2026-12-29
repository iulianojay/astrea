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

// Plotting example: a multi-segment, many-subsegment Sims-Flanagan trajectory with a burn at every node,
// mixed segment directions, and a second copy with perturbed segment seeds to show junction mismatches.

#include <cmath>
#include <filesystem>
#include <iostream>
#include <numbers>
#include <vector>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/hermes.hpp>
#include <hermes/trajectory/plotting.hpp>

using namespace astrea;
using namespace astro;
using namespace hermes::sims_flanagan;

using mp_units::si::unit_symbols::h;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::min;
using mp_units::si::unit_symbols::s;

namespace {

constexpr std::size_t N_SEGMENTS                              = 4;
constexpr std::size_t N_SUBSEGMENTS                           = 12;
const std::vector<bool> SEGMENT_DIRECTIONS                    = { true, true, false, false };
const std::vector<RadiusVector<frames::primary>> SEED_OFFSETS = {
    { 0.0 * km, 0.0 * km, 0.0 * km },
    { 250.0 * km, -150.0 * km, 100.0 * km },
    { -200.0 * km, 200.0 * km, -150.0 * km },
    { 150.0 * km, 250.0 * km, 200.0 * km },
};

Cartesian<frames::primary> build_inclined_circular_orbit(const Distance& radius, double inclination)
{
    const GravParam mu   = get_mu<frames::primary.origin>();
    const Velocity speed = mp_units::sqrt(mu / radius);
    return { radius, 0.0 * km, 0.0 * km, 0.0 * km / s, speed * std::cos(inclination), speed * std::sin(inclination) };
}

TrajectorySettings
    build_settings(const std::vector<hermes::sims_flanagan::State>& nodeStatesIn, const std::vector<DeltaV>& nodeBurns, const Time& segmentDuration, bool perturbSeeds)
{
    TrajectorySettings settings{ .segmentSettings = {}, .initialBurn = nodeBurns.front(), .finalBurn = nodeBurns.back(), .segBurns = {} };
    for (std::size_t ii = 0; ii < N_SEGMENTS; ++ii) {
        const std::size_t first = ii * N_SUBSEGMENTS;
        const std::size_t last  = first + N_SUBSEGMENTS;

        // Forward segments are seeded before the burn at their first node, backward ones after the burn at their last
        hermes::sims_flanagan::State seed = SEGMENT_DIRECTIONS[ii] ? nodeStatesIn[first] : nodeStatesIn[last] + nodeBurns[last];
        if (perturbSeeds) {
            seed = hermes::sims_flanagan::State(astro::State{ seed.get_cartesian() + SEED_OFFSETS[ii], seed.get_state().get_epoch() });
        }

        settings.segmentSettings.push_back(
            SegmentSettings{
                .nSubsegments = N_SUBSEGMENTS,
                .isForward    = SEGMENT_DIRECTIONS[ii],
                .duration     = segmentDuration,
                .subsegBurns  = std::vector<DeltaV>(nodeBurns.begin() + first + 1, nodeBurns.begin() + last),
                .seedState    = seed,
            }
        );
        if (ii + 1 < N_SEGMENTS) { settings.segBurns.push_back(nodeBurns[last]); }
    }
    return settings;
}

void print_continuity_report(const std::string& name, const Trajectory& trajectory)
{
    const auto continuity = compute_continuity_violations(trajectory);
    std::cout << name << ":\n"
              << "\tJunction position mismatch = " << continuity.positionViolation << "\n"
              << "\tJunction velocity mismatch = " << continuity.velocityViolation << "\n"
              << "\tTotal delta-v              = " << compute_total_delta_v(trajectory).totalDeltaV << "\n";
}

} // namespace

int main()
{
    TwoBody eom;
    Integrator integrator;
    integrator.set_equations_of_motion(eom);
    integrator.set_abs_tol(1.0e-10);
    integrator.set_rel_tol(1.0e-10);
    Spacecraft spacecraft;
    Vehicle vehicle{ spacecraft };

    const Time totalTime       = 4.0 * h;
    const Time segmentDuration = totalTime / N_SEGMENTS;
    const Time nodeSpacing     = segmentDuration / N_SUBSEGMENTS;
    const Velocity burnSize    = 0.03 * km / s;

    // Chain node to node with a burn at every node, so the reference trajectory is continuous by construction. Burns
    // are half prograde, half radially outward, so they raise the orbit while standing clear of the track in the plots.
    const std::size_t nNodes = N_SEGMENTS * N_SUBSEGMENTS + 1;
    std::vector<hermes::sims_flanagan::State> nodeStatesIn;
    std::vector<DeltaV> nodeBurns;
    hermes::sims_flanagan::State current(astro::State{ build_inclined_circular_orbit(7000.0 * km, 0.5), J2000 });
    for (std::size_t jj = 0; jj < nNodes; ++jj) {
        nodeStatesIn.push_back(current);
        const auto cartesian = current.get_cartesian();
        const auto burnDirection = (cartesian.get_velocity().direction() + cartesian.get_position().direction()).direction();
        nodeBurns.emplace_back(VelocityVector<frames::primary>(burnDirection * burnSize));
        if (jj + 1 < nNodes) {
            current = integrator.propagate_no_storage((current + nodeBurns.back()).get_state(), nodeSpacing, vehicle);
        }
    }

    // Grey references: the departure orbit and the osculating orbit after the arrival burn
    const Time referenceTime                   = 2.0 * h;
    const std::vector<StateHistory> references = {
        integrator.propagate(nodeStatesIn.front().get_state(), referenceTime, vehicle),
        integrator.propagate((nodeStatesIn.back() + nodeBurns.back()).get_state(), referenceTime, vehicle),
    };

    const std::filesystem::path outputDir = std::filesystem::path(_HERMES_ROOT_) / "results" / "sims-flanagan-plot-example";
    std::filesystem::create_directories(outputDir);

    Trajectory continuous(build_settings(nodeStatesIn, nodeBurns, segmentDuration, false));
    continuous.propagate(integrator, vehicle);
    hermes::plotting::plot_trajectory(
        convert_to_trajectory(continuous),
        integrator,
        spacecraft,
        outputDir / "continuous.png",
        { .title = "4 segments x 12 subsegments (fwd, fwd, bwd, bwd) - continuous", .references = references, .maxArrowFraction = 0.05 }
    );
    print_continuity_report("Continuous", continuous);

    Trajectory perturbed(build_settings(nodeStatesIn, nodeBurns, segmentDuration, true));
    perturbed.propagate(integrator, vehicle);
    hermes::plotting::plot_trajectory(
        convert_to_trajectory(perturbed),
        integrator,
        spacecraft,
        outputDir / "perturbed-seeds.png",
        { .title = "4 segments x 12 subsegments (fwd, fwd, bwd, bwd) - perturbed seeds", .references = references, .maxArrowFraction = 0.05 }
    );
    print_continuity_report("Perturbed seeds", perturbed);

    // The impulsive planner writes the same shared format, so the same plotter draws it
    const auto leo = build_inclined_circular_orbit(6678.0 * km, 28.5 * std::numbers::pi / 180.0);
    const Keplerian<frames::primary> geo{ 42164.0 * km,
                                          0.0 * mp_units::one,
                                          0.0 * mp_units::si::unit_symbols::deg,
                                          0.0 * mp_units::si::unit_symbols::deg,
                                          0.0 * mp_units::si::unit_symbols::deg,
                                          0.0 * mp_units::si::unit_symbols::deg };
    const auto transfer =
        hermes::impulsive::plan_transfer(astro::State{ leo, J2000 }, geo, 1.0e3 * km / s, { .finalCoast = 12.0 * h });
    const hermes::Trajectory impulsive = transfer.convert_to_trajectory();
    hermes::plotting::plot_trajectory(
        impulsive,
        integrator,
        spacecraft,
        outputDir / "impulsive-leo-to-geo.png",
        { .title = transfer.get_name(), .references = { integrator.propagate(astro::State{ leo, J2000 }, 2.0 * h, vehicle) } }
    );
    std::cout << "Impulsive LEO to GEO: " << transfer.get_name() << ", total delta-v = " << impulsive.get_total_delta_v() << "\n";

    // The same transfer with every burn limited to 0.6 km/s: oversized burns repeat on successive revolutions
    const auto limitedTransfer =
        hermes::impulsive::plan_transfer(astro::State{ leo, J2000 }, geo, 0.6 * km / s, { .finalCoast = 12.0 * h });
    hermes::plotting::plot_trajectory(
        limitedTransfer.convert_to_trajectory(),
        integrator,
        spacecraft,
        outputDir / "impulsive-leo-to-geo-limited.png",
        { .title      = "LEO to GEO, burns limited to 0.6 km/s",
          .references = { integrator.propagate(astro::State{ leo, J2000 }, 2.0 * h, vehicle) } }
    );
    std::cout << "Limited LEO to GEO: " << limitedTransfer.get_burns().size()
              << " burns, total delta-v = " << limitedTransfer.get_total_delta_v()
              << ", duration = " << limitedTransfer.get_duration().in(h) << "\n";

    std::cout << "Plots written to " << outputDir << std::endl;
    return 0;
}
