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

// Solver examples: one departure orbit and two targets flown by every solver, all written to the shared trajectory
// format and drawn by the same plotter.
//
//   1. Impulsive planner     - rule-based Hohmann/plane-change burns, unlimited and with a per-burn limit
//   2. Q-Law (classical)     - low-thrust spiral to the circular target
//   3. Q-Law (equinoctial)   - low-thrust transfer to an eccentric target, coasting where thrust is ineffective
//   4. Sims-Flanagan         - the impulsive and Q-Law solutions re-expressed as segments of impulses and coasts
//   5. Edelbaum              - analytic yaw schedule to the circular target, flown with the same thrust as Q-Law
//   6. Thrust arcs           - rule-based arcs around the apses and nodes to the eccentric target, same thrust again

#include <filesystem>
#include <iomanip>
#include <iostream>
#include <numbers>
#include <string>
#include <vector>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/hermes.hpp>
#include <hermes/trajectory/plotting.hpp>
#include <hermes/trajectory/propagation.hpp>

using namespace astrea;
using namespace astro;

using mp_units::one;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::h;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::m;
using mp_units::si::unit_symbols::s;

namespace {

using Elements = Keplerian<frames::primary>;

/**
 * @brief One solver's solution, labelled for the plots and summary table
 */
struct ExampleResult {
    std::string name;              //!< Label used as the plot title and summary row
    hermes::Trajectory trajectory; //!< The solution in the shared trajectory format
};

/**
 * @brief Propagate a state for one period of its osculating orbit
 *
 * @param state The state to propagate
 * @param integrator The integrator to propagate with
 * @param vehicle The vehicle to propagate
 * @return StateHistory The state history over one orbit
 */
StateHistory propagate_one_orbit(const State& state, Integrator& integrator, const Vehicle& vehicle)
{
    const GravParam mu       = get_mu<frames::primary.origin>();
    const Distance semimajor = Elements(state.in_element_set<Cartesian<frames::primary>>(), mu).get_semimajor();
    const Time period        = 2.0 * std::numbers::pi * mp_units::sqrt(semimajor * semimajor * semimajor / mu);
    return integrator.propagate(state, period, vehicle);
}

/**
 * @brief Propagate a target orbit, starting at its true anomaly at J2000, for one period
 *
 * @param target The target orbit
 * @param integrator The integrator to propagate with
 * @param vehicle The vehicle to propagate
 * @return StateHistory The state history over one orbit, used as a plot reference
 */
StateHistory propagate_target_orbit(const Elements& target, Integrator& integrator, const Vehicle& vehicle)
{
    return propagate_one_orbit(State{ Cartesian<frames::primary>(target, get_mu<frames::primary.origin>()), J2000 }, integrator, vehicle);
}

/**
 * @brief Re-express a solution as Sims-Flanagan segments, fly them, and return the result in the shared format
 *
 * @param source The solution to re-express
 * @param nSegments The number of segments
 * @param nSubsegments The number of subsegments per segment
 * @param directions Forward (true) / backward (false) per segment
 * @param integrator The integrator used to resample the source and fly the segments
 * @param spacecraft The spacecraft used to resample the source
 * @param vehicle The vehicle used to fly the segments
 * @param description A description stored in the result's metadata
 * @return hermes::Trajectory The propagated Sims-Flanagan version, in the shared format
 * @throws std::invalid_argument If the shape is empty, the directions have the wrong size, or the source has no duration
 */
hermes::Trajectory build_sims_flanagan_version(
    const hermes::Trajectory& source,
    std::size_t nSegments,
    std::size_t nSubsegments,
    const std::vector<bool>& directions,
    Integrator& integrator,
    const Spacecraft& spacecraft,
    Vehicle& vehicle,
    const std::string& description
)
{
    hermes::sims_flanagan::Trajectory segments =
        hermes::sims_flanagan::convert_from_trajectory(source, nSegments, nSubsegments, integrator, spacecraft, directions);
    segments.propagate(integrator, vehicle);
    return hermes::sims_flanagan::convert_to_trajectory(segments, description);
}

/**
 * @brief Print a table of delta-v, duration and round-trip error for every solution
 *
 * @param results The solutions to summarize
 * @param integrator The integrator used to re-fly each solution for the round-trip check
 * @param spacecraft The spacecraft used to re-fly each solution
 */
void print_summary(const std::vector<ExampleResult>& results, Integrator& integrator, const Spacecraft& spacecraft)
{
    std::cout << std::left << std::setw(48) << "Solution" << std::right << std::setw(12) << "Impulsive" << std::setw(12)
              << "Thrust" << std::setw(12) << "Total" << std::setw(12) << "Duration" << std::setw(14) << "Max defect" << "\n"
              << std::left << std::setw(48) << "" << std::right << std::setw(12) << "[km/s]" << std::setw(12)
              << "[km/s]" << std::setw(12) << "[km/s]" << std::setw(12) << "[h]" << std::setw(14) << "[km]" << "\n";

    // The max defect column is the largest position error when re-flying the solution from its boundaries
    for (const auto& [name, trajectory] : results) {
        const hermes::RoundTripReport report = hermes::check_round_trip(trajectory, integrator, spacecraft);
        std::cout << std::left << std::setw(48) << name << std::right << std::fixed << std::setprecision(4)
                  << std::setw(12) << trajectory.get_impulsive_delta_v().numerical_value_in(km / s) << std::setw(12)
                  << trajectory.get_thrust_delta_v().numerical_value_in(km / s) << std::setw(12)
                  << trajectory.get_total_delta_v().numerical_value_in(km / s) << std::setprecision(2) << std::setw(12)
                  << trajectory.get_duration().numerical_value_in(h) << std::setprecision(3) << std::setw(14)
                  << report.get_max_position_error().numerical_value_in(km) << "\n";
    }
}

} // namespace

/**
 * @brief Run every solver on the same departure orbit and plot and summarize the solutions
 *
 * @return int 0 on success
 */
int main()
{
    // ---------------------------------------------------------------------------------------------------------------
    // Dynamics: two-body, default spacecraft
    // ---------------------------------------------------------------------------------------------------------------
    TwoBody eom;
    Integrator integrator;
    integrator.set_equations_of_motion(eom);
    integrator.set_abs_tol(1.0e-10);
    integrator.set_rel_tol(1.0e-10);
    Spacecraft spacecraft;
    Vehicle vehicle{ spacecraft };

    const GravParam mu = get_mu<frames::primary.origin>();

    // ---------------------------------------------------------------------------------------------------------------
    // Departure and targets
    // ---------------------------------------------------------------------------------------------------------------

    // A 28.5 deg LEO raised to a higher, slightly more inclined circle, and to an eccentric orbit with a rotated node
    const Elements departureElements{ 7000.0 * km, 0.0 * one, 28.5 * deg, 0.0 * deg, 0.0 * deg, 0.0 * deg };
    const Elements circularTarget{ 9000.0 * km, 0.0 * one, 30.0 * deg, 0.0 * deg, 0.0 * deg, 0.0 * deg };
    const Elements eccentricTarget{ 9000.0 * km, 0.1 * one, 30.0 * deg, 10.0 * deg, 90.0 * deg, 0.0 * deg };
    const State departure{ Cartesian<frames::primary>(departureElements, mu), J2000 };

    // Grey references drawn behind every plot: the departure orbit and the relevant target orbit
    const StateHistory departureOrbit = propagate_one_orbit(departure, integrator, vehicle);
    const std::vector<StateHistory> circularReferences{ departureOrbit, propagate_target_orbit(circularTarget, integrator, vehicle) };
    const std::vector<StateHistory> eccentricReferences{ departureOrbit,
                                                         propagate_target_orbit(eccentricTarget, integrator, vehicle) };

    std::vector<ExampleResult> results;

    // ---------------------------------------------------------------------------------------------------------------
    // Solvers
    // ---------------------------------------------------------------------------------------------------------------

    // 1. Impulsive planner (a 1000 km/s burn limit is effectively unlimited)
    const auto impulsive =
        hermes::impulsive::plan_transfer(departure, circularTarget, 1.0e3 * km / s, { .finalCoast = 1.0 * h }, mu);
    results.push_back({ "Impulsive, unlimited burns", impulsive.convert_to_trajectory() });
    std::cout << "Impulsive plan: " << impulsive.get_name() << "\n";

    const auto limitedImpulsive =
        hermes::impulsive::plan_transfer(departure, circularTarget, 0.25 * km / s, { .finalCoast = 1.0 * h }, mu);
    results.push_back({ "Impulsive, burns limited to 0.25 km/s", limitedImpulsive.convert_to_trajectory() });

    // 2. Q-Law on classical elements
    const Acceleration thrustAcceleration = 2.0e-2 * m / (s * s);
    const hermes::qlaw::ClassicalQLawTarget classicalTarget{ .semimajorAxis = circularTarget.get_semimajor(),
                                                             .eccentricity  = circularTarget.get_eccentricity(),
                                                             .inclination   = circularTarget.get_inclination() };
    const auto classicalQLaw =
        hermes::qlaw::solve_classical_qlaw_transfer(departure, classicalTarget, thrustAcceleration, integrator, spacecraft, {}, mu);
    results.push_back({ "Q-Law (classical)", classicalQLaw.convert_to_trajectory() });

    // 3. Q-Law on equinoctial elements, coasting through the least effective half of each orbit
    hermes::qlaw::QLawSettings coastingSettings;
    coastingSettings.effectivityThreshold = 0.5 * one;
    const auto equinoctialQLaw            = hermes::qlaw::solve_equinoctial_qlaw_transfer(
        departure, hermes::qlaw::EquinoctialQLawTarget::build_from_keplerian(eccentricTarget, mu), thrustAcceleration, integrator, spacecraft, coastingSettings, mu
    );
    results.push_back({ "Q-Law (equinoctial, coasting)", equinoctialQLaw.convert_to_trajectory() });

    // 4. Sims-Flanagan re-expressions (results[0] is the unlimited impulsive plan, results[2] the classical Q-Law) of the impulsive and low-thrust solutions
    results.push_back(
        { "Sims-Flanagan 2x6 from impulsive",
          build_sims_flanagan_version(results[0].trajectory, 2, 6, { true, false }, integrator, spacecraft, vehicle, "SF from impulsive") }
    );
    results.push_back(
        { "Sims-Flanagan 4x20 from Q-Law (classical)",
          build_sims_flanagan_version(results[2].trajectory, 4, 20, { true, true, false, false }, integrator, spacecraft, vehicle, "SF from Q-Law") }
    );

    // 5. Edelbaum's analytic yaw schedule to the circular target, at the same thrust as Q-Law for comparison
    const auto edelbaum = hermes::edelbaum::solve_edelbaum_transfer(
        departure,
        { .radius = circularTarget.get_semimajor(), .inclination = circularTarget.get_inclination() },
        thrustAcceleration,
        integrator,
        spacecraft,
        {},
        mu
    );
    results.push_back({ "Edelbaum", edelbaum.convert_to_trajectory() });

    // 6. Rule-based thrust arcs to the eccentric target (argument of perigee left free), at the same thrust again
    const auto thrustArcs = hermes::thrust_arcs::solve_thrust_arc_transfer(
        departure,
        { .semimajorAxis  = eccentricTarget.get_semimajor(),
          .eccentricity   = eccentricTarget.get_eccentricity(),
          .inclination    = eccentricTarget.get_inclination(),
          .rightAscension = eccentricTarget.get_right_ascension() },
        thrustAcceleration,
        integrator,
        spacecraft,
        {},
        mu
    );
    results.push_back({ "Thrust arcs (+/-30 deg)", thrustArcs.convert_to_trajectory() });

    std::cout << "Q-Law (classical) converged: " << (classicalQLaw.is_converged() ? "yes" : "no") << "\n"
              << "Q-Law (equinoctial) converged: " << (equinoctialQLaw.is_converged() ? "yes" : "no") << "\n"
              << "Thrust arcs converged: " << (thrustArcs.is_converged() ? "yes" : "no") << "\n";

    // Edelbaum flies open loop, so report how far the averaged analytic schedule lands from the target
    const Elements edelbaumFinal(edelbaum.get_final_state().in_element_set<Cartesian<frames::primary>>(), mu);
    std::cout
        << "Edelbaum misses the target by " << mp_units::abs(edelbaumFinal.get_semimajor() - circularTarget.get_semimajor())
        << " in semimajor axis, " << edelbaumFinal.get_eccentricity() << " in eccentricity and "
        << mp_units::abs(edelbaumFinal.get_inclination() - circularTarget.get_inclination()).in(deg) << " in inclination\n";

    // ---------------------------------------------------------------------------------------------------------------
    // Plots and summary
    // ---------------------------------------------------------------------------------------------------------------
    const std::filesystem::path outputDir = std::filesystem::path(_HERMES_ROOT_) / "results" / "solver-examples";
    std::filesystem::create_directories(outputDir);

    const std::vector<std::string> files = { "impulsive.png",
                                             "impulsive-limited.png",
                                             "qlaw-classical.png",
                                             "qlaw-equinoctial.png",
                                             "sims-flanagan-impulsive.png",
                                             "sims-flanagan-qlaw.png",
                                             "edelbaum.png",
                                             "thrust-arcs.png" };
    for (std::size_t ii = 0; ii < results.size(); ++ii) {
        const bool isEccentric = ii == 3 || ii == 7; // The equinoctial Q-Law and the thrust arcs fly to the eccentric target
        hermes::plotting::plot_trajectory(
            results[ii].trajectory,
            integrator,
            spacecraft,
            outputDir / files[ii],
            { .title = results[ii].name, .references = isEccentric ? eccentricReferences : circularReferences, .maxArrowFraction = 0.08 }
        );
    }

    std::cout << "\n";
    print_summary(results, integrator, spacecraft);
    std::cout << "\nPlots written to " << outputDir << std::endl;
    return 0;
}
