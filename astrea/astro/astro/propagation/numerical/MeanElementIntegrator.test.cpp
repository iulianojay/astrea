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

#include <gtest/gtest.h>

#include <mp-units/math.h>
#include <mp-units/systems/si/math.h>

#include <astro/astro.hpp>

using namespace astrea;
using namespace astrea::astro;

using mp_units::one;
using mp_units::non_si::day;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::m;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;

namespace {

const Date EPOCH = Date(J2000); //!< The epoch every test starts at

/**
 * @brief Express Keplerian elements in DSST equinoctial form
 *
 * @param a Semimajor axis
 * @param e Eccentricity
 * @param i Inclination
 * @param raan Right ascension of the ascending node
 * @param argPerigee Argument of perigee
 * @param meanAnomaly Mean anomaly
 * @return AveragedElements The DSST equinoctial elements
 */
AveragedElements
    build_dsst_elements(const Distance& a, const Unitless& e, const Angle& i, const Angle& raan, const Angle& argPerigee, const Angle& meanAnomaly)
{
    const Angle longitudeOfPerigee = argPerigee + raan;
    const Unitless tanHalfI        = mp_units::si::tan(0.5 * i);
    return AveragedElements(
        a,
        e * mp_units::si::sin(longitudeOfPerigee),
        e * mp_units::si::cos(longitudeOfPerigee),
        tanHalfI * mp_units::si::sin(raan),
        tanHalfI * mp_units::si::cos(raan),
        longitudeOfPerigee + meanAnomaly
    );
}

/**
 * @brief The right ascension rate of DSST elements from their p, q rates
 *
 * @param elements The elements
 * @param rates Their rates
 * @return AngularVelocity d(Omega)/dt
 */
AngularVelocity compute_raan_rate(const AveragedElements& elements, const MeanElementSetPartial& rates)
{
    const Unitless& p = elements.get_p();
    const Unitless& q = elements.get_q();
    return (q * rates.get_p_rate() - p * rates.get_q_rate()) / (p * p + q * q) * rad;
}

/**
 * @brief The longitude-of-perigee rate of DSST elements from their h, k rates
 *
 * @param elements The elements
 * @param rates Their rates
 * @return AngularVelocity d(omega + Omega)/dt
 */
AngularVelocity compute_perigee_longitude_rate(const AveragedElements& elements, const MeanElementSetPartial& rates)
{
    const Unitless& h = elements.get_h();
    const Unitless& k = elements.get_k();
    return (k * rates.get_h_rate() - h * rates.get_k_rate()) / (h * h + k * k) * rad;
}

} // namespace

class MeanElementIntegratorTest : public ::testing::Test {
  public:
    const GravParam mu = get_mu<frames::primary.origin>();
};

TEST_F(MeanElementIntegratorTest, OsculatingDsstCoordinatesMatchKeplerianAndRoundTrip)
{
    // An eccentric, inclined orbit, against the Keplerian route
    const Keplerian<frames::primary> keplerian{ 7200.0 * km, 0.05 * one, 50.0 * deg, 40.0 * deg, 70.0 * deg, 30.0 * deg };
    const AveragedElements expected = build_dsst_elements(
        7200.0 * km, 0.05 * one, 50.0 * deg, 40.0 * deg, 70.0 * deg, convert_true_anomaly_to_mean_anomaly(30.0 * deg, 0.05 * one)
    );
    const OsculatingDsstCoordinates<frames::primary> coordinates(Cartesian<frames::primary>(keplerian, mu), mu);
    EXPECT_NEAR((coordinates.get_semimajor() - expected.get_semimajor()).numerical_value_in(m), 0.0, 1.0e-6);
    EXPECT_NEAR((coordinates.get_h() - expected.get_h()).numerical_value_in(one), 0.0, 1.0e-12);
    EXPECT_NEAR((coordinates.get_k() - expected.get_k()).numerical_value_in(one), 0.0, 1.0e-12);
    EXPECT_NEAR((coordinates.get_p() - expected.get_p()).numerical_value_in(one), 0.0, 1.0e-12);
    EXPECT_NEAR((coordinates.get_q() - expected.get_q()).numerical_value_in(one), 0.0, 1.0e-12);
    EXPECT_NEAR(wrap_to_pm_pi(coordinates.get_mean_longitude() - expected.get_mean_longitude()).numerical_value_in(rad), 0.0, 1.0e-12);

    // Round trips, including the circular equatorial case Keplerian elements cannot represent
    for (const OsculatingDsstCoordinates<frames::primary>& original :
         { coordinates,
           OsculatingDsstCoordinates<frames::primary>(6800.0 * km, 0.0 * one, 0.0 * one, 0.0 * one, 0.0 * one, 1.0 * rad) }) {
        const OsculatingDsstCoordinates<frames::primary> back(Cartesian<frames::primary>(original, mu), mu);
        EXPECT_NEAR((back.get_semimajor() - original.get_semimajor()).numerical_value_in(m), 0.0, 1.0e-6);
        EXPECT_NEAR((back.get_h() - original.get_h()).numerical_value_in(one), 0.0, 1.0e-12);
        EXPECT_NEAR((back.get_k() - original.get_k()).numerical_value_in(one), 0.0, 1.0e-12);
        EXPECT_NEAR((back.get_p() - original.get_p()).numerical_value_in(one), 0.0, 1.0e-12);
        EXPECT_NEAR((back.get_q() - original.get_q()).numerical_value_in(one), 0.0, 1.0e-12);
        EXPECT_NEAR(wrap_to_pm_pi(back.get_mean_longitude() - original.get_mean_longitude()).numerical_value_in(rad), 0.0, 1.0e-12);
    }
}

TEST_F(MeanElementIntegratorTest, AveragedJ2MatchesTheAnalyticSecularRates)
{
    ForceModel forces;
    forces.add<OblatenessForce<planets::Earth, 2, 0>>();
    const NumericallyAveragedEquationsOfMotion eom(forces);
    const Spacecraft spacecraft;
    const Vehicle vehicle(spacecraft);

    const Distance a = 7200.0 * km;
    const Unitless e = 0.02 * one;
    const Angle i    = 60.0 * deg;
    const MeanElementSet set(build_dsst_elements(a, e, i, 40.0 * deg, 70.0 * deg, 0.0 * deg), EPOCH);
    const MeanElementSetPartial rates = eom.compute_rates(set, vehicle);

    // First-order J2 secular rates (the force model's J2 coefficient differs from get_j2 in the sixth digit)
    const Unitless j2                    = get_j2<frames::primary.origin>();
    const Distance radius                = get_equatorial_radius<frames::primary.origin>();
    const Distance semilatus             = a * (1.0 * one - e * e);
    const AngularVelocity n              = mp_units::sqrt(mu / (a * a * a)) * rad;
    const Unitless factor                = j2 * (radius / semilatus) * (radius / semilatus);
    const Unitless cosI                  = mp_units::si::cos(i);
    const AngularVelocity raanRate       = -1.5 * n * factor * cosI;
    const AngularVelocity argPerigeeRate = 0.75 * n * factor * (5.0 * cosI * cosI - 1.0 * one);

    EXPECT_NEAR(rates.get_semimajor_rate().numerical_value_in(m / s), 0.0, 1.0e-9);
    EXPECT_NEAR((compute_raan_rate(set.get_elements(), rates) / raanRate).numerical_value_in(one), 1.0, 1.0e-4);
    EXPECT_NEAR((compute_perigee_longitude_rate(set.get_elements(), rates) / (raanRate + argPerigeeRate)).numerical_value_in(one), 1.0, 1.0e-4);
}

TEST_F(MeanElementIntegratorTest, AveragedInTrackThrustRaisesTheSemimajorAxis)
{
    // Constant in-track thrust on a circular orbit: da/dt = 2 sqrt(a^3 / mu) A
    const Acceleration thrust = 1.0e-4 * m / (s * s);
    const Spacecraft spacecraft;
    const Vehicle vehicle(ProfiledThrustVehicle(
        spacecraft,
        ThrustProfile(
            { ThrustInterval{ .start        = EPOCH - 1.0 * day,
                              .end          = EPOCH + 1.0 * day,
                              .acceleration = thrust,
                              .direction    = Direction<frames::dynamic::ric>{ 0.0 * one, 1.0 * one, 0.0 * one } } }
        )
    ));
    const NumericallyAveragedEquationsOfMotion eom;

    const Distance a = 7000.0 * km;
    const MeanElementSet set(build_dsst_elements(a, 0.0 * one, 30.0 * deg, 10.0 * deg, 0.0 * deg, 0.0 * deg), EPOCH);
    const MeanElementSetPartial rates = eom.compute_rates(set, vehicle);
    const Velocity expected           = 2.0 * mp_units::sqrt(a * a * a / mu) * thrust;
    EXPECT_NEAR((rates.get_semimajor_rate() / expected).numerical_value_in(one), 1.0, 1.0e-6);
    EXPECT_NEAR(rates.get_p_rate().numerical_value_in(one / s), 0.0, 1.0e-15);
    EXPECT_NEAR(rates.get_q_rate().numerical_value_in(one / s), 0.0, 1.0e-15);
}

TEST_F(MeanElementIntegratorTest, IntegratesJ2PrecessionWithLargeSteps)
{
    ForceModel forces;
    forces.add<OblatenessForce<planets::Earth, 2, 0>>();
    MeanElementIntegrator integrator;
    integrator.set_equations_of_motion(NumericallyAveragedEquationsOfMotion(forces));
    const Spacecraft spacecraft;

    const MeanElementSet set0(build_dsst_elements(7000.0 * km, 0.001 * one, 98.0 * deg, 0.0 * deg, 90.0 * deg, 0.0 * deg), EPOCH);
    const MeanElementSetPartial rates0 = NumericallyAveragedEquationsOfMotion(forces).compute_rates(set0, Vehicle(spacecraft));
    const AngularVelocity raanRate = compute_raan_rate(set0.get_elements(), rates0);

    const MeanElementHistory history = integrator.propagate(set0, 30.0 * day, Vehicle(spacecraft));
    const MeanElementSet& final      = history.get_last();
    ASSERT_EQ(final.get_epoch(), EPOCH + 30.0 * day);

    // J2 precession is constant for constant a, e and i, so the node advances linearly
    const AveragedElements& elements = final.get_elements();
    const Angle raan                 = mp_units::si::atan2(elements.get_p(), elements.get_q());
    EXPECT_NEAR(wrap_to_pm_pi(raan - raanRate * (30.0 * day)).numerical_value_in(rad), 0.0, 1.0e-6);
    EXPECT_NEAR((elements.get_semimajor() - 7000.0 * km).numerical_value_in(m), 0.0, 1.0e-3);

    // Averaged dynamics need only a handful of steps, and the history interpolates between them
    EXPECT_LT(history.get_sets().size(), 100u);
    const MeanElementSet middle = history.get_set_at(EPOCH + 15.0 * day);
    const Angle middleRaan      = mp_units::si::atan2(middle.get_elements().get_p(), middle.get_elements().get_q());
    EXPECT_NEAR(wrap_to_pm_pi(middleRaan - raanRate * (15.0 * day)).numerical_value_in(rad), 0.0, 1.0e-6);
}

TEST_F(MeanElementIntegratorTest, AveragedPropagationTracksTheAveragedCowellTrajectory)
{
    ForceModel forces;
    forces.add<OblatenessForce<planets::Earth, 2, 0>>();
    CowellsMethod cowell(forces);
    Integrator integrator;
    integrator.set_equations_of_motion(cowell);
    integrator.set_abs_tol(1.0e-11);
    integrator.set_rel_tol(1.0e-11);
    const Spacecraft spacecraft;
    const Vehicle vehicle(spacecraft);

    // A near-circular sun-synchronous orbit, started from an osculating state
    const Keplerian<frames::primary> elements{ 7000.0 * km, 0.001 * one, 98.0 * deg, 30.0 * deg, 90.0 * deg, 45.0 * deg };
    const State start(Cartesian<frames::primary>(elements, mu), EPOCH);
    const State later = integrator.propagate_no_storage(start, 10.0 * day, vehicle);

    // Mean elements from the flown trajectory at both ends, and averaged propagation between them
    const MeanElementSet meanStart = compute_mean_element_set(start, integrator, vehicle);
    const MeanElementSet meanLater = compute_mean_element_set(later, integrator, vehicle);
    MeanElementIntegrator meanIntegrator;
    meanIntegrator.set_equations_of_motion(NumericallyAveragedEquationsOfMotion(forces));
    const MeanElementSet predicted = meanIntegrator.propagate_no_storage(meanStart, 10.0 * day, vehicle);

    const AveragedElements& actual   = meanLater.get_elements();
    const AveragedElements& estimate = predicted.get_elements();
    const Angle actualRaan           = mp_units::si::atan2(actual.get_p(), actual.get_q());
    const Angle estimatedRaan        = mp_units::si::atan2(estimate.get_p(), estimate.get_q());
    // First-order averaging omits the J2^2 secular terms: a few parts per million of mean motion and about 0.1% of the
    // precession, i.e. ~1e-3 rad of mean longitude and ~1e-4 rad of node over 10 days
    EXPECT_NEAR((estimate.get_semimajor() - actual.get_semimajor()).numerical_value_in(m), 0.0, 5.0);
    EXPECT_NEAR(wrap_to_pm_pi(estimatedRaan - actualRaan).numerical_value_in(rad), 0.0, 5.0e-4);
    EXPECT_NEAR(wrap_to_pm_pi(estimate.get_mean_longitude() - actual.get_mean_longitude()).numerical_value_in(rad), 0.0, 5.0e-3);
}

namespace {

/**
 * @brief The inclination rate of DSST elements from their p, q rates
 *
 * @param elements The elements
 * @param rates Their rates
 * @return AngularVelocity d(i)/dt, from tan(i/2) = sqrt(p^2 + q^2)
 */
AngularVelocity compute_inclination_rate(const AveragedElements& elements, const MeanElementSetPartial& rates)
{
    const Unitless& p      = elements.get_p();
    const Unitless& q      = elements.get_q();
    const Unitless tanHalf = mp_units::sqrt(p * p + q * q);
    return 2.0 / (1.0 * one + tanHalf * tanHalf) * (p * rates.get_p_rate() + q * rates.get_q_rate()) / tanHalf * rad;
}

/**
 * @brief The inclination of DSST elements
 *
 * @param elements The elements
 * @return Angle The inclination
 */
Angle compute_inclination(const AveragedElements& elements)
{
    return 2.0 * mp_units::si::atan(mp_units::sqrt(elements.get_p() * elements.get_p() + elements.get_q() * elements.get_q()));
}

} // namespace

TEST_F(MeanElementIntegratorTest, AveragedNodeArcsTurnThePlane)
{
    // Cross-track arcs of +/-30 deg at the nodes (opposite signs) raise the inclination of a circular orbit at
    // di/dt = 2 A sin(w) / (pi n a) and leave the node in place
    const Acceleration thrust = 1.0e-4 * m / (s * s);
    const Angle halfWidth     = 30.0 * deg;
    const ArcThrustVehicle arcs(
        Spacecraft(),
        { ThrustArc{ .centre       = ArcCentre::ASCENDING_NODE,
                     .halfWidth    = halfWidth,
                     .acceleration = thrust,
                     .direction    = Direction<frames::dynamic::ric>{ 0.0 * one, 0.0 * one, 1.0 * one } },
          ThrustArc{ .centre       = ArcCentre::DESCENDING_NODE,
                     .halfWidth    = halfWidth,
                     .acceleration = thrust,
                     .direction    = Direction<frames::dynamic::ric>{ 0.0 * one, 0.0 * one, -1.0 * one } } }
    );
    const Distance a = 7000.0 * km;
    const MeanElementSet set(build_dsst_elements(a, 0.0 * one, 50.0 * deg, 20.0 * deg, 0.0 * deg, 0.0 * deg), EPOCH);
    const MeanElementSetPartial rates = NumericallyAveragedEquationsOfMotion().compute_rates(set, Vehicle(arcs));

    const auto meanMotion = mp_units::sqrt(mu / (a * a * a));
    const AngularVelocity expected = 2.0 * thrust * mp_units::si::sin(halfWidth) / (std::numbers::pi * meanMotion * a) * rad;
    EXPECT_NEAR((compute_inclination_rate(set.get_elements(), rates) / expected).numerical_value_in(one), 1.0, 1.0e-6);
    EXPECT_NEAR((compute_raan_rate(set.get_elements(), rates) / expected).numerical_value_in(one), 0.0, 1.0e-6);
    EXPECT_NEAR(rates.get_semimajor_rate().numerical_value_in(m / s), 0.0, 1.0e-9);
}

TEST_F(MeanElementIntegratorTest, AveragedInTrackArcScalesWithItsWidth)
{
    // A single in-track arc of half-width w raises a circular orbit at 2 sqrt(a^3 / mu) A w / pi
    const Acceleration thrust = 1.0e-4 * m / (s * s);
    const Angle halfWidth     = 45.0 * deg;
    const ArcThrustVehicle arcs(
        Spacecraft(),
        { ThrustArc{ .centre       = ArcCentre::NORTH_ANTINODE,
                     .halfWidth    = halfWidth,
                     .acceleration = thrust,
                     .direction    = Direction<frames::dynamic::ric>{ 0.0 * one, 1.0 * one, 0.0 * one } } }
    );
    const Distance a = 7000.0 * km;
    const MeanElementSet set(build_dsst_elements(a, 0.0 * one, 50.0 * deg, 20.0 * deg, 0.0 * deg, 0.0 * deg), EPOCH);
    const MeanElementSetPartial rates = NumericallyAveragedEquationsOfMotion().compute_rates(set, Vehicle(arcs));

    const Velocity expected = 2.0 * mp_units::sqrt(a * a * a / mu) * thrust * (halfWidth / (std::numbers::pi * rad));
    EXPECT_NEAR((rates.get_semimajor_rate() / expected).numerical_value_in(one), 1.0, 1.0e-6);
}

TEST_F(MeanElementIntegratorTest, AveragedArcThrustMatchesTheFlownArcs)
{
    // Fly node arcs for a day with the full integrator, and compare the mean inclination change with averaged propagation
    const ArcThrustVehicle arcs(
        Spacecraft(),
        { ThrustArc{ .centre       = ArcCentre::ASCENDING_NODE,
                     .halfWidth    = 30.0 * deg,
                     .acceleration = 1.0e-4 * m / (s * s),
                     .direction    = Direction<frames::dynamic::ric>{ 0.0 * one, 0.0 * one, 1.0 * one } },
          ThrustArc{ .centre       = ArcCentre::DESCENDING_NODE,
                     .halfWidth    = 30.0 * deg,
                     .acceleration = 1.0e-4 * m / (s * s),
                     .direction    = Direction<frames::dynamic::ric>{ 0.0 * one, 0.0 * one, -1.0 * one } } }
    );
    const Vehicle vehicle(arcs);
    TwoBody twoBody;
    Integrator integrator;
    integrator.set_equations_of_motion(twoBody);
    integrator.set_abs_tol(1.0e-11);
    integrator.set_rel_tol(1.0e-11);

    const Keplerian<frames::primary> elements{ 7000.0 * km, 0.0 * one, 50.0 * deg, 20.0 * deg, 0.0 * deg, 10.0 * deg };
    const State start(Cartesian<frames::primary>(elements, mu), EPOCH);
    const State later = integrator.propagate_no_storage(start, 1.0 * day, vehicle);

    const MeanElementSet meanStart = compute_mean_element_set(start, integrator, vehicle);
    const MeanElementSet meanLater = compute_mean_element_set(later, integrator, vehicle);
    MeanElementIntegrator meanIntegrator;
    meanIntegrator.set_equations_of_motion(NumericallyAveragedEquationsOfMotion());
    const MeanElementSet predicted = meanIntegrator.propagate_no_storage(meanStart, 1.0 * day, vehicle);

    const Angle flownChange = compute_inclination(meanLater.get_elements()) - compute_inclination(meanStart.get_elements());
    const Angle predictedChange = compute_inclination(predicted.get_elements()) - compute_inclination(meanStart.get_elements());
    EXPECT_NEAR((predictedChange / flownChange).numerical_value_in(one), 1.0, 1.0e-4);
    EXPECT_NEAR((predicted.get_elements().get_semimajor() - meanLater.get_elements().get_semimajor()).numerical_value_in(m), 0.0, 0.1);
}
