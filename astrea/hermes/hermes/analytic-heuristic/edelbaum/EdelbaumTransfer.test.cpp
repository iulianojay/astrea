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

#include <numbers>
#include <stdexcept>

#include <gtest/gtest.h>

#include <mp-units/math.h>
#include <mp-units/systems/si/math.h>

#include <hermes/analytic-heuristic/edelbaum/solver.hpp>
#include <hermes/trajectory/propagation.hpp>
#include <tests/utilities/sims_flanagan_fixture.hpp>

using namespace astrea;
using namespace hermes::edelbaum;
using namespace hermes::test_helpers;

using mp_units::one;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::m;
using mp_units::si::unit_symbols::s;

using Elements = astro::Keplerian<astro::frames::primary>;

/**
 * @brief Fixture with a low thrust level and helpers for building circular states and reading final elements
 */
class EdelbaumTransferTest : public SimsFlanaganFixture {
  public:
    const GravParam mu                    = astro::get_mu<astro::frames::primary.origin>();
    const Acceleration thrustAcceleration = 1.0e-2 * m / (s * s);
    const Velocity SPEED_TOL              = 1.0e-9 * km / s;
    const Angle ANGLE_TOL                 = 1.0e-9 * deg;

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
    Elements compute_final_elements(const EdelbaumTransfer& transfer) const
    {
        return Elements(transfer.get_final_state().in_element_set<astro::Cartesian<astro::frames::primary>>(), mu);
    }

    /**
     * @brief Get the circular speed at a radius
     *
     * @param radius The orbit radius
     * @return Velocity The circular speed
     */
    Velocity compute_circular_speed(const Distance& radius) const { return mp_units::sqrt(mu / radius); }
};

TEST_F(EdelbaumTransferTest, AnalyticSolutionReducesToKnownLimits)
{
    // Coplanar: the delta-v is the difference in circular speeds, all in-track
    const EdelbaumSolution coplanar(7000.0 * km, 8000.0 * km, 0.0 * deg, thrustAcceleration, mu);
    EXPECT_LT(mp_units::abs(coplanar.get_delta_v() - (compute_circular_speed(7000.0 * km) - compute_circular_speed(8000.0 * km))), SPEED_TOL);
    EXPECT_LT(mp_units::abs(coplanar.get_initial_yaw()), ANGLE_TOL);
    EXPECT_LT(mp_units::abs(coplanar.compute_plane_change(coplanar.get_duration())), ANGLE_TOL);

    // Pure plane change: dv = 2 v sin(pi/4 di), starting at yaw 90 deg - pi/4 di
    const Angle planeChange = 10.0 * deg;
    const Velocity speed    = compute_circular_speed(7000.0 * km);
    const EdelbaumSolution pure(7000.0 * km, 7000.0 * km, planeChange, thrustAcceleration, mu);
    EXPECT_LT(mp_units::abs(pure.get_delta_v() - 2.0 * speed * mp_units::si::sin(std::numbers::pi / 4.0 * planeChange)), SPEED_TOL);
    EXPECT_LT(mp_units::abs(pure.get_initial_yaw() - (90.0 * deg - std::numbers::pi / 4.0 * planeChange)), ANGLE_TOL);
}

TEST_F(EdelbaumTransferTest, AnalyticSolutionEndsOnTheTarget)
{
    // Lowering while changing plane: the yaw starts beyond 90 deg (partly retrograde) and the end state matches the target
    const EdelbaumSolution solution(8000.0 * km, 7000.0 * km, 5.0 * deg, thrustAcceleration, mu);
    EXPECT_GT(solution.get_initial_yaw(), 90.0 * deg);
    EXPECT_LT(mp_units::abs(solution.compute_speed(solution.get_duration()) - compute_circular_speed(7000.0 * km)), SPEED_TOL);
    EXPECT_LT(mp_units::abs(solution.compute_plane_change(solution.get_duration()) - 5.0 * deg), ANGLE_TOL);
    EXPECT_LT(mp_units::abs(solution.compute_speed(Time::zero()) - compute_circular_speed(8000.0 * km)), SPEED_TOL);
}

TEST_F(EdelbaumTransferTest, FlownRaiseAndPlaneChangeReachesTheTarget)
{
    const EdelbaumTarget target{ .radius = 7300.0 * km, .inclination = 30.0 * deg };
    const EdelbaumTransfer transfer =
        solve_edelbaum_transfer(build_circular_state(7000.0 * km, 28.5 * deg), target, thrustAcceleration, integrator, spacecraft);

    const Elements final = compute_final_elements(transfer);
    EXPECT_LT(mp_units::abs(final.get_semimajor() - target.radius), 5.0 * km);
    EXPECT_LT(final.get_eccentricity(), 2.0e-3 * one);
    EXPECT_LT(mp_units::abs(final.get_inclination() - target.inclination), 0.02 * deg);

    // Thrust is on for exactly the analytic duration, so the delta-v is Edelbaum's
    EXPECT_LT(mp_units::abs(transfer.get_total_delta_v() - transfer.get_solution().get_delta_v()), 1.0e-6 * km / s);
}

TEST_F(EdelbaumTransferTest, FlownLoweringAndInclinationDecreaseReachesTheTarget)
{
    const EdelbaumTarget target{ .radius = 7000.0 * km, .inclination = 27.0 * deg };
    const EdelbaumTransfer transfer =
        solve_edelbaum_transfer(build_circular_state(7300.0 * km, 28.5 * deg), target, thrustAcceleration, integrator, spacecraft);

    const Elements final = compute_final_elements(transfer);
    EXPECT_LT(mp_units::abs(final.get_semimajor() - target.radius), 5.0 * km);
    EXPECT_LT(mp_units::abs(final.get_inclination() - target.inclination), 0.02 * deg);
}

TEST_F(EdelbaumTransferTest, SharedTrajectoryRoundTripsWithTheSameDeltaV)
{
    const EdelbaumTransfer transfer = solve_edelbaum_transfer(
        build_circular_state(7000.0 * km, 28.5 * deg), { .radius = 7200.0 * km, .inclination = 29.0 * deg }, thrustAcceleration, integrator, spacecraft
    );
    const hermes::Trajectory trajectory = transfer.convert_to_trajectory();

    ASSERT_EQ(trajectory.get_arcs().size(), 1);
    EXPECT_LT(mp_units::abs(trajectory.get_thrust_delta_v() - transfer.get_total_delta_v()), 1.0e-9 * km / s);

    const hermes::RoundTripReport report = hermes::check_round_trip(trajectory, integrator, spacecraft);
    EXPECT_LT(report.get_max_position_error(), POSITION_TOL);
    EXPECT_LT(report.get_max_velocity_error(), VELOCITY_TOL);
}

TEST_F(EdelbaumTransferTest, InvalidInputsThrow)
{
    const EdelbaumTarget target{ .radius = 7300.0 * km, .inclination = 30.0 * deg };

    const astro::State eccentric{
        astro::Cartesian<astro::frames::primary>(Elements{ 7000.0 * km, 0.1 * one, 28.5 * deg, 0.0 * deg, 0.0 * deg, 0.0 * deg }, mu), epoch
    };
    EXPECT_THROW(solve_edelbaum_transfer(eccentric, target, thrustAcceleration, integrator, spacecraft), std::invalid_argument);

    const astro::State circular = build_circular_state(7000.0 * km, 28.5 * deg);
    EXPECT_THROW(solve_edelbaum_transfer(circular, target, Acceleration::zero(), integrator, spacecraft), std::invalid_argument);
    EXPECT_THROW(
        solve_edelbaum_transfer(circular, { .radius = Distance::zero(), .inclination = 30.0 * deg }, thrustAcceleration, integrator, spacecraft),
        std::invalid_argument
    );
}
