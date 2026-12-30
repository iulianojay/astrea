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

// Sims-Flanagan optimization example: a LEO-to-GEO transfer posed as a pagmo problem, seeded with a ballistic guess,
// and plotted before and after optimization.

#include <filesystem>

#include <pagmo/algorithm.hpp>
#include <pagmo/algorithms/nsga2.hpp>
#include <pagmo/problem.hpp>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/hermes.macros.hpp>
#include <hermes/parameterized-direct/sims-flanagan/SimsFlanaganProblem.hpp>
#include <hermes/parameterized-direct/sims-flanagan/model.hpp>
#include <hermes/parameterized-direct/sims-flanagan/settings.hpp>
#include <hermes/parameterized-direct/sims-flanagan/transforms.hpp>
#include <hermes/trajectory/plotting.hpp>

using namespace astrea;
using namespace astro;
using namespace hermes::sims_flanagan;
using hermes::DoubleVector;

using namespace mp_units;
using mp_units::non_si::day;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::s;

namespace {

/**
 * @brief Build a circular, equatorial orbit state at zero true anomaly
 *
 * @param radius The orbit radius
 * @param mu The gravitational parameter of the central body
 * @return Cartesian<frames::primary> The state on the +x axis moving in +y at circular speed
 */
Cartesian<frames::primary> build_circular_equatorial_orbit(const Distance& radius, const GravParam& mu)
{
    return { radius, 0.0 * km, 0.0 * km, 0.0 * km / s, sqrt(mu / radius), 0.0 * km / s };
}

} // namespace

/**
 * @brief Run the Sims-Flanagan optimization example
 *
 * @return int 0 on success
 */
int main()
{
    // ---------------------------------------------------------------------------------------------------------------
    // Dynamics: J2 mean-element dynamics and a default spacecraft
    // ---------------------------------------------------------------------------------------------------------------
    astro::Integrator integrator;
    astro::J2MeanVop eoms;
    integrator.set_equations_of_motion(eoms);
    integrator.set_abs_tol(1e-10);
    integrator.set_rel_tol(1e-10);

    astro::Spacecraft sat;
    astro::Vehicle vehicle{ sat };

    // ---------------------------------------------------------------------------------------------------------------
    // Problem: 7000 km circular equatorial orbit to GEO within one day, 3 segments x 5 subsegments
    // ---------------------------------------------------------------------------------------------------------------
    astro::Date epoch               = J2000;
    Time initialPropTime            = days(1);
    const auto mu                   = astro::get_mu<astro::planets::Earth>();
    const astro::State initialState = { build_circular_equatorial_orbit(7000.0 * km, mu), epoch };
    const astro::State targetState  = { build_circular_equatorial_orbit(42164.0 * km, mu), epoch + initialPropTime };
    const DeltaV initialBurn        = initialState.get_velocity().direction() * (2.25 * km / s);
    SimsFlanaganSettings settings{ .epoch                  = epoch,
                                   .nSegments              = 3,
                                   .nSubsegmentsPerSegment = 5,
                                   .maxFlightTime          = initialPropTime,
                                   .minPosition            = -1000.0 * km,
                                   .maxPosition            = 1000.0 * km,
                                   .minVelocity            = -10.0 * km / s,
                                   .maxVelocity            = 10.0 * km / s,
                                   .maxDeltaV              = 1.0 * km / s,
                                   .integrator             = integrator,
                                   .vehicle                = vehicle,
                                   .initialCartesian       = build_circular_equatorial_orbit(7000.0 * km, mu),
                                   .targetCartesian        = build_circular_equatorial_orbit(42164.0 * km, mu) };
    SimsFlanaganProblem problem(settings);

    // ---------------------------------------------------------------------------------------------------------------
    // Optimizer: NSGA-II, seeded with a ballistic trajectory after a single prograde departure burn
    // ---------------------------------------------------------------------------------------------------------------
    pagmo::problem pagmoProblem{ problem };
    pagmo::algorithm algo{ pagmo::nsga2() };

    // Use ballistic case as first guess
    const unsigned popSize = 1;
    std::cout << "Building initial population (" << popSize << " individuals)..." << std::endl;
    pagmo::population pop{ pagmoProblem, popSize };
    std::cout << "Generating ballistic trajectory for initial guess..." << std::endl;
    Trajectory ballisticTrajectory =
        Trajectory::ballistic(integrator, vehicle, { initialState }, initialPropTime, settings.nSegments, settings.nSubsegmentsPerSegment, initialBurn);
    const DoubleVector guess = problem.encode_trajectory(ballisticTrajectory);
    pop.set_x(0, guess);

    // Evolve the population (the evolution loop is disabled, so the guess is reported as-is)
    std::cout << "Evolving population..." << std::endl;
    const std::size_t nEvolutions = 10;
    // for (std::size_t ii = 0; ii < nEvolutions; ++ii) {
    //     std::cout << "\tEvolution " << ii + 1 << " of " << nEvolutions << std::flush << "\r";
    //     pop = algo.evolve(pop);
    // }
    // std::cout << std::endl;

    // ---------------------------------------------------------------------------------------------------------------
    // Results: report every individual and pick the lowest delta-v one
    // ---------------------------------------------------------------------------------------------------------------
    const auto& f      = pop.get_f();
    const auto& x      = pop.get_x();
    std::size_t idx    = 0;
    Velocity minDeltaV = std::numeric_limits<Velocity>::infinity();
    for (std::size_t ii = 0; ii < x.size(); ++ii) {
        std::cout << "Solution " << ii + 1 << ": " << std::endl;
        std::cout << "\tContinuity Position Violation = " << f[ii][0] * km << std::endl;
        std::cout << "\tContinuity Velocity Violation = " << f[ii][1] * km / s << std::endl;
        std::cout << "\tTotal Delta-V = " << f[ii][2] * km / s << std::endl;
        std::cout << "\tTotal Time of Flight = " << f[ii][3] * day << std::endl;
        if (f[ii][2] * km / s < minDeltaV) {
            minDeltaV = f[ii][2] * km / s;
            idx       = ii;
        }
    }
    Trajectory trajectory = problem.decode_decision_vector(x[idx]);

    // Grey references: one day of the departure and target orbits, sampled every minute for smooth plots
    integrator.switch_fixed_timestep(true, 1.0 * mp_units::si::minute);
    const auto initialOrbitHistory = integrator.propagate(initialState, initialPropTime, vehicle);
    const auto finalOrbitHistory   = integrator.propagate(targetState, initialPropTime, vehicle);

    // ---------------------------------------------------------------------------------------------------------------
    // Plots: the ballistic guess and the optimized trajectory
    // ---------------------------------------------------------------------------------------------------------------
    std::filesystem::path outputDir = std::string(_HERMES_ROOT_) + "/results/sims-flanagan-test";
    std::filesystem::create_directories(outputDir);
    std::filesystem::path guessPath    = outputDir / "guess.png";
    std::filesystem::path solutionPath = outputDir / "result.png";

    std::cout << "Plotting results to " << guessPath << " and " << solutionPath << std::endl;
    const std::vector<astro::StateHistory> references = { initialOrbitHistory, finalOrbitHistory };
    trajectory.propagate(integrator, vehicle);
    hermes::plotting::plot_trajectory(
        convert_to_trajectory(ballisticTrajectory), integrator, sat, guessPath, { .title = "Ballistic Guess", .references = references }
    );
    hermes::plotting::plot_trajectory(
        convert_to_trajectory(trajectory), integrator, sat, solutionPath, { .title = "Optimized Trajectory", .references = references }
    );

    return 0;
}