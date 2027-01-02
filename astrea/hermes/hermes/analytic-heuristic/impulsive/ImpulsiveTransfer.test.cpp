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
#include <stdexcept>

#include <gtest/gtest.h>

#include <mp-units/math.h>

#include <hermes/analytic-heuristic/impulsive/planning.hpp>
#include <hermes/trajectory/propagation.hpp>
#include <tests/utilities/sims_flanagan_fixture.hpp>

using namespace astrea;
using namespace hermes::impulsive;
using hermes::check_round_trip;
using hermes::RoundTripReport;
using namespace hermes::test_helpers;

using mp_units::one;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::h;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::s;

using Elements = astro::Keplerian<astro::frames::primary>;

/**
 * @brief Fixture for impulsive transfer planning tests, with helpers to build orbits and check transfers
 */
class ImpulsiveTransferTest : public SimsFlanaganFixture {
  public:
    //! Gravitational parameter of the central body
    const GravParam mu = astro::get_mu<astro::frames::primary.origin>();

    const Velocity DV_TOL     = 1.0e-8 * km / s; //!< Velocity comparison tolerance
    const Distance RADIUS_TOL = 1.0e-6 * km;     //!< Position comparison tolerance

    //! Larger than any burn in these tests, so no burn is ever limited
    const Velocity UNLIMITED_DELTA_V = 1.0e3 * km / s;

    /**
     * @brief Build a state on an orbit at the fixture epoch
     *
     * @param elements The orbit, including the true anomaly of the state
     * @return astro::State The state at the fixture epoch
     */
    astro::State build_state_on_orbit(const Elements& elements) const
    {
        return astro::State{ astro::Cartesian<astro::frames::primary>(elements, mu), epoch };
    }

    /**
     * @brief Build the elements of a circular orbit
     *
     * @param radius The orbit radius
     * @param inclination The inclination
     * @param raan The right ascension of the ascending node
     * @param anomaly The true anomaly (measured from the ascending node, as the argument of perigee is zero)
     * @return Elements The circular orbit's elements
     */
    Elements build_circular_elements(const Distance& radius, const Angle& inclination, const Angle& raan = 0.0 * deg, const Angle& anomaly = 0.0 * deg) const
    {
        return Elements{ radius, 0.0 * one, inclination, raan, 0.0 * deg, anomaly };
    }

    /**
     * @brief Compute the circular orbit speed at a radius
     *
     * @param radius The orbit radius
     * @return Velocity The circular speed
     */
    Velocity compute_circular_speed(const Distance& radius) const { return mp_units::sqrt(mu / radius); }

    /**
     * @brief Expect a state to lie on the target orbit
     *
     * Orbits are compared by semi-latus rectum, eccentricity vector and orbit normal, which stay defined for circular
     * orbits.
     *
     * @param state The state to check
     * @param target The expected orbit (its true anomaly is ignored)
     * @throws std::invalid_argument If either the state or the target is not on a closed orbit
     */
    void expect_state_on_orbit(const astro::Cartesian<astro::frames::primary>& state, const Elements& target) const
    {
        const Conic actual   = Conic::build_from_state(state, mu);
        const Conic expected = Conic::build_from_state(astro::Cartesian<astro::frames::primary>(target, mu), mu);
        EXPECT_LT(mp_units::abs(actual.p - expected.p), RADIUS_TOL);
        EXPECT_LT((actual.pHat * actual.e - expected.pHat * expected.e).norm(), 1.0e-9 * one);
        EXPECT_LT((actual.wHat - expected.wHat).norm(), 1.0e-9 * one);
    }

    /**
     * @brief Expect a transfer to be continuous: every coast ends where and when the next burn starts, and burns do not
     * move the spacecraft
     *
     * @param transfer The transfer to check
     * @throws std::invalid_argument If a coast does not start on a closed orbit
     */
    void expect_transfer_consistent(const ImpulsiveTransfer& transfer) const
    {
        const auto& burns  = transfer.get_burns();
        const auto& coasts = transfer.get_coasts();
        ASSERT_EQ(coasts.size(), burns.size() + 1);
        for (std::size_t ii = 0; ii < burns.size(); ++ii) {
            const auto& coast = coasts[ii];
            const Conic conic = Conic::build_from_state(coast.initialState, mu);
            const Angle startAnomaly = conic.compute_true_anomaly_of_direction(coast.initialState.get_position().direction());
            const astro::Cartesian<astro::frames::primary> end =
                conic.compute_state_at_true_anomaly(conic.compute_true_anomaly_after_time(startAnomaly, coast.duration));

            EXPECT_LT((end.get_position() - burns[ii].stateBefore.get_position()).norm(), RADIUS_TOL) << "burn " << ii;
            EXPECT_LT((end.get_velocity() - burns[ii].stateBefore.get_velocity()).norm(), DV_TOL) << "burn " << ii;
            EXPECT_LT(mp_units::abs(coast.start + coast.duration - burns[ii].epoch), EPOCH_TOL) << "burn " << ii;
            EXPECT_LT((burns[ii].stateAfter.get_position() - burns[ii].stateBefore.get_position()).norm(), RADIUS_TOL);
            EXPECT_LT((coasts[ii + 1].initialState.get_position() - burns[ii].stateAfter.get_position()).norm(), RADIUS_TOL);
        }
    }
};


int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}


TEST_F(ImpulsiveTransferTest, HohmannBetweenCircularOrbitsMatchesTextbook)
{
    const Distance r1                = 7000.0 * km;
    const Distance r2                = 42164.0 * km;
    const ImpulsiveTransfer transfer = plan_hohmann_transfer(
        build_state_on_orbit(build_circular_elements(r1, 28.5 * deg)), build_circular_elements(r2, 28.5 * deg, 0.0 * deg, 123.0 * deg), UNLIMITED_DELTA_V
    );

    const Velocity dv1 = compute_circular_speed(r1) * (mp_units::sqrt(2.0 * r2 / (r1 + r2)) - 1.0 * one);
    const Velocity dv2 = compute_circular_speed(r2) * (1.0 * one - mp_units::sqrt(2.0 * r1 / (r1 + r2)));
    const Distance a   = (r1 + r2) / 2.0;
    const Time tof     = std::numbers::pi * mp_units::sqrt(a * a * a / mu);

    ASSERT_EQ(transfer.get_burns().size(), 2);
    EXPECT_LT(mp_units::abs(transfer.get_burns()[0].deltaV.norm() - dv1), DV_TOL);
    EXPECT_LT(mp_units::abs(transfer.get_burns()[1].deltaV.norm() - dv2), DV_TOL);
    EXPECT_LT(mp_units::abs(transfer.get_coasts()[1].duration - tof), EPOCH_TOL);
    EXPECT_EQ(transfer.get_burns()[0].purpose, BurnPurpose::SHAPE_CHANGE);
    expect_state_on_orbit(
        transfer.get_final_state().in_element_set<astro::Cartesian<astro::frames::primary>>(), build_circular_elements(r2, 28.5 * deg)
    );
    expect_transfer_consistent(transfer);
}

TEST_F(ImpulsiveTransferTest, BiellipticMatchesTextbookAndIsChosenOnlyWhenCheaper)
{
    const Distance r1          = 7000.0 * km;
    const Distance r2          = 15.0 * r1;
    const Distance rB          = 2.0 * r2;
    const astro::State initial = build_state_on_orbit(build_circular_elements(r1, 0.0 * deg));

    const ImpulsiveTransfer transfer =
        plan_bielliptic_transfer(initial, build_circular_elements(r2, 0.0 * deg), rB, UNLIMITED_DELTA_V);
    const Velocity dv1 = mp_units::sqrt(2.0 * mu / r1 - 2.0 * mu / (r1 + rB)) - compute_circular_speed(r1);
    const Velocity dv2 =
        mp_units::sqrt(2.0 * mu / rB - 2.0 * mu / (rB + r2)) - mp_units::sqrt(2.0 * mu / rB - 2.0 * mu / (r1 + rB));
    const Velocity dv3 = mp_units::sqrt(2.0 * mu / r2 - 2.0 * mu / (r2 + rB)) - compute_circular_speed(r2);
    ASSERT_EQ(transfer.get_burns().size(), 3);
    EXPECT_LT(mp_units::abs(transfer.get_total_delta_v() - (dv1 + dv2 + dv3)), DV_TOL);
    expect_state_on_orbit(
        transfer.get_final_state().in_element_set<astro::Cartesian<astro::frames::primary>>(), build_circular_elements(r2, 0.0 * deg)
    );
    expect_transfer_consistent(transfer);

    // Above the ~11.94 radius ratio a bielliptic with a high enough apoapsis beats Hohmann; well below it, it does not
    const TransferOptions withBielliptic{ .biellipticRadius = rB };
    EXPECT_EQ(
        plan_transfer(initial, build_circular_elements(r2, 0.0 * deg), UNLIMITED_DELTA_V, withBielliptic).get_burns().size(), 3
    );
    EXPECT_EQ(
        plan_transfer(initial, build_circular_elements(2.0 * r1, 0.0 * deg), UNLIMITED_DELTA_V, withBielliptic)
            .get_burns()
            .size(),
        2
    );

    EXPECT_THROW(plan_transfer(initial, build_circular_elements(r2, 0.0 * deg), UNLIMITED_DELTA_V, { .type = TransferType::BIELLIPTIC }), std::invalid_argument);
}

TEST_F(ImpulsiveTransferTest, PureInclinationChangeIsOneBurnAtANode)
{
    const Distance r                 = 7000.0 * km;
    const ImpulsiveTransfer transfer = plan_transfer(
        build_state_on_orbit(build_circular_elements(r, 10.0 * deg, 0.0 * deg, 45.0 * deg)), build_circular_elements(r, 40.0 * deg), UNLIMITED_DELTA_V
    );

    ASSERT_EQ(transfer.get_burns().size(), 1);
    const auto& burn = transfer.get_burns()[0];
    EXPECT_EQ(burn.purpose, BurnPurpose::PLANE_CHANGE);
    EXPECT_LT(mp_units::abs(burn.planeChange - 30.0 * deg), 1.0e-9 * deg);
    EXPECT_LT(mp_units::abs(burn.deltaV.norm() - 2.0 * compute_circular_speed(r) * mp_units::si::sin(15.0 * deg)), DV_TOL);
    EXPECT_LT(mp_units::abs(burn.stateBefore.get_z()), RADIUS_TOL); // on the equator, i.e. at a node
    expect_state_on_orbit(burn.stateAfter, build_circular_elements(r, 40.0 * deg));
}

TEST_F(ImpulsiveTransferTest, LeoToGeoFoldsThePlaneChangeIntoTheTransferBurns)
{
    const astro::State leo = build_state_on_orbit(build_circular_elements(6678.0 * km, 28.5 * deg, 40.0 * deg));
    const Elements geo     = build_circular_elements(42164.0 * km, 0.0 * deg);

    const ImpulsiveTransfer best = plan_transfer(leo, geo, UNLIMITED_DELTA_V);
    const ImpulsiveTransfer atLeo =
        plan_transfer(leo, geo, UNLIMITED_DELTA_V, { .planeChange = PlaneChangeStrategy::AT_INITIAL_ORBIT });
    const ImpulsiveTransfer atGeo =
        plan_transfer(leo, geo, UNLIMITED_DELTA_V, { .planeChange = PlaneChangeStrategy::AT_TARGET_ORBIT });
    const ImpulsiveTransfer combined =
        plan_transfer(leo, geo, UNLIMITED_DELTA_V, { .planeChange = PlaneChangeStrategy::COMBINED });

    EXPECT_LT(best.get_total_delta_v(), atLeo.get_total_delta_v());
    EXPECT_LT(best.get_total_delta_v(), atGeo.get_total_delta_v());
    EXPECT_LT(mp_units::abs(best.get_total_delta_v() - combined.get_total_delta_v()), DV_TOL);
    EXPECT_NE(best.get_name().find("combined"), std::string::npos);

    // All plane change at apogee costs about 4.26 km/s; shifting a little to perigee saves a few tens of m/s
    EXPECT_LT(best.get_total_delta_v(), 4.26 * km / s);
    EXPECT_GT(best.get_total_delta_v(), 4.15 * km / s);

    for (const auto* transfer : { &best, &atLeo, &atGeo }) {
        expect_state_on_orbit(transfer->get_final_state().in_element_set<astro::Cartesian<astro::frames::primary>>(), geo);
        expect_transfer_consistent(*transfer);
    }
}

TEST_F(ImpulsiveTransferTest, ApseLineRotationReachesTheTargetEllipseFromAnApsis)
{
    const Elements initial{ 10000.0 * km, 0.2 * one, 20.0 * deg, 10.0 * deg, 0.0 * deg, 30.0 * deg };
    const Elements target{ 12000.0 * km, 0.3 * one, 20.0 * deg, 10.0 * deg, 60.0 * deg, 0.0 * deg };
    const ImpulsiveTransfer transfer = plan_transfer(build_state_on_orbit(initial), target, UNLIMITED_DELTA_V);

    ASSERT_GE(transfer.get_burns().size(), 2);
    expect_state_on_orbit(transfer.get_final_state().in_element_set<astro::Cartesian<astro::frames::primary>>(), target);
    expect_transfer_consistent(transfer);

    // The rules put the departure at an apsis of the initial orbit or the arrival at an apsis of the target orbit
    const auto compute_radial_speed = [](const astro::Cartesian<astro::frames::primary>& state) {
        return mp_units::abs(state.get_velocity().dot(state.get_position().direction()));
    };
    const auto& burns = transfer.get_burns();
    EXPECT_TRUE(compute_radial_speed(burns.front().stateBefore) < DV_TOL || compute_radial_speed(burns.back().stateAfter) < DV_TOL);
}

TEST_F(ImpulsiveTransferTest, RaanChangeHappensOnThePlaneIntersection)
{
    const Elements target = build_circular_elements(8000.0 * km, 45.0 * deg, 30.0 * deg);
    const ImpulsiveTransfer transfer =
        plan_transfer(build_state_on_orbit(build_circular_elements(8000.0 * km, 45.0 * deg)), target, UNLIMITED_DELTA_V);

    ASSERT_EQ(transfer.get_burns().size(), 1);
    const auto& burn = transfer.get_burns()[0];
    EXPECT_EQ(burn.purpose, BurnPurpose::PLANE_CHANGE);

    // The burn point lies in both planes
    const Conic before = Conic::build_from_state(burn.stateBefore, mu);
    const Conic after  = Conic::build_from_state(astro::Cartesian<astro::frames::primary>(target, mu), mu);
    EXPECT_LT(mp_units::abs(burn.stateBefore.get_position().direction().dot(before.wHat)), 1.0e-9 * one);
    EXPECT_LT(mp_units::abs(burn.stateBefore.get_position().direction().dot(after.wHat)), 1.0e-9 * one);
    expect_state_on_orbit(burn.stateAfter, target);
}

TEST_F(ImpulsiveTransferTest, PhasingArrivesWithTheTarget)
{
    const Elements target = build_circular_elements(9000.0 * km, 30.0 * deg, 0.0 * deg, 200.0 * deg);
    const TransferOptions options{ .phasing = PhasingOptions{ .targetEpoch = epoch, .maxPhasingRevolutions = 3 } };
    const ImpulsiveTransfer transfer =
        plan_transfer(build_state_on_orbit(build_circular_elements(7000.0 * km, 30.0 * deg)), target, UNLIMITED_DELTA_V, options);

    // Where the target spacecraft is when the transfer finishes
    const astro::State arrival = transfer.get_final_state();
    const Conic targetOrbit    = Conic::build_from_state(astro::Cartesian<astro::frames::primary>(target, mu), mu);
    const Angle targetAnomaly0 = targetOrbit.compute_true_anomaly_of_direction(
        astro::Cartesian<astro::frames::primary>(target, mu).get_position().direction()
    );
    const astro::Cartesian<astro::frames::primary> expected = targetOrbit.compute_state_at_true_anomaly(
        targetOrbit.compute_true_anomaly_after_time(targetAnomaly0, arrival.get_epoch() - epoch)
    );

    const astro::Cartesian<astro::frames::primary> actual = arrival.in_element_set<astro::Cartesian<astro::frames::primary>>();
    EXPECT_LT((actual.get_position() - expected.get_position()).norm(), 1.0e-3 * km);
    // Kepler-equation solver tolerance accumulates over the phasing revolutions, so allow 0.1 mm/s here
    EXPECT_LT((actual.get_velocity() - expected.get_velocity()).norm(), 1.0e-7 * km / s);
    EXPECT_EQ(transfer.get_burns().back().purpose, BurnPurpose::PHASING_EXIT);
    expect_transfer_consistent(transfer);
}

TEST_F(ImpulsiveTransferTest, ConvertsToADynamicallyConsistentSharedTrajectory)
{
    const Elements geo               = build_circular_elements(42164.0 * km, 0.0 * deg);
    const ImpulsiveTransfer transfer = plan_transfer(
        build_state_on_orbit(build_circular_elements(6678.0 * km, 28.5 * deg, 40.0 * deg, 10.0 * deg)),
        geo,
        UNLIMITED_DELTA_V,
        { .finalCoast = 2.0 * h }
    );

    const hermes::Trajectory trajectory = transfer.convert_to_trajectory();
    EXPECT_EQ(trajectory.get_metadata().source, "impulsive");
    EXPECT_EQ(trajectory.get_impulses().size(), transfer.get_burns().size());
    EXPECT_LT(mp_units::abs(trajectory.get_total_delta_v() - transfer.get_total_delta_v()), DV_TOL);

    // Analytic boundary states must agree with numerical two-body propagation, with no gaps between arcs
    const RoundTripReport report = check_round_trip(trajectory, integrator, spacecraft);
    EXPECT_LT(report.get_max_position_error(), POSITION_TOL);
    EXPECT_LT(report.get_max_velocity_error(), VELOCITY_TOL);

    const astro::State expected = transfer.get_final_state();
    const astro::State actual   = trajectory.get_final_state();
    EXPECT_LT((actual.get_position() - expected.get_position()).norm(), RADIUS_TOL);
    EXPECT_LT(mp_units::abs(actual.get_epoch() - expected.get_epoch()), EPOCH_TOL);
}

TEST_F(ImpulsiveTransferTest, BurnLimitReplansEachArcFromItsCurrentOrbit)
{
    const astro::State leo = build_state_on_orbit(build_circular_elements(6678.0 * km, 28.5 * deg, 40.0 * deg));
    const Elements geo     = build_circular_elements(42164.0 * km, 0.0 * deg);
    const Velocity maxDeltaVPerBurn = 0.5 * km / s;

    const ImpulsiveTransfer unlimited = plan_transfer(leo, geo, UNLIMITED_DELTA_V);
    const ImpulsiveTransfer limited   = plan_transfer(leo, geo, maxDeltaVPerBurn);

    EXPECT_GT(limited.get_burns().size(), unlimited.get_burns().size());
    expect_state_on_orbit(limited.get_final_state().in_element_set<astro::Cartesian<astro::frames::primary>>(), geo);
    expect_transfer_consistent(limited);

    // Re-planning costs a little more than the single-shot optimum, but not much
    EXPECT_GE(limited.get_total_delta_v(), unlimited.get_total_delta_v() - DV_TOL);
    EXPECT_LT(limited.get_total_delta_v(), 1.05 * unlimited.get_total_delta_v());

    // Each burn is placed by the rules on the orbit it is applied to: at one of its apsides, or on the intersection
    // of its plane with the target plane
    const Conic targetOrbit = Conic::build_from_state(astro::Cartesian<astro::frames::primary>(geo, mu), mu);
    const auto& burns       = limited.get_burns();
    for (std::size_t ii = 0; ii < burns.size(); ++ii) {
        EXPECT_LE(burns[ii].deltaV.norm(), maxDeltaVPerBurn + DV_TOL) << "burn " << ii;

        const auto& before    = burns[ii].stateBefore;
        const auto rHat       = before.get_position().direction();
        const bool atApsis    = mp_units::abs(before.get_velocity().dot(rHat)) < 1.0e-6 * km / s;
        const bool onNodeLine = mp_units::abs(rHat.dot(targetOrbit.wHat)) < 1.0e-6 * one;
        EXPECT_TRUE(atApsis || onNodeLine) << "burn " << ii;
        if (ii > 0) { EXPECT_GT(burns[ii].epoch - burns[ii - 1].epoch, EPOCH_TOL) << "burn " << ii; }
    }
    EXPECT_TRUE(burns.front().limitedByMaxDeltaV);
    EXPECT_NE(limited.convert_to_trajectory().get_impulses().front().label.find("(limited)"), std::string::npos);
}

TEST_F(ImpulsiveTransferTest, BurnLimitWithPhasingStillArrivesWithTheTarget)
{
    const Elements target           = build_circular_elements(9000.0 * km, 30.0 * deg, 0.0 * deg, 200.0 * deg);
    const Velocity maxDeltaVPerBurn = 0.2 * km / s;
    const TransferOptions options{ .phasing = PhasingOptions{ .targetEpoch = epoch, .maxPhasingRevolutions = 6 } };
    const ImpulsiveTransfer transfer =
        plan_transfer(build_state_on_orbit(build_circular_elements(7000.0 * km, 30.0 * deg)), target, maxDeltaVPerBurn, options);

    for (const auto& burn : transfer.get_burns()) {
        EXPECT_LE(burn.deltaV.norm(), maxDeltaVPerBurn + DV_TOL);
    }

    const astro::State arrival = transfer.get_final_state();
    const astro::Cartesian<astro::frames::primary> targetState(target, mu);
    const Conic targetOrbit    = Conic::build_from_state(targetState, mu);
    const Angle targetAnomaly0 = targetOrbit.compute_true_anomaly_of_direction(targetState.get_position().direction());
    const auto expected        = targetOrbit.compute_state_at_true_anomaly(
        targetOrbit.compute_true_anomaly_after_time(targetAnomaly0, arrival.get_epoch() - epoch)
    );
    EXPECT_LT((arrival.get_position() - expected.get_position()).norm(), 1.0e-3 * km);
    expect_transfer_consistent(transfer);
}

TEST_F(ImpulsiveTransferTest, BurnLimitRejectsInvalidOrInfeasibleRequests)
{
    const astro::State initial = build_state_on_orbit(build_circular_elements(6700.0 * km, 0.0 * deg));

    EXPECT_THROW(plan_transfer(initial, build_circular_elements(8000.0 * km, 0.0 * deg), 0.0 * km / s), std::invalid_argument);

    // Splitting a 90 degree plane change along its delta-v slows the intermediate orbits far below the minimum periapsis
    EXPECT_THROW(
        plan_transfer(initial, build_circular_elements(6700.0 * km, 90.0 * deg), 1.0 * km / s, { .minPeriapsisRadius = 6650.0 * km }),
        std::invalid_argument
    );
}
