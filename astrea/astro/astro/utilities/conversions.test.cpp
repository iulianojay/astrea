/*
 * The GNU Lesser General Public License (LGPL)
 *
 * Copyright (c) 2025-2026 Jay Iuliano
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 */

#include <random>
#include <stdexcept>

#include <gtest/gtest.h>
#include <mp-units/math.h>
#include <mp-units/random.h>
#include <mp-units/systems/si.h>
#include <mp-units/systems/si/math.h>

#include <math/operations.hpp>
#include <units/units.hpp>

#include <astro/state/angular_elements/Geodetic.hpp>
#include <astro/state/orbital_elements/OrbitalElements.hpp>
#include <astro/systems/system_utilities.hpp>
#include <astro/utilities/conversions.hpp>
#include <tests/utilities/comparisons.hpp>

using namespace astrea;
using namespace astro;
using namespace mp_units;
using mp_units::si::cos;
using mp_units::si::sin;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;

static const Angle PI     = std::numbers::pi * rad;
static const Angle TWO_PI = 2.0 * std::numbers::pi * rad;

class ConversionTest : public testing::Test {
  public:
    // Test Options
    const int nConversion  = 1e3;
    const int nElements    = 1e2;
    const Unitless REL_TOL = 1e-4 * one;
    const Unitless TIGHT_TOL = 1e-12 * one;

    ConversionTest() :
        rng(rd()),
        semimajorDist(6380.0 * km, 40000.0 * km),
        eccDist(0.0 * one, 0.99 * one),
        incDist(0.0 * rad, PI),
        raanDist(0.0 * rad, TWO_PI),
        wDist(0.0 * rad, TWO_PI),
        thetaDist(0.0 * rad, TWO_PI)
    {
    }

    void SetUp() override
    {
        const Distance R   = 10000.0 * km;
        const GravParam mu = get_mu<frames::primary.origin>();
        const Velocity V   = sqrt(mu / R);

        _keplExp = Keplerian<frames::primary>(R, 0.0 * one, 0.0 * rad, 0.0 * rad, 0.0 * rad, 0.0 * rad);
        _cartExp = Cartesian<frames::primary>(R, 0.0 * km, 0.0 * km, 0.0 * km / s, V, 0.0 * km / s);
        _equiExp = Equinoctial<frames::primary>(R, 0.0 * one, 0.0 * one, 0.0 * one, 0.0 * one, 0.0 * rad);

        _eciExp  = Cartesian<frames::primary>(R, 0.0 * km, 0.0 * km, 0.0 * km / s, V, 0.0 * km / s);
        _ecefExp = Cartesian<frames::primary>(R, 0.0 * km, 0.0 * km, 0.0 * km / s, V, 0.0 * km / s);

        // Hard code vallado values to ensure tests pass
        requatorial = 6378.1363 * km;
        rPolar      = 6356.751 * km;
    }

    // Expected values
    OrbitalElements _cartExp;
    OrbitalElements _keplExp;
    OrbitalElements _equiExp;

    OrbitalElements _eciExp;
    OrbitalElements _ecefExp;

    // Setup
    Date epoch;
    GravParam mu = get_mu<frames::primary.origin>();
    Distance requatorial;
    Distance rPolar;

    std::random_device rd;
    std::default_random_engine rng;
    mp_units::utility::uniform_real_distribution<Distance> semimajorDist;
    mp_units::utility::uniform_real_distribution<Unitless> eccDist;
    mp_units::utility::uniform_real_distribution<Angle> incDist;
    mp_units::utility::uniform_real_distribution<Angle> raanDist;
    mp_units::utility::uniform_real_distribution<Angle> wDist;
    mp_units::utility::uniform_real_distribution<Angle> thetaDist;

    template <typename T>
    OrbitalElements random_elements()
    {
        Keplerian<T::frame> elements(semimajorDist(rng), eccDist(rng), incDist(rng), raanDist(rng), wDist(rng), thetaDist(rng));
        return OrbitalElements(T(elements, mu));
    }
};


int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}


TEST_F(ConversionTest, KeplerianToCartesian)
{
    OrbitalElements elements = _keplExp;
    elements.convert_to_set<Cartesian<frames::earth::icrf>>(epoch, mu);
    ASSERT_NO_FATAL_FAILURE(ASSERT_TRUE(nearly_equal(elements, _cartExp, false, REL_TOL)));
}
TEST_F(ConversionTest, CartesianToKeplerian)
{
    OrbitalElements elements = _cartExp;
    elements.convert_to_set<Keplerian<frames::earth::icrf>>(epoch, mu);
    ASSERT_NO_FATAL_FAILURE(ASSERT_TRUE(nearly_equal(elements, _keplExp, false, REL_TOL)));
}
TEST_F(ConversionTest, CartesianKeplerianCycle)
{
    for (int ii = 0; ii < nElements; ii++) {
        const auto originalElements = random_elements<Keplerian<frames::earth::icrf>>();
        auto elements               = originalElements;
        for (int jj = 0; jj < nConversion; jj++) {
            // Convert to Cartesian
            elements.convert_to_set<Cartesian<frames::earth::icrf>>(epoch, mu);

            // Convert back
            elements.convert_to_set<Keplerian<frames::earth::icrf>>(epoch, mu);

            // Compare
            ASSERT_NO_FATAL_FAILURE(ASSERT_TRUE(nearly_equal(elements, originalElements, false, REL_TOL)));
        }
    }
    SUCCEED();
}

TEST_F(ConversionTest, EquinoctialToCartesian)
{
    OrbitalElements elements = _equiExp;
    elements.convert_to_set<Cartesian<frames::earth::icrf>>(epoch, mu);
    ASSERT_NO_FATAL_FAILURE(ASSERT_TRUE(nearly_equal(elements, _cartExp, false, REL_TOL)));
}
TEST_F(ConversionTest, CartesianToEquinoctial)
{
    OrbitalElements elements = _cartExp;
    elements.convert_to_set<Equinoctial<frames::earth::icrf>>(epoch, mu);
    ASSERT_NO_FATAL_FAILURE(ASSERT_TRUE(nearly_equal(elements, _equiExp, false, REL_TOL)));
}
TEST_F(ConversionTest, CartesianEquinoctialCycle)
{
    for (int ii = 0; ii < nElements; ii++) {
        const auto originalElements = random_elements<Equinoctial<frames::earth::icrf>>();
        auto elements               = originalElements;
        for (int jj = 0; jj < nConversion; jj++) {
            // Convert to Cartesian
            elements.convert_to_set<Cartesian<frames::earth::icrf>>(epoch, mu);

            // Convert back
            elements.convert_to_set<Equinoctial<frames::earth::icrf>>(epoch, mu);

            // Compare
            ASSERT_NO_FATAL_FAILURE(ASSERT_TRUE(nearly_equal(elements, originalElements, false, REL_TOL)));
        }
    }
    SUCCEED();
}

TEST_F(ConversionTest, KeplerianToEquinoctial)
{
    OrbitalElements elements = _keplExp;
    elements.convert_to_set<Equinoctial<frames::earth::icrf>>(epoch, mu);
    ASSERT_NO_FATAL_FAILURE(ASSERT_TRUE(nearly_equal(elements, _equiExp, false, REL_TOL)));
}
TEST_F(ConversionTest, EquinoctialToKeplerian)
{
    OrbitalElements elements = _equiExp;
    elements.convert_to_set<Keplerian<frames::earth::icrf>>(epoch, mu);
    ASSERT_NO_FATAL_FAILURE(ASSERT_TRUE(nearly_equal(elements, _keplExp, false, REL_TOL)));
}
TEST_F(ConversionTest, EquinoctialKeplerianCycle)
{
    for (int ii = 0; ii < nElements; ii++) {
        const auto originalElements = random_elements<Keplerian<frames::earth::icrf>>();
        auto elements               = originalElements;
        for (int jj = 0; jj < nConversion; jj++) {
            // Convert to Equinoctial
            elements.convert_to_set<Equinoctial<frames::earth::icrf>>(epoch, mu);

            // Convert back
            elements.convert_to_set<Keplerian<frames::earth::icrf>>(epoch, mu);

            // Compare
            ASSERT_NO_FATAL_FAILURE(ASSERT_TRUE(nearly_equal(elements, originalElements, false, REL_TOL)));
        }
    }
    SUCCEED();
}

TEST_F(ConversionTest, EcefToLla)
{
    // Vallado ex. 3-3
    const RadiusVector<frames::earth::earth_fixed> rEcef = { 6524.834 * km, 6862.875 * km, 6448.296 * km };

    const auto [lat, lon, alt] = Geodetic<planets::Earth>::from_body_fixed(rEcef);

    ASSERT_TRUE(math::nearly_equal(lat, Angle(34.3529 * deg), REL_TOL));
    ASSERT_TRUE(math::nearly_equal(lon, Angle(46.4464 * deg), REL_TOL));
    ASSERT_TRUE(math::nearly_equal(alt, Distance(5085.22 * km), REL_TOL));
}
TEST_F(ConversionTest, LlaToEcef)
{
    // Vallado ex. 3-3
    const Angle lat    = 34.3529 * deg;
    const Angle lon    = 46.4464 * deg;
    const Distance alt = 5085.22 * km;

    const auto rEcef = Geodetic<planets::Earth>::to_body_fixed<frames::earth::earth_fixed>(lat, lon, alt);

    // I have no idea why these are not the same
    ASSERT_TRUE(math::nearly_equal(rEcef[0], Distance(6524.834 * km), REL_TOL));
    ASSERT_TRUE(math::nearly_equal(rEcef[1], Distance(6862.875 * km), REL_TOL));
    ASSERT_TRUE(math::nearly_equal(rEcef[2], Distance(6448.296 * km), REL_TOL));
}
// TEST_F(ConversionTest, EcefLlaCycle)
// {
//     for (int ii = 0; ii < nElements; ii++) {
//         const auto originalElements = random_elements<Keplerian<frames::earth::icrf>> ();
//         auto elements               = originalElements;
//         for (int jj = 0; jj < nConversion; jj++) {
//             // Convert to Equinoctial
//             elements.convert_to_set<Equinoctial<frames::earth::icrf>> (mu);

//             // Convert back
//             elements.convert_to_set<Keplerian<frames::earth::icrf>> (mu);

//             // Compare
//             ASSERT_NO_FATAL_FAILURE(ASSERT_TRUE(nearly_equal(elements, originalElements, false, REL_TOL));
//         }
//     }
//     SUCCEED();
// }

// TEST_F(ConversionTest, EciToEcef)
// {
//     OrbitalElements elements = _eciExp;
//     elements.convert_to_set<Equinoctial<frames::earth::icrf>> (mu);
//     ASSERT_NO_FATAL_FAILURE(ASSERT_TRUE(nearly_equal(elements, _ecefExp, false, REL_TOL));
// }
// TEST_F(ConversionTest, EcefToEci)
// {
//     OrbitalElements elements = _ecefExp;
//     elements.convert_to_set<Keplerian<frames::earth::icrf>> (mu);
//     ASSERT_NO_FATAL_FAILURE(ASSERT_TRUE(nearly_equal(elements, _eciExp, false, REL_TOL));
// }
// TEST_F(ConversionTest, EciEcefCycle)
// {
//     for (int ii = 0; ii < nElements; ii++) {
//         const auto originalElements = random_elements<Keplerian<frames::earth::icrf>> ();
//         auto elements               = originalElements;
//         for (int jj = 0; jj < nConversion; jj++) {
//             // Convert to Equinoctial
//             elements.convert_to_set<Equinoctial<frames::earth::icrf>> (mu);

//             // Convert back
//             elements.convert_to_set<Keplerian<frames::earth::icrf>> (mu);

//             // Compare
//             ASSERT_NO_FATAL_FAILURE(ASSERT_TRUE(nearly_equal(elements, originalElements, false, REL_TOL));
//         }
//     }
//     SUCCEED();
// }

TEST_F(ConversionTest, ConvertMeanAnomalyToTrueAnomaly)
{
    // Test for circular orbit (ecc = 0)
    Angle ma     = thetaDist(rng);
    Unitless ecc = 0.0 * one;
    Angle ta     = convert_mean_anomaly_to_true_anomaly(ma, ecc);
    ASSERT_TRUE(math::nearly_equal(ta, ma, REL_TOL));

    // Test for elliptical orbit (ecc > 0)
    ma  = 0.5 * rad;
    ecc = 0.5 * one;
    ta  = convert_mean_anomaly_to_true_anomaly(ma, ecc);

    ASSERT_TRUE(math::nearly_equal(ta, 1.3781106970624375 * rad, TIGHT_TOL));
}

TEST_F(ConversionTest, ConvertTrueAnomalyToMeanAnomaly)
{
    // Test for circular orbit (ecc = 0)
    Angle ta     = thetaDist(rng);
    Unitless ecc = 0.0 * one;
    Angle ma     = convert_true_anomaly_to_mean_anomaly(ta, ecc);
    ASSERT_TRUE(math::nearly_equal(ma, ta, REL_TOL));

    // Test for elliptical orbit (ecc > 0)
    ta  = 0.5 * rad;
    ecc = 0.5 * one;
    ma  = convert_true_anomaly_to_mean_anomaly(ta, ecc);

    ASSERT_TRUE(math::nearly_equal(ma, 0.14844898408754711 * rad, TIGHT_TOL));
}

TEST_F(ConversionTest, ConvertMeanAnomalyToEccentricAnomaly)
{
    // Test for circular orbit (ecc = 0)
    Angle ma     = thetaDist(rng);
    Unitless ecc = 0.0 * one;
    Angle ea     = convert_mean_anomaly_to_eccentric_anomaly(ma, ecc);
    ASSERT_TRUE(math::nearly_equal(ea, ma, REL_TOL));

    // Test for elliptical orbit (ecc > 0)
    ma  = 0.5 * rad;
    ecc = 0.5 * one;
    ea  = convert_mean_anomaly_to_eccentric_anomaly(ma, ecc);

    ASSERT_TRUE(math::nearly_equal(ea, 0.8878622115708661 * rad, TIGHT_TOL));
}

TEST_F(ConversionTest, ConvertEccentricAnomalyToMeanAnomaly)
{
    // Test for circular orbit (ecc = 0)
    Angle ea     = thetaDist(rng);
    Unitless ecc = 0.0 * one;
    Angle ma     = convert_eccentric_anomaly_to_mean_anomaly(ea, ecc);
    ASSERT_TRUE(math::nearly_equal(ma, ea, REL_TOL));

    // Test for elliptical orbit (ecc > 0)
    ea  = 0.5 * rad;
    ecc = 0.5 * one;
    ma  = convert_eccentric_anomaly_to_mean_anomaly(ea, ecc);

    ASSERT_TRUE(math::nearly_equal(ma, 0.260287 * rad, REL_TOL));
}

TEST_F(ConversionTest, AnomalyConversionsAreExactForElliptic)
{
    for (const double e : { 0.0, 0.01, 0.3, 0.7, 0.9, 0.99, 0.999 }) {
        const Unitless ecc = e * one;
        for (const double m : { -7.0, -3.0, -0.5, 0.0, 0.1, 1.0, 3.1, 3.2, 6.0, 10.0 }) {
            const Angle ma = m * rad;
            const Angle ea = convert_mean_anomaly_to_eccentric_anomaly(ma, ecc);
            const Angle ta = convert_mean_anomaly_to_true_anomaly(ma, ecc);

            // Kepler's equation holds to machine precision
            ASSERT_LT(abs(ea - ecc * sin(ea) * rad - ma), 1.0e-12 * rad) << "e = " << e << ", M = " << m;

            // The radius is the same whether it is expressed with the eccentric or the true anomaly:
            // r / a = 1 - e cos(E) = (1 - e^2) / (1 + e cos(nu))
            ASSERT_LT(abs((1.0 * one - ecc * cos(ea)) * (1.0 * one + ecc * cos(ta)) - (1.0 * one - ecc * ecc)), 1.0e-12 * one)
                << "e = " << e << ", M = " << m;

            // And back again
            ASSERT_LT(abs(convert_true_anomaly_to_mean_anomaly(ta, ecc) - ma), 1.0e-12 * rad) << "e = " << e << ", M = " << m;
            ASSERT_LT(abs(convert_eccentric_anomaly_to_mean_anomaly(ea, ecc) - ma), 1.0e-12 * rad) << "e = " << e << ", M = " << m;
        }
    }
}

TEST_F(ConversionTest, AnomalyConversionsKeepTheRevolutionCount)
{
    // A true anomaly is never more than ~2e (plus higher orders) from its mean anomaly, so a wrapped result would be
    // several revolutions away
    const Unitless ecc = 0.3 * one;
    for (const double m : { -9.0, -4.0, 4.0, 9.0, 12.0 }) {
        const Angle ma = m * rad;
        ASSERT_LT(abs(convert_mean_anomaly_to_true_anomaly(ma, ecc) - ma), 1.0 * rad);
        ASSERT_LT(abs(convert_true_anomaly_to_mean_anomaly(ma, ecc) - ma), 1.0 * rad);
        ASSERT_LT(abs(convert_mean_anomaly_to_eccentric_anomaly(ma, ecc) - ma), 1.0 * rad);
    }
}

TEST_F(ConversionTest, AnomalyConversionsAtHighEccentricity)
{
    // The old series expansions were off by radians here
    const Angle ta = convert_mean_anomaly_to_true_anomaly(0.1 * rad, 0.9 * one);
    ASSERT_LT(abs(ta - 1.9160557773451998 * rad), 1.0e-12 * rad);
    ASSERT_LT(abs(convert_mean_anomaly_to_eccentric_anomaly(0.1 * rad, 0.9 * one) - 0.6308435275631538 * rad), 1.0e-12 * rad);
}

TEST_F(ConversionTest, AnomalyConversionsForHyperbolicOrbits)
{
    const Unitless ecc = 1.5 * one;

    // The mean anomaly is the mean hyperbolic anomaly, N = e sinh(H) - H
    const Angle ta = convert_mean_anomaly_to_true_anomaly(1.0 * rad, ecc);
    ASSERT_LT(abs(ta - 1.7271960073879091 * rad), 1.0e-12 * rad);
    ASSERT_LT(abs(convert_true_anomaly_to_mean_anomaly(ta, ecc) - 1.0 * rad), 1.0e-12 * rad);

    // Inbound legs mirror outbound legs
    ASSERT_LT(abs(convert_mean_anomaly_to_true_anomaly(-1.0 * rad, ecc) + 1.7271960073879091 * rad), 1.0e-12 * rad);

    // The true anomaly can't exceed the asymptote, acos(-1 / e) = 131.8 degrees
    ASSERT_THROW(convert_true_anomaly_to_mean_anomaly(140.0 * deg, ecc), std::domain_error);
    ASSERT_NO_THROW(convert_true_anomaly_to_mean_anomaly(130.0 * deg, ecc));
}

TEST_F(ConversionTest, AnomalyConversionsRejectInvalidEccentricities)
{
    ASSERT_THROW(convert_mean_anomaly_to_true_anomaly(1.0 * rad, 1.0 * one), std::domain_error);
    ASSERT_THROW(convert_true_anomaly_to_mean_anomaly(1.0 * rad, 1.0 * one), std::domain_error);
    ASSERT_THROW(convert_mean_anomaly_to_true_anomaly(1.0 * rad, -0.1 * one), std::domain_error);

    // The eccentric anomaly is an elliptic concept
    ASSERT_THROW(convert_mean_anomaly_to_eccentric_anomaly(1.0 * rad, 1.2 * one), std::domain_error);
    ASSERT_THROW(convert_eccentric_anomaly_to_mean_anomaly(1.0 * rad, 1.2 * one), std::domain_error);
}

TEST_F(ConversionTest, KeplerRootsMatchHighPrecisionReferences)
{
    // Roots of Kepler's equation, E - e sin(E) = M, from the Basilisk unit test test_M2E_convergence
    // (src/tests/test_orbitalMotion.py, https://github.com/AVSLab/basilisk, ISC licence). Basilisk computes them by
    // 90-digit Decimal bisection of the exact binary64 inputs, so they are the correctly rounded roots. They include
    // eccentricities close to one, where plain Newton iteration from E = M diverges.
    struct Root {
        double meanAnomaly;
        double eccentricity;
        double eccentricAnomaly;
    };
    for (const Root& root : { Root{ 0.3, 0.999, 1.247126572242462 },
                              Root{ 0.1, 0.9999, 0.8535302901646385 },
                              Root{ 0.10008, 0.99, 0.8319005379955369 } }) {
        for (const double sign : { -1.0, 1.0 }) {
            const Angle computed = convert_mean_anomaly_to_eccentric_anomaly(sign * root.meanAnomaly * rad, root.eccentricity * one);
            const Angle expected = sign * root.eccentricAnomaly * rad;
            ASSERT_LT(abs(computed - expected), 1.0e-13 * abs(expected)) << "M = " << sign * root.meanAnomaly << ", e = " << root.eccentricity;
        }
    }
}

TEST_F(ConversionTest, TrueAnomalyToMeanAnomalyMatchesPublishedMeanLongitude)
{
    // The Basilisk unit test for clElem2eqElem (src/tests/test_orbitalMotion.py) converts the classical elements
    // a = 1000 km, e = 0.2, i = 0.2 rad, Omega = 0.15 rad, omega = 0.5 rad, f = 0.2 rad to equinoctial elements, and
    // publishes the mean longitude l = Omega + omega + M = 0.78093005232114087732 rad. That fixes M for f = 0.2 rad.
    const Angle publishedMeanLongitude = 0.78093005232114087732 * rad;
    const Angle publishedMeanAnomaly   = publishedMeanLongitude - (0.15 + 0.5) * rad;

    ASSERT_LT(abs(convert_true_anomaly_to_mean_anomaly(0.2 * rad, 0.2 * one) - publishedMeanAnomaly), 1.0e-14 * rad);
    ASSERT_LT(abs(convert_mean_anomaly_to_true_anomaly(publishedMeanAnomaly, 0.2 * one) - 0.2 * rad), 1.0e-14 * rad);
}

TEST_F(ConversionTest, HyperbolicAnomalyMatchesHighPrecisionReferences)
{
    // The mean hyperbolic anomaly N and the hyperbolic anomaly H, with N = e sinh(H) - H, are tabulated in the Basilisk
    // unit test test_N2H_convergence (src/tests/test_orbitalMotion.py; 90-digit Decimal references): for e = 1.5,
    // N = 250 gives H = 5.832212476255278 and N = 1000 gives H = 7.202614705676229. The true anomaly follows from
    // tan(nu / 2) = sqrt((e + 1) / (e - 1)) tanh(H / 2) (Wikipedia, "Hyperbolic trajectory", relating the true anomaly
    // and the hyperbolic anomaly, citing M. Peet, "Spacecraft Dynamics and Control", ASU MAE 462, Lecture 5), evaluated
    // here from those references with independent double precision arithmetic.
    const Unitless ecc = 1.5 * one;
    ASSERT_LT(abs(convert_mean_anomaly_to_true_anomaly(250.0 * rad, ecc) - 2.2961452853080924 * rad), 1.0e-12 * rad);
    ASSERT_LT(abs(convert_mean_anomaly_to_true_anomaly(1000.0 * rad, ecc) - 2.2994133936211174 * rad), 1.0e-12 * rad);
    ASSERT_LT(abs(convert_mean_anomaly_to_true_anomaly(-250.0 * rad, ecc) + 2.2961452853080924 * rad), 1.0e-12 * rad);
}

TEST_F(ConversionTest, SanitizeAngle)
{
    // Test angle within [0, 2pi]
    Angle ang       = 1.0 * rad;
    Angle sanitized = wrap_angle(ang);
    ASSERT_TRUE(math::nearly_equal(sanitized, ang, REL_TOL)) << "Expected: " << ang << ", actual: " << sanitized;

    // Test negative angle
    ang       = -1.0 * rad;
    sanitized = wrap_angle(ang);
    ASSERT_TRUE(math::nearly_equal(sanitized, ang + TWO_PI, REL_TOL)) << "Expected: " << ang + TWO_PI << ", actual: " << sanitized;

    // Test angle greater than 2pi
    ang       = 7.0 * rad;
    sanitized = wrap_angle(ang);
    ASSERT_TRUE(math::nearly_equal(sanitized, ang - TWO_PI, REL_TOL)) << "Expected: " << ang - TWO_PI << ", actual: " << sanitized;
}
