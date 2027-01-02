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
#include <numbers>
#include <stdexcept>

#include <gtest/gtest.h>

#include <mp-units/math.h>
#include <mp-units/systems/si/math.h>

#include <hermes/analytic-heuristic/qlaw/solver.hpp>
#include <hermes/trajectory/propagation.hpp>
#include <tests/utilities/sims_flanagan_fixture.hpp>

using namespace astrea;
using namespace hermes::qlaw;
using namespace hermes::test_helpers;

using mp_units::one;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::m;
using mp_units::si::unit_symbols::s;

using Elements = astro::Keplerian<astro::frames::primary>;

/**
 * @brief Q-Law test fixture: the shared integrator and spacecraft, plus orbit-building and reference helpers
 */
class QLawTransferTest : public SimsFlanaganFixture {
  public:
    const GravParam mu =
        astro::get_mu<astro::frames::primary.origin>(); //!< Gravitational parameter of the primary frame's central body
    const Acceleration thrustAcceleration = 1.0e-2 * m / (s * s); //!< Thrust acceleration used by every test

    /**
     * @brief Build a circular orbit state at the fixture epoch
     *
     * @param radius The orbit radius
     * @param inclination The orbit inclination
     * @return astro::State The Cartesian state at zero right ascension, argument of perigee and true anomaly
     */
    astro::State build_circular_state(const Distance& radius, const Angle& inclination) const
    {
        return astro::State{
            astro::Cartesian<astro::frames::primary>(Elements{ radius, 0.0 * one, inclination, 0.0 * deg, 0.0 * deg, 0.0 * deg }, mu), epoch
        };
    }

    /**
     * @brief Compute the Keplerian elements of a transfer's final state
     *
     * @param transfer The solved transfer
     * @return Elements The osculating elements of the final state
     */
    Elements compute_final_elements(const QLawTransfer& transfer) const
    {
        return Elements(transfer.get_final_state().in_element_set<astro::Cartesian<astro::frames::primary>>(), mu);
    }

    /**
     * @brief Compute the circular orbit speed at a radius
     *
     * @param radius The orbit radius
     * @return Velocity The circular speed, sqrt(mu / r)
     */
    Velocity compute_circular_speed(const Distance& radius) const { return mp_units::sqrt(mu / radius); }

    /**
     * @brief Compute Edelbaum's delta-v for a low-thrust circle-to-circle transfer with a plane change
     *
     * @param initialRadius The initial circular orbit radius
     * @param finalRadius The final circular orbit radius
     * @param planeChange The total plane change
     * @return Velocity The Edelbaum delta-v estimate
     */
    Velocity compute_edelbaum_delta_v(const Distance& initialRadius, const Distance& finalRadius, const Angle& planeChange) const
    {
        const Velocity initialSpeed = compute_circular_speed(initialRadius);
        const Velocity finalSpeed   = compute_circular_speed(finalRadius);
        return mp_units::sqrt(
            initialSpeed * initialSpeed + finalSpeed * finalSpeed -
            2.0 * initialSpeed * finalSpeed * mp_units::si::cos(std::numbers::pi / 2.0 * planeChange)
        );
    }
};

TEST_F(QLawTransferTest, CoplanarRaiseConvergesNearTheIdealDeltaV)
{
    const ClassicalQLawTarget target{ .semimajorAxis = 7500.0 * km, .eccentricity = 0.0 * one };
    const QLawTransfer transfer =
        solve_classical_qlaw_transfer(build_circular_state(7000.0 * km, 30.0 * deg), target, thrustAcceleration, integrator, spacecraft);

    ASSERT_TRUE(transfer.is_converged());
    const Elements final = compute_final_elements(transfer);
    EXPECT_LT(mp_units::abs(final.get_semimajor() - 7500.0 * km), target.semimajorAxisTolerance);
    EXPECT_LT(final.get_eccentricity(), target.eccentricityTolerance);

    const Velocity ideal = compute_circular_speed(7000.0 * km) - compute_circular_speed(7500.0 * km);
    EXPECT_GT(transfer.get_total_delta_v(), 0.99 * ideal);
    EXPECT_LT(transfer.get_total_delta_v(), 1.05 * ideal);
}

TEST_F(QLawTransferTest, PlaneChangeAndRaiseIsCloseToEdelbaum)
{
    const ClassicalQLawTarget target{ .semimajorAxis = 7300.0 * km, .eccentricity = 0.0 * one, .inclination = 32.0 * deg };
    const QLawTransfer transfer =
        solve_classical_qlaw_transfer(build_circular_state(7000.0 * km, 30.0 * deg), target, thrustAcceleration, integrator, spacecraft);

    ASSERT_TRUE(transfer.is_converged());
    EXPECT_LT(mp_units::abs(compute_final_elements(transfer).get_inclination() - 32.0 * deg), target.inclinationTolerance);

    const Velocity edelbaum = compute_edelbaum_delta_v(7000.0 * km, 7300.0 * km, 2.0 * deg);
    EXPECT_LT(transfer.get_total_delta_v(), 1.15 * edelbaum);
    EXPECT_GT(transfer.get_total_delta_v(), 0.95 * edelbaum);
}

TEST_F(QLawTransferTest, EquinoctialModelReachesACircularEquatorialOrbit)
{
    const Elements targetElements{ 7200.0 * km, 0.0 * one, 0.0 * deg, 0.0 * deg, 0.0 * deg, 0.0 * deg };
    const EquinoctialQLawTarget target = EquinoctialQLawTarget::build_from_keplerian(targetElements, mu);
    const QLawTransfer transfer =
        solve_equinoctial_qlaw_transfer(build_circular_state(7000.0 * km, 2.0 * deg), target, thrustAcceleration, integrator, spacecraft);

    ASSERT_TRUE(transfer.is_converged());
    const auto final =
        astro::Equinoctial<astro::frames::primary>(transfer.get_final_state().in_element_set<astro::Cartesian<astro::frames::primary>>(), mu);
    EXPECT_LT(mp_units::abs(final.get_semilatus() - target.semilatusRectum), target.semilatusRectumTolerance);
    EXPECT_LT(mp_units::hypot(final.get_h(), final.get_k()), target.hTolerance);
    EXPECT_LT(mp_units::hypot(final.get_f(), final.get_g()), 2.0 * target.fTolerance);
}

TEST_F(QLawTransferTest, EffectivityThresholdCoastsAndStillConverges)
{
    const ClassicalQLawTarget target{ .semimajorAxis = 7400.0 * km, .eccentricity = 0.05 * one };
    QLawSettings settings;
    settings.effectivityThreshold = 0.5 * one;

    const astro::State initial = build_circular_state(7000.0 * km, 30.0 * deg);
    const QLawTransfer coastingTransfer =
        solve_classical_qlaw_transfer(initial, target, thrustAcceleration, integrator, spacecraft, settings);
    const QLawTransfer alwaysThrusting = solve_classical_qlaw_transfer(initial, target, thrustAcceleration, integrator, spacecraft);

    ASSERT_TRUE(coastingTransfer.is_converged());
    ASSERT_TRUE(alwaysThrusting.is_converged());
    const auto& steps = coastingTransfer.get_steps();
    EXPECT_TRUE(std::any_of(steps.begin(), steps.end(), [](const QLawControlStep& step) { return !step.isThrusting; }));
    EXPECT_LT(coastingTransfer.get_thrusting_time(), coastingTransfer.get_duration());

    // Coasting through the poorly placed parts of the orbit saves delta-v
    EXPECT_LT(coastingTransfer.get_total_delta_v(), alwaysThrusting.get_total_delta_v());
}

TEST_F(QLawTransferTest, SharedTrajectoryRoundTripsWithTheSameDeltaV)
{
    const ClassicalQLawTarget target{ .semimajorAxis = 7300.0 * km, .eccentricity = 0.0 * one };
    const QLawTransfer transfer =
        solve_classical_qlaw_transfer(build_circular_state(7000.0 * km, 30.0 * deg), target, thrustAcceleration, integrator, spacecraft);
    const hermes::Trajectory trajectory = transfer.convert_to_trajectory();

    ASSERT_EQ(trajectory.get_arcs().size(), 1);
    const Velocity deltaVError = mp_units::abs(trajectory.get_thrust_delta_v() - transfer.get_total_delta_v());
    EXPECT_LT(deltaVError, 1.0e-9 * km / s);

    const hermes::RoundTripReport report = hermes::check_round_trip(trajectory, integrator, spacecraft);
    EXPECT_LT(report.get_max_position_error(), POSITION_TOL);
    EXPECT_LT(report.get_max_velocity_error(), VELOCITY_TOL);
}

TEST_F(QLawTransferTest, InvalidInputsThrow)
{
    const astro::State initial = build_circular_state(7000.0 * km, 30.0 * deg);
    EXPECT_THROW(solve_classical_qlaw_transfer(initial, ClassicalQLawTarget{}, thrustAcceleration, integrator, spacecraft), std::invalid_argument);

    const ClassicalQLawTarget target{ .semimajorAxis = 7300.0 * km };
    EXPECT_THROW(solve_classical_qlaw_transfer(initial, target, Acceleration::zero(), integrator, spacecraft), std::invalid_argument);

    EquinoctialQLawTarget unweighted =
        EquinoctialQLawTarget::build_from_keplerian(Elements{ 7300.0 * km, 0.0 * one, 0.0 * deg, 0.0 * deg, 0.0 * deg, 0.0 * deg }, mu);
    unweighted.semilatusRectumWeight = unweighted.fWeight = unweighted.gWeight = unweighted.hWeight =
        unweighted.kWeight                                                     = 0.0 * one;
    EXPECT_THROW(solve_equinoctial_qlaw_transfer(initial, unweighted, thrustAcceleration, integrator, spacecraft), std::invalid_argument);
}
