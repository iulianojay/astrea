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

#include <algorithm>
#include <stdexcept>

#include <gtest/gtest.h>

#include <mp-units/math.h>

#include <hermes/analytic-heuristic/impulsive/planning.hpp>
#include <hermes/analytic-heuristic/thrust-arcs/solver.hpp>
#include <hermes/trajectory/propagation.hpp>
#include <tests/utilities/sims_flanagan_fixture.hpp>

using namespace astrea;
using namespace hermes::thrust_arcs;
using namespace hermes::test_helpers;

using mp_units::one;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::m;
using mp_units::si::unit_symbols::s;

using Elements = astro::Keplerian<astro::frames::primary>;

/**
 * @brief Fixture with a low thrust level and helpers for building states, reading final elements and impulsive references
 */
class ThrustArcTransferTest : public SimsFlanaganFixture {
  public:
    const GravParam mu                    = astro::get_mu<astro::frames::primary.origin>();
    const Acceleration thrustAcceleration = 1.0e-2 * m / (s * s);

    /**
     * @brief Build a state on a circular orbit at its ascending node
     *
     * @param radius The orbit radius
     * @param inclination The orbit inclination
     * @return astro::State The state at the J2000 epoch
     */
    astro::State build_circular_state(const Distance& radius, const Angle& inclination) const
    {
        return astro::State{
            astro::Cartesian<astro::frames::primary>(Elements{ radius, 0.0 * one, inclination, 0.0 * deg, 0.0 * deg, 0.0 * deg }, mu), epoch
        };
    }

    /**
     * @brief Get the osculating elements at the end of a transfer
     *
     * @param transfer The flown transfer
     * @return Elements The final osculating Keplerian elements
     */
    Elements compute_final_elements(const ThrustArcTransfer& transfer) const
    {
        return Elements(transfer.get_final_state().in_element_set<astro::Cartesian<astro::frames::primary>>(), mu);
    }

    /**
     * @brief Get the delta-v of the unlimited impulsive plan to the same target, as a reference
     *
     * @param initial The initial state
     * @param target The target elements
     * @return Velocity The impulsive plan's total delta-v
     */
    Velocity compute_impulsive_delta_v(const astro::State& initial, const Elements& target) const
    {
        return hermes::impulsive::plan_transfer(initial, target, 1.0e3 * km / s, {}, mu).get_total_delta_v();
    }
};

TEST_F(ThrustArcTransferTest, CircularRaiseIsCloseToTheImpulsiveCost)
{
    const astro::State initial = build_circular_state(7000.0 * km, 28.5 * deg);
    const ThrustArcTarget target{ .semimajorAxis = 7500.0 * km, .eccentricity = 0.0 * one };
    const ThrustArcTransfer transfer = solve_thrust_arc_transfer(initial, target, thrustAcceleration, integrator, spacecraft);

    ASSERT_TRUE(transfer.is_converged());
    const Elements final = compute_final_elements(transfer);
    EXPECT_LT(mp_units::abs(final.get_semimajor() - 7500.0 * km), target.semimajorAxisTolerance);
    EXPECT_LT(final.get_eccentricity(), target.eccentricityTolerance);

    // Spreading each burn over a +/-30 deg arc costs about the same as the impulses it replaces (the lower bound allows
    // for stopping inside the semimajor axis tolerance)
    const Velocity impulsive =
        compute_impulsive_delta_v(initial, Elements{ 7500.0 * km, 0.0 * one, 28.5 * deg, 0.0 * deg, 0.0 * deg, 0.0 * deg });
    EXPECT_GT(transfer.get_total_delta_v(), 0.97 * impulsive);
    EXPECT_LT(transfer.get_total_delta_v(), 1.10 * impulsive);
}

TEST_F(ThrustArcTransferTest, EccentricTargetConvergesWithApseArcsAndCoasts)
{
    const astro::State initial = build_circular_state(7000.0 * km, 28.5 * deg);
    const ThrustArcTarget target{ .semimajorAxis = 7500.0 * km, .eccentricity = 0.05 * one };
    const ThrustArcTransfer transfer = solve_thrust_arc_transfer(initial, target, thrustAcceleration, integrator, spacecraft);

    ASSERT_TRUE(transfer.is_converged());
    const Elements final = compute_final_elements(transfer);
    EXPECT_LT(mp_units::abs(final.get_semimajor() - 7500.0 * km), target.semimajorAxisTolerance);
    EXPECT_LT(mp_units::abs(final.get_eccentricity() - 0.05 * one), target.eccentricityTolerance);

    // Thrust only inside the apse arcs: both kinds fire, and the spacecraft coasts between them
    const auto& steps = transfer.get_steps();
    EXPECT_TRUE(std::any_of(steps.begin(), steps.end(), [](const ThrustArcControlStep& step) {
        return step.details.changesApogee;
    }));
    EXPECT_TRUE(std::any_of(steps.begin(), steps.end(), [](const ThrustArcControlStep& step) {
        return step.details.changesPerigee;
    }));
    EXPECT_TRUE(std::any_of(steps.begin(), steps.end(), [](const ThrustArcControlStep& step) {
        return !step.isThrusting;
    }));
    EXPECT_LT(transfer.get_thrusting_time(), transfer.get_duration());
}

TEST_F(ThrustArcTransferTest, PlaneChangeTurnsInclinationAndNodeTogether)
{
    const astro::State initial = build_circular_state(7000.0 * km, 28.5 * deg);
    const ThrustArcTarget target{ .inclination = 30.0 * deg, .rightAscension = 1.0 * deg };
    const ThrustArcTransfer transfer = solve_thrust_arc_transfer(initial, target, thrustAcceleration, integrator, spacecraft);

    ASSERT_TRUE(transfer.is_converged());
    const Elements final = compute_final_elements(transfer);
    EXPECT_LT(mp_units::abs(final.get_inclination() - 30.0 * deg), target.inclinationTolerance);
    EXPECT_LT(mp_units::abs(final.get_right_ascension() - 1.0 * deg), target.rightAscensionTolerance);

    const auto& steps = transfer.get_steps();
    EXPECT_TRUE(std::all_of(steps.begin(), steps.end(), [](const ThrustArcControlStep& step) {
        return !step.isThrusting || step.details.changesPlane;
    }));

    const Velocity impulsive =
        compute_impulsive_delta_v(initial, Elements{ 7000.0 * km, 0.0 * one, 30.0 * deg, 1.0 * deg, 0.0 * deg, 0.0 * deg });
    EXPECT_LT(transfer.get_total_delta_v(), 1.10 * impulsive);
}

TEST_F(ThrustArcTransferTest, SharedTrajectoryRoundTripsWithTheSameDeltaV)
{
    const ThrustArcTransfer transfer = solve_thrust_arc_transfer(
        build_circular_state(7000.0 * km, 28.5 * deg),
        { .semimajorAxis = 7200.0 * km, .eccentricity = 0.0 * one, .inclination = 29.0 * deg },
        thrustAcceleration,
        integrator,
        spacecraft
    );
    ASSERT_TRUE(transfer.is_converged());
    const hermes::Trajectory trajectory = transfer.convert_to_trajectory();

    ASSERT_EQ(trajectory.get_arcs().size(), 1);
    EXPECT_LT(mp_units::abs(trajectory.get_thrust_delta_v() - transfer.get_total_delta_v()), 1.0e-9 * km / s);

    const hermes::RoundTripReport report = hermes::check_round_trip(trajectory, integrator, spacecraft);
    EXPECT_LT(report.get_max_position_error(), POSITION_TOL);
    EXPECT_LT(report.get_max_velocity_error(), VELOCITY_TOL);
}

TEST_F(ThrustArcTransferTest, InvalidInputsThrow)
{
    const astro::State initial = build_circular_state(7000.0 * km, 28.5 * deg);
    const ThrustArcTarget target{ .semimajorAxis = 7300.0 * km };

    EXPECT_THROW(solve_thrust_arc_transfer(initial, ThrustArcTarget{}, thrustAcceleration, integrator, spacecraft), std::invalid_argument);
    EXPECT_THROW(solve_thrust_arc_transfer(initial, target, Acceleration::zero(), integrator, spacecraft), std::invalid_argument);
    EXPECT_THROW(solve_thrust_arc_transfer(initial, target, thrustAcceleration, integrator, spacecraft, { .arcHalfWidth = 120.0 * deg }), std::invalid_argument);
    EXPECT_THROW(
        solve_thrust_arc_transfer(initial, { .semimajorAxis = 7300.0 * km, .eccentricity = 1.5 * one }, thrustAcceleration, integrator, spacecraft),
        std::invalid_argument
    );
}
