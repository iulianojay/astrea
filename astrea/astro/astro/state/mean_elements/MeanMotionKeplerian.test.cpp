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

#include <gtest/gtest.h>

#include <sstream>
#include <type_traits>

#include <mp-units/math.h>
#include <mp-units/systems/si.h>
#include <mp-units/systems/si/math.h>

#include <units/units.hpp>

#include <astro/frames.hpp>
#include <astro/state/mean_elements/MeanKeplerian.hpp>
#include <astro/state/mean_elements/MeanMotionKeplerian.hpp>
#include <astro/systems/system_utilities.hpp>

using namespace astrea;
using namespace astro;
using namespace mp_units;
using astrea::units::unit_symbols::rev;
using mp_units::non_si::day;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::m;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;

namespace {

constexpr auto icrf = frames::earth::icrf;
using Sgp4MeanMotion  = MeanMotionKeplerian<icrf, MeanElementTheory::SGP4>;
using Sgp4Mean        = MeanKeplerian<icrf, MeanElementTheory::SGP4>;
using DsstMeanMotion  = MeanMotionKeplerian<icrf, MeanElementTheory::DSST>;
using DsstMean        = MeanKeplerian<icrf, MeanElementTheory::DSST>;
using KozaiMeanMotion = MeanMotionKeplerian<icrf, MeanElementTheory::KOZAI>;

template <typename T, typename U>
concept CanAdd = requires(T a, U b) { a + b; };

static_assert(Sgp4MeanMotion::theory == MeanElementTheory::SGP4);
static_assert(equivalent(Sgp4MeanMotion::frame, icrf));
static_assert(CanAdd<Sgp4MeanMotion, Sgp4MeanMotion>);
static_assert(!CanAdd<Sgp4MeanMotion, KozaiMeanMotion>);
static_assert(!CanAdd<Sgp4MeanMotion, Sgp4Mean>);
// The mean motion relation is only defined for theories that have a convention for it
static_assert(std::is_constructible_v<Sgp4MeanMotion, Sgp4Mean, GravParam>);
static_assert(std::is_constructible_v<Sgp4Mean, Sgp4MeanMotion, GravParam>);
static_assert(!std::is_constructible_v<DsstMeanMotion, DsstMean, GravParam>);
static_assert(!std::is_constructible_v<DsstMean, DsstMeanMotion, GravParam>);

} // namespace

class MeanMotionKeplerianTest : public testing::Test {
  public:
    const GravParam mu = get_mu<icrf.origin>();

    Sgp4Mean mean{ 7000.0 * km, 0.01 * one, 45.0 * deg, 40.0 * deg, 80.0 * deg, 30.0 * deg };
};

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

TEST_F(MeanMotionKeplerianTest, Stream)
{
    const AngularVelocity n = 0.001 * rad / s;
    const Unitless ecc      = 0.01 * one;
    const Angle inc         = 45.0 * deg;
    const Angle raan        = 40.0 * deg;
    const Angle w           = 80.0 * deg;
    const Angle M           = 30.0 * deg;
    const Sgp4MeanMotion elements{ n, ecc, inc, raan, w, M };
    std::stringstream ss;
    ss << elements;
    std::stringstream expected;
    expected << "[" << n << ", " << ecc << ", " << inc << ", " << raan << ", " << w << ", " << M << "] (MeanMotionKeplerian, SGP4)";
    ASSERT_EQ(ss.str(), expected.str());
}

TEST_F(MeanMotionKeplerianTest, MeanMotionIncludesJ2Correction)
{
    const Sgp4MeanMotion elements(mean, mu);

    // The two-body mean motion is off by the first-order J2 term, which is ~3e-4 for this orbit
    const AngularVelocity twoBody = sqrt(mu / pow<3>(mean.get_semimajor())) * (1.0 * rad);
    const Unitless relativeOffset = abs(elements.get_mean_motion() / twoBody - 1.0 * one);
    ASSERT_GT(relativeOffset, 1.0e-4 * one);
    ASSERT_LT(relativeOffset, 1.0e-3 * one);
}

TEST_F(MeanMotionKeplerianTest, PassesThroughRemainingElements)
{
    const Sgp4MeanMotion elements(mean, mu);
    ASSERT_EQ(elements.get_eccentricity(), mean.get_eccentricity());
    ASSERT_EQ(elements.get_inclination(), mean.get_inclination());
    ASSERT_EQ(elements.get_right_ascension(), mean.get_right_ascension());
    ASSERT_EQ(elements.get_argument_of_perigee(), mean.get_argument_of_perigee());
    ASSERT_EQ(elements.get_mean_anomaly(), mean.get_mean_anomaly());
}

TEST_F(MeanMotionKeplerianTest, RoundTrip)
{
    const Sgp4MeanMotion elements(mean, mu);
    const Sgp4Mean back(elements, mu);
    ASSERT_LT(abs(back.get_semimajor() - mean.get_semimajor()), 1.0e-6 * m);
}

TEST_F(MeanMotionKeplerianTest, RoundTripFromMeanMotion)
{
    // A typical LEO TLE mean motion of 15.5 revolutions per day
    const AngularVelocity n = 15.5 * 2.0 * std::numbers::pi * rad / (86400.0 * s);
    const Sgp4MeanMotion elements{ n, 0.001 * one, 51.6 * deg, 10.0 * deg, 20.0 * deg, 30.0 * deg };
    const Sgp4Mean asMean(elements, mu);
    const Sgp4MeanMotion back(asMean, mu);

    ASSERT_GT(asMean.get_semimajor(), 6700.0 * km);
    ASSERT_LT(asMean.get_semimajor(), 6900.0 * km);
    ASSERT_LT(abs(back.get_mean_motion() - n), 1.0e-15 * rad / s);
}

TEST_F(MeanMotionKeplerianTest, NonPositiveMeanMotionThrows)
{
    const Sgp4MeanMotion elements{ 0.0 * rad / s, 0.001 * one, 51.6 * deg, 10.0 * deg, 20.0 * deg, 30.0 * deg };
    ASSERT_THROW(Sgp4Mean(elements, mu), std::invalid_argument);
}

namespace {

struct Sgp4Reference {
    const char* name;
    AngularVelocity meanMotion;
    Unitless eccentricity;
    Angle inclination;
    Angle rightAscension;
    Angle argumentOfPerigee;
    Angle meanAnomaly;
    Distance semimajor; //!< SGP4's semimajor axis after un-Kozai'ing the mean motion
};

// TLE mean elements and the semimajor axis that the reference SGP4 implementation derives from them at initialization
// (Satrec.a, in WGS-72 Earth radii of 6378.135 km, converted to km), from the python-sgp4 package, version 2.27
// (https://github.com/brandon-rhodes/python-sgp4), which is Vallado's reference SGP4 implementation:
// D. Vallado, P. Crawford, R. Hujsak, T.S. Kelso, "Revisiting Spacetrack Report #3", AIAA 2006-6753.
//   - 00005 is the "TEME example" case of that paper's verification set (SGP4-VER.TLE). The same value follows from the
//     initialization equations of F. Hoots and R. Roehrich, "Models for Propagation of NORAD Element Sets", Spacetrack
//     Report #3 (1980): a1 = (ke / n0)^(2/3), delta1 = 3/2 k2 (3 cos^2(i) - 1) / (1 - e^2)^(3/2) / a1^2,
//     a0 = a1 (1 - delta1 / 3 - delta1^2 - 134 / 81 delta1^3), delta0 = delta1 with a0, a0'' = a0 / (1 - delta0).
//   - The ISS element set is the one used in the TwoLineElements tests (epoch 2008-09-20).
//   - 06251 is the "DELTA 1 DEB" near-earth case of the verification set.
const Sgp4Reference SGP4_REFERENCES[] = {
    { "00005", 10.82419157 * rev / day, 0.1859667 * one, 34.2682 * deg, 348.7242 * deg, 331.7664 * deg, 19.3264 * deg, 8635.355832280331 * km },
    { "ISS", 15.72125391 * rev / day, 0.0006703 * one, 51.6416 * deg, 247.4627 * deg, 130.5360 * deg, 325.0288 * deg, 6731.470970158624 * km },
    { "06251", 15.56387291 * rev / day, 0.0030035 * one, 58.0579 * deg, 54.0425 * deg, 139.1568 * deg, 221.1854 * deg, 6775.7411335548095 * km },
};

} // namespace

TEST_F(MeanMotionKeplerianTest, SemimajorAxisMatchesSgp4Initialization)
{
    for (const Sgp4Reference& reference : SGP4_REFERENCES) {
        const Sgp4MeanMotion elements{ reference.meanMotion,        reference.eccentricity,      reference.inclination,
                                       reference.rightAscension,    reference.argumentOfPerigee, reference.meanAnomaly };
        const Sgp4Mean mean(elements, mu);

        // The first-order J2 relation reproduces SGP4's un-Kozai'd semimajor axis to a few meters (the two differ at
        // O(J2^2), and in the values of J2 and the Earth radius)
        const Distance error = abs(mean.get_semimajor() - reference.semimajor);
        ASSERT_LT(error, 20.0 * m) << reference.name;

        // which is far closer than the two-body relation, so the J2 correction to the mean motion is doing its job
        const Distance twoBodySemimajor = pow<1, 3>(mu / pow<2>(elements.get_mean_motion() / (1.0 * rad)));
        ASSERT_LT(50.0 * error, abs(twoBodySemimajor - reference.semimajor)) << reference.name;
    }
}

TEST_F(MeanMotionKeplerianTest, MeanMotionIsTheSecularMeanAnomalyRate)
{
    // The mean motion is defined as the secular rate of the mean anomaly, so it matches the rate of the secular theory
    using BrouwerMean       = MeanKeplerian<icrf, MeanElementTheory::BROUWER>;
    using BrouwerMeanMotion = MeanMotionKeplerian<icrf, MeanElementTheory::BROUWER>;

    const BrouwerMean brouwer{ 7000.0 * km, 0.01 * one, 45.0 * deg, 40.0 * deg, 80.0 * deg, 30.0 * deg };
    const BrouwerMeanMotion meanMotion(brouwer, mu);

    ASSERT_LT(abs(meanMotion.get_mean_motion() - brouwer.get_secular_rates(mu).get_mean_anomaly_rate()), 1.0e-14 * rad / s);
}

