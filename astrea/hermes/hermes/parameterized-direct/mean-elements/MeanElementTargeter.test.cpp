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

#include <cmath>
#include <numbers>
#include <vector>

#include <gtest/gtest.h>

#include <mp-units/math.h>
#include <mp-units/systems/si/math.h>

#include <astro/astro.hpp>

#include <hermes/parameterized-direct/mean-elements/ChannelDynamics.hpp>
#include <hermes/parameterized-direct/mean-elements/MeanElementPlanner.hpp>
#include <hermes/parameterized-direct/mean-elements/MeanElementSolver.hpp>
#include <hermes/parameterized-direct/mean-elements/MeanElementTarget.hpp>
#include <hermes/parameterized-direct/mean-elements/MeanElementTransfer.hpp>
#include <hermes/parameterized-direct/mean-elements/channels.hpp>
#include <hermes/parameterized-direct/mean-elements/least_squares.hpp>
#include <hermes/parameterized-direct/mean-elements/scheduling.hpp>

using namespace astrea;
using namespace astrea::hermes::mean_elements;

using mp_units::one;
using mp_units::non_si::day;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::m;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;

namespace {

const Acceleration THRUST = 1.0e-4 * m / (s * s); //!< A strong electric thruster on a small satellite

/**
 * @brief Build circular DSST mean elements
 *
 * @param semimajor The semimajor axis
 * @param inclination The inclination
 * @param rightAscension The right ascension
 * @return astro::MeanElementSet The mean elements at J2000
 */
astro::MeanElementSet build_circular_set(const Distance& semimajor, const Angle& inclination, const Angle& rightAscension)
{
    const Unitless tanHalf = mp_units::si::tan(0.5 * inclination);
    return astro::MeanElementSet(
        astro::AveragedElements(
            semimajor, 0.0 * one, 0.0 * one, tanHalf * mp_units::si::sin(rightAscension), tanHalf * mp_units::si::cos(rightAscension), 0.0 * rad
        ),
        astro::Date(astro::J2000)
    );
}

} // namespace

TEST(MeanElementTargeterTest, ChannelsEachMoveTheirOwnElement)
{
    const ChannelDynamics dynamics(astro::ForceModel(), astro::Spacecraft(), THRUST, 30.0 * deg);
    const astro::MeanElementSet set = build_circular_set(7000.0 * km, 50.0 * deg, 20.0 * deg);

    const astro::MeanElementSetPartial semimajor = dynamics.compute_channel_rates(set, ThrustChannel::SEMIMAJOR_AXIS);
    EXPECT_GT(semimajor.get_semimajor_rate(), Velocity::zero());
    EXPECT_NEAR(semimajor.get_h_rate().numerical_value_in(one / s), 0.0, 1.0e-14);
    EXPECT_NEAR(semimajor.get_k_rate().numerical_value_in(one / s), 0.0, 1.0e-14);
    EXPECT_NEAR(semimajor.get_p_rate().numerical_value_in(one / s), 0.0, 1.0e-14);

    const astro::MeanElementSetPartial inclination = dynamics.compute_channel_rates(set, ThrustChannel::INCLINATION);
    EXPECT_NEAR(inclination.get_semimajor_rate().numerical_value_in(m / s), 0.0, 1.0e-9);
    const Unitless& p = set.get_elements().get_p();
    const Unitless& q = set.get_elements().get_q();
    EXPECT_GT(p * inclination.get_p_rate() + q * inclination.get_q_rate(), decltype(p * inclination.get_p_rate())::zero());

    // The eccentricity channels move the eccentricity vector and leave the semimajor axis alone
    for (const ThrustChannel channel : { ThrustChannel::NODAL_ECCENTRICITY, ThrustChannel::TRANSVERSE_ECCENTRICITY }) {
        const astro::MeanElementSetPartial rates = dynamics.compute_channel_rates(set, channel);
        EXPECT_NEAR(rates.get_semimajor_rate().numerical_value_in(m / s), 0.0, 1.0e-9);
        EXPECT_GT(mp_units::hypot(rates.get_h_rate(), rates.get_k_rate()), 1.0e-12 * one / s);
    }
}

TEST(MeanElementTargeterTest, BoundedStepIsTheMinimumNormSolutionWithinBounds)
{
    // x1 + x2 = 2 from zero: the minimum-norm solution is (1, 1); bounding x1 at 0.5 moves the rest to x2
    LinearisedStep step{ .jacobian    = { { 1.0 * one, 1.0 * one } },
                         .residuals   = { -2.0 * one },
                         .current     = { 0.0 * one, 0.0 * one },
                         .lower       = { -1.0 * one, -1.0 * one },
                         .upper       = { 2.0 * one, 2.0 * one },
                         .costWeights = { 1.0e-9 * one, 1.0e-9 * one },
                         .damping     = 0.0 * one };
    std::vector<Unitless> solution = solve_bounded_step(step);
    EXPECT_NEAR(solution[0].numerical_value_in(one), 1.0, 1.0e-6);
    EXPECT_NEAR(solution[1].numerical_value_in(one), 1.0, 1.0e-6);

    step.upper = { 0.5 * one, 2.0 * one };
    solution   = solve_bounded_step(step);
    EXPECT_NEAR(solution[0].numerical_value_in(one), 0.5, 1.0e-12);
    EXPECT_NEAR(solution[1].numerical_value_in(one), 1.5, 1.0e-6);
}

TEST(MeanElementTargeterTest, PlannerRaisesTheOrbitAndTurnsThePlaneUnderJ2)
{
    astro::ForceModel forces;
    forces.add<astro::OblatenessForce<astro::planets::Earth, 2, 0>>();
    const astro::MeanElementSet start = build_circular_set(7000.0 * km, 50.0 * deg, 20.0 * deg);

    // Raise the semimajor axis by 5 km and the inclination by 0.02 deg over three days
    MeanElementTarget target;
    target.semimajorAxis = 7005.0 * km;
    target.inclination   = 50.02 * deg;

    PlannerSettings settings;
    settings.segmentDurations = { 1.0 * day, 1.0 * day, 1.0 * day };
    settings.channels         = { ThrustChannel::SEMIMAJOR_AXIS, ThrustChannel::INCLINATION };
    settings.forces           = forces;
    const MeanElementPlanner planner(start, target, astro::Spacecraft(), THRUST, settings);

    const PlanResult result = planner.plan();
    ASSERT_TRUE(result.isConverged) << describe_goal_errors(target, result.predictedFinal.get_elements());
    const astro::AveragedElements& final = result.predictedFinal.get_elements();
    EXPECT_NEAR((final.get_semimajor() - 7005.0 * km).numerical_value_in(m), 0.0, 10.0);
    EXPECT_NEAR((compute_inclination(final) - 50.02 * deg).numerical_value_in(deg), 0.0, 1.0e-3);
    EXPECT_GT(result.deltaV, Velocity::zero());

    // Duties stay within the shared-thruster budget
    for (const ChannelDuties& duties : result.plan.duties) {
        Unitless total = Unitless::zero();
        for (const Unitless& duty : duties) {
            total += mp_units::abs(duty);
        }
        EXPECT_LE(total, 1.0 * one + 1.0e-12 * one);
    }
}

TEST(MeanElementTargeterTest, ScheduledArcsTouchWithoutOverlappingAcrossOrbits)
{
    // Every orbit starts at the ascending node, so full-duty node arcs straddle each orbit boundary: the arc clipped at
    // one orbit's end and the arc starting the next must touch exactly
    astro::ForceModel forces;
    forces.add<astro::OblatenessForce<astro::planets::Earth, 2, 0>>();
    const astro::MeanElementSet start = build_circular_set(7000.0 * km, 50.0 * deg, 20.0 * deg);
    const Angle halfWidth             = 45.0 * deg;

    PlannerSettings settings;
    settings.segmentDurations = { 0.5 * day, 0.5 * day };
    settings.arcHalfWidth     = halfWidth;
    settings.forces           = forces;
    const MeanElementPlanner planner(start, MeanElementTarget{ .semimajorAxis = 7010.0 * km }, astro::Spacecraft(), THRUST, settings);

    ChannelDuties duties;
    duties.fill(Unitless::zero());
    duties[static_cast<std::size_t>(ThrustChannel::NODAL_ECCENTRICITY)] = 1.0 * one;
    const DutyPlan plan{ .segmentDurations = settings.segmentDurations, .duties = { duties, duties } };

    const Distance& a = start.get_elements().get_semimajor();
    const Time period = 2.0 * std::numbers::pi * mp_units::sqrt(a * a * a / astro::get_mu<astro::frames::primary.origin>());
    const auto orbits = assign_channel_orbits(plan, start.get_epoch(), period);
    const auto arcs   = schedule_channel_arcs(orbits, planner.propagate(plan), THRUST, halfWidth);
    std::vector<astro::ThrustInterval> intervals;
    for (const ScheduledArc& arc : arcs) {
        intervals.push_back(arc.interval);
    }
    ASSERT_GT(intervals.size(), orbits.size());
    EXPECT_NO_THROW(astro::ThrustProfile{ intervals });
}

TEST(MeanElementTargeterTest, SolverClosesOnTheFlownMeanElements)
{
    // J2 Cowell dynamics, and the same J2 in the averaged planning model
    astro::ForceModel forces;
    forces.add<astro::OblatenessForce<astro::planets::Earth, 2, 0>>();
    astro::CowellsMethod cowell(forces);
    astro::Integrator integrator;
    integrator.set_equations_of_motion(cowell);
    integrator.set_abs_tol(1.0e-10);
    integrator.set_rel_tol(1.0e-10);
    const astro::Spacecraft spacecraft;
    const hermes::DynamicsContext dynamics{ .integrator = integrator, .spacecraft = spacecraft };

    const GravParam mu = astro::get_mu<astro::frames::primary.origin>();
    const astro::Keplerian<astro::frames::primary> elements{ 7000.0 * km, 0.0 * one, 50.0 * deg,
                                                             20.0 * deg,  0.0 * deg, 0.0 * deg };
    const hermes::TransferProblem problem{
        .departure  = astro::State(astro::Cartesian<astro::frames::primary>(elements, mu), astro::Date(astro::J2000)),
        .propulsion = { .thrustAcceleration = THRUST, .maxImpulseDeltaV = std::nullopt },
        .limits     = { .maxDuration = 3.0 * day },
        .mu         = mu
    };

    // Raise the mean semimajor axis by 3 km and the inclination by 0.02 deg, relative to the measured start
    const astro::MeanElementSet startMean =
        astro::compute_mean_element_set(problem.departure, integrator, astro::Vehicle(spacecraft));
    MeanElementTarget target;
    target.semimajorAxis = startMean.get_elements().get_semimajor() + 3.0 * km;
    target.inclination   = compute_inclination(startMean.get_elements()) + 0.02 * deg;

    MeanElementSettings settings;
    settings.segmentCount = 3;
    settings.channels     = { ThrustChannel::SEMIMAJOR_AXIS, ThrustChannel::INCLINATION };
    settings.forces       = forces;
    const MeanElementSolver solver(target, settings);
    ASSERT_TRUE(solver.validate(problem).is_valid()) << solver.validate(problem).describe();

    const hermes::TransferSolution solution = solver.solve(problem, dynamics, std::nullopt);
    const auto* transfer                    = solution.get_native_solution<MeanElementTransfer>();
    ASSERT_NE(transfer, nullptr);
    EXPECT_TRUE(solution.status.isConverged) << (solution.status.diagnostics.empty() ? "" : solution.status.diagnostics.back());
    EXPECT_GT(transfer->get_thrusting_time(), Time::zero());
    EXPECT_LE(transfer->get_correction_passes(), 3u);

    // Re-solving seeded with the flown transfer re-expresses its thrust as duties, so the first plan starts close
    const hermes::TransferSolution seeded = solver.solve(problem, dynamics, hermes::TransferSeed(solution));
    const auto* seededTransfer            = seeded.get_native_solution<MeanElementTransfer>();
    ASSERT_NE(seededTransfer, nullptr);
    EXPECT_TRUE(seededTransfer->is_seeded());
    EXPECT_TRUE(seeded.status.isConverged) << (seeded.status.diagnostics.empty() ? "" : seeded.status.diagnostics.back());
    EXPECT_LE(seededTransfer->get_planner_iterations().front(), transfer->get_planner_iterations().front());
}
