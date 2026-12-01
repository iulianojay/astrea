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

#include <array>
#include <numbers>

#include <gtest/gtest.h>

#include <math/operations.hpp>
#include <units/units.hpp>

#include <astro/state/mean_elements/MeanKeplerian.hpp>
#include <astro/state/orbital_elements/Cartesian.hpp>
#include <astro/state/orbital_data_formats/TwoLineElements.hpp>
#include <astro/systems/system_utilities.hpp>

using namespace astrea;
using namespace astro;
using astrea::units::unit_symbols::re;

using namespace mp_units;
using namespace mp_units::non_si;
using namespace mp_units::si;
using si::unit_symbols::deg;
using si::unit_symbols::km;
using si::unit_symbols::rad;
using si::unit_symbols::s;

class TwoLineElementsTest : public testing::Test {
  public:
    TwoLineElementsTest() = default;

    void SetUp() override
    {
        issRawTle = { "ISS (ZARYA)",
                      "1 25544U 98067A   08264.51782528 -.00002182  00000-0 -11606-4 0  2927",
                      "2 25544  51.6416 247.4627 0006703 130.5360 325.0288 15.72125391563537" };
        issTle    = TwoLineElements(issRawTle);
    }

    const Unitless REL_TOL = 1.0e-6;

    std::array<std::string, 3> issRawTle;
    TwoLineElements issTle;
};

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

TEST_F(TwoLineElementsTest, DefaultConstructor) { ASSERT_NO_THROW(TwoLineElements()); }

TEST_F(TwoLineElementsTest, StringConstructorEmpty) { ASSERT_ANY_THROW(TwoLineElements(std::array<std::string, 2>{})); }

TEST_F(TwoLineElementsTest, StringConstructorLinesWrongSize)
{
    std::array<std::string, 2> longTle = {
        "1 25544U 98067A   08264.51782528 -.00002182  00000-0 -11606-4 0  2927 blahblahblah",
        "2 25544  51.6416 247.4627 0006703 130.5360 325.0288 15.72125391563537 blahblahblah"
    };
    ASSERT_ANY_THROW(TwoLineElements{ longTle });

    std::array<std::string, 2> shortTle = { "1 25544U 98067A   08264.51782528 -.00002182  00000-0 -11606-4 0  ",
                                            "2 25544  51.6416 247.4627 0006703 130.5360 325.0288 15.7212539156" };
    ASSERT_ANY_THROW(TwoLineElements{ shortTle });
}

TEST_F(TwoLineElementsTest, StringConstructor)
{
    std::array<std::string, 2> rawTle = { issRawTle[1], issRawTle[2] };

    TwoLineElements tle(rawTle);

    ASSERT_EQ(tle.get_raw_tle()[0], rawTle[0]);
    ASSERT_EQ(tle.get_raw_tle()[1], rawTle[1]);

    ASSERT_EQ(tle.get_1st_line(), rawTle[0]);
    ASSERT_EQ(tle.get_2nd_line(), rawTle[1]);

    ASSERT_EQ(tle.get_catalogue_number(), 25544);
    ASSERT_EQ(tle.get_classification(), "U");
    ASSERT_EQ(tle.get_launch_year(), "98");
    ASSERT_EQ(tle.get_launch_number(), "067");
    ASSERT_EQ(tle.get_launch_piece(), "A");
    ASSERT_EQ(tle.get_epoch(), Date("2008-09-20 12:25:40"));
    ASSERT_TRUE(math::nearly_equal(tle.get_mean_motion_1st_derivative(), MeanMotion1stDer(-0.00002182 * one / pow<2>(day)), REL_TOL));
    ASSERT_TRUE(math::nearly_equal(tle.get_mean_motion_2nd_derivative(), MeanMotion2ndDer(-0.0 * one / pow<3>(day)), REL_TOL));
    ASSERT_TRUE(math::nearly_equal(tle.get_ballistic_coefficient(), BallisticCoefficient(-0.000011606 * one / re), REL_TOL));
    ASSERT_EQ(tle.get_ephemeris_type(), 0);
    ASSERT_EQ(tle.get_element_set_number(), 292);
    ASSERT_EQ(tle.get_check_sum1(), 7);

    ASSERT_TRUE(math::nearly_equal(tle.get_semimajor(), Distance(6730.96068 * km), REL_TOL)); // derived from 15.72125391 rev/day with the two-body relation
    ASSERT_TRUE(math::nearly_equal(tle.get_eccentricity(), Unitless(0.0006703), REL_TOL));
    ASSERT_TRUE(math::nearly_equal(tle.get_inclination(), Angle(51.6416 * deg), REL_TOL));
    ASSERT_TRUE(math::nearly_equal(tle.get_right_ascension(), Angle(247.4627 * deg), REL_TOL));
    ASSERT_TRUE(math::nearly_equal(tle.get_argument_of_perigee(), Angle(130.5360 * deg), REL_TOL));
    ASSERT_TRUE(math::nearly_equal(tle.get_true_anomaly(), Angle(324.9847 * deg), REL_TOL)); // derived

    ASSERT_TRUE(math::nearly_equal(tle.get_mean_motion(), MeanMotion(15.72125391 * one / day), REL_TOL));

    ASSERT_EQ(tle.get_rev_number(), 56353);
    ASSERT_EQ(tle.get_check_sum2(), 7);
}

TEST_F(TwoLineElementsTest, StringConstructor3Line)
{
    const auto rawTle = issRawTle;
    TwoLineElements tle(rawTle);

    ASSERT_EQ(tle.get_name(), rawTle[0]);

    ASSERT_EQ(tle.get_raw_tle()[0], rawTle[1]);
    ASSERT_EQ(tle.get_raw_tle()[1], rawTle[2]);

    ASSERT_EQ(tle.get_1st_line(), rawTle[1]);
    ASSERT_EQ(tle.get_2nd_line(), rawTle[2]);

    ASSERT_EQ(tle.get_catalogue_number(), 25544);
    ASSERT_EQ(tle.get_classification(), "U");
    ASSERT_EQ(tle.get_launch_year(), "98");
    ASSERT_EQ(tle.get_launch_number(), "067");
    ASSERT_EQ(tle.get_launch_piece(), "A");
    ASSERT_EQ(tle.get_epoch(), Date("2008-09-20 12:25:40"));
    ASSERT_TRUE(math::nearly_equal(tle.get_mean_motion_1st_derivative(), MeanMotion1stDer(-0.00002182 * one / pow<2>(day)), REL_TOL));
    ASSERT_TRUE(math::nearly_equal(tle.get_mean_motion_2nd_derivative(), MeanMotion2ndDer(-0.0 * one / pow<3>(day)), REL_TOL));
    ASSERT_TRUE(math::nearly_equal(tle.get_ballistic_coefficient(), BallisticCoefficient(-0.000011606 * one / re), REL_TOL));
    ASSERT_EQ(tle.get_ephemeris_type(), 0);
    ASSERT_EQ(tle.get_element_set_number(), 292);
    ASSERT_EQ(tle.get_check_sum1(), 7);

    ASSERT_TRUE(math::nearly_equal(tle.get_semimajor(), Distance(6730.96068 * km), REL_TOL)); // derived from 15.72125391 rev/day with the two-body relation
    ASSERT_TRUE(math::nearly_equal(tle.get_eccentricity(), Unitless(0.0006703), REL_TOL));
    ASSERT_TRUE(math::nearly_equal(tle.get_inclination(), Angle(51.6416 * deg), REL_TOL));
    ASSERT_TRUE(math::nearly_equal(tle.get_right_ascension(), Angle(247.4627 * deg), REL_TOL));
    ASSERT_TRUE(math::nearly_equal(tle.get_argument_of_perigee(), Angle(130.5360 * deg), REL_TOL));
    ASSERT_TRUE(math::nearly_equal(tle.get_true_anomaly(), Angle(324.9847 * deg), REL_TOL)); // derived

    ASSERT_TRUE(math::nearly_equal(tle.get_mean_motion(), MeanMotion(15.72125391 * one / day), REL_TOL));

    ASSERT_EQ(tle.get_rev_number(), 56353);
    ASSERT_EQ(tle.get_check_sum2(), 7);
}

TEST_F(TwoLineElementsTest, CopyConstructor)
{
    const auto rawTle = issRawTle;
    TwoLineElements tle1(rawTle);
    TwoLineElements tle2(tle1);
    ASSERT_EQ(tle1, tle2);
}

TEST_F(TwoLineElementsTest, MoveConstructor)
{
    const auto rawTle = issRawTle;
    TwoLineElements tle1(rawTle);
    TwoLineElements tle2(std::move(tle1));

    ASSERT_EQ(tle2, issTle);
}

TEST_F(TwoLineElementsTest, CopyAssignment)
{
    const auto rawTle = issRawTle;
    TwoLineElements tle1(rawTle);
    TwoLineElements tle2;
    tle2 = tle1;
    ASSERT_EQ(tle1, tle2);
}

TEST_F(TwoLineElementsTest, MoveAssignment)
{
    const auto rawTle = issRawTle;
    TwoLineElements tle1(rawTle);
    TwoLineElements tle2;
    tle2 = std::move(tle1);
    ASSERT_EQ(tle2, issTle);
}

TEST_F(TwoLineElementsTest, EqualityOperator)
{
    const auto rawTle = issRawTle;
    TwoLineElements tle1(rawTle);
    TwoLineElements tle2(rawTle);
    ASSERT_TRUE(tle1 == tle2);
    ASSERT_FALSE(tle1 != tle2);

    std::array<std::string, 2> rawTleDiff = { "1 25544U 98067A   08264.51782528 -.00002182  00000-0 -11606-4 0  2927",
                                              "2 25544  51.6416 247.4627 0006703 130.5360 325.0288 15.72125391563538" }; // Changed last digit
    TwoLineElements tle3(rawTleDiff);
    ASSERT_FALSE(tle1 == tle3);
    ASSERT_TRUE(tle1 != tle3);
}

TEST_F(TwoLineElementsTest, Stream)
{
    const auto rawTle = issRawTle;
    TwoLineElements tle(rawTle);
    std::stringstream ss;
    ss << tle;
    std::stringstream expected;
    expected << "[" << issRawTle[1] << "\n " << issRawTle[2] << "] (Tle)";
    ASSERT_EQ(ss.str(), expected.str());
}

TEST_F(TwoLineElementsTest, MeanElements)
{
    const auto mean = issTle.get_mean_elements();
    static_assert(decltype(mean)::theory == MeanElementTheory::SGP4);

    // The published revolutions per day is converted to an angular rate, so there is a factor of 2π with respect to get_mean_motion()
    const AngularVelocity expectedMeanMotion = 15.72125391 * astrea::units::unit_symbols::rev / day;
    ASSERT_TRUE(math::nearly_equal(mean.get_mean_motion(), expectedMeanMotion, REL_TOL));
    ASSERT_TRUE(math::nearly_equal(mean.get_eccentricity(), Unitless(0.0006703), REL_TOL));
    ASSERT_TRUE(math::nearly_equal(mean.get_inclination(), Angle(51.6416 * deg), REL_TOL));
    ASSERT_TRUE(math::nearly_equal(mean.get_right_ascension(), Angle(247.4627 * deg), REL_TOL));
    ASSERT_TRUE(math::nearly_equal(mean.get_argument_of_perigee(), Angle(130.5360 * deg), REL_TOL));
    ASSERT_TRUE(math::nearly_equal(mean.get_mean_anomaly(), Angle(325.0288 * deg), REL_TOL));
    ASSERT_TRUE(math::nearly_equal(issTle.get_mean_anomaly(), Angle(325.0288 * deg), REL_TOL));
}

TEST_F(TwoLineElementsTest, MeanElementsConvertToPhysicalSemimajorAxis)
{
    const MeanKeplerian<frames::earth::teme, MeanElementTheory::SGP4> mean(
        issTle.get_mean_elements(), get_mu<planets::Earth>()
    );

    // ISS altitude is ~350 km in this 2008 element set
    ASSERT_GT(mean.get_semimajor(), 6650.0 * km);
    ASSERT_LT(mean.get_semimajor(), 6850.0 * km);
}

TEST_F(TwoLineElementsTest, MeanAnomalyIsCopied)
{
    const TwoLineElements copy(issTle);
    ASSERT_EQ(copy.get_mean_anomaly(), issTle.get_mean_anomaly());
    ASSERT_EQ(copy, issTle);
}

namespace {

struct Sgp4StateReference {
    const char* name;
    std::array<std::string, 2> tle;
    Cartesian<frames::earth::teme> state; //!< The SGP4 position and velocity at the epoch of the TLE, in TEME
};

// Epoch states in the TEME frame from the reference SGP4 implementation.
//   - 00005 is the "TEME example" case of the verification set of D. Vallado, P. Crawford, R. Hujsak, T.S. Kelso,
//     "Revisiting Spacetrack Report #3", AIAA 2006-6753; its t = 0 state is the first line of that set's published
//     output (tcppver.out, distributed with the SGP4-VER.TLE verification TLEs).
//   - The ISS and 06251 ("DELTA 1 DEB" of the same verification set) states are from the python-sgp4 package, version
//     2.27 (https://github.com/brandon-rhodes/python-sgp4), which is Vallado's reference SGP4 implementation, evaluated
//     at the epoch of each TLE.
const Sgp4StateReference SGP4_STATE_REFERENCES[] = {
    { "00005",
      { "1 00005U 58002B   00179.78495062  .00000023  00000-0  28098-4 0  4753",
        "2 00005  34.2682 348.7242 1859667 331.7664  19.3264 10.82419157413667" },
      { 7022.46529266 * km, -1400.08296755 * km, 0.03995155 * km, 1.893841015 * km / s, 6.405893759 * km / s, 4.534807250 * km / s } },
    { "ISS",
      { "1 25544U 98067A   08264.51782528 -.00002182  00000-0 -11606-4 0  2927",
        "2 25544  51.6416 247.4627 0006703 130.5360 325.0288 15.72125391563537" },
      { 4083.902463520656 * km, -993.6319996058096 * km, 5243.603665370765 * km, 2.512837295156162 * km / s, 7.259888524980963 * km / s, -0.5837785365057586 * km / s } },
    { "06251",
      { "1 06251U 62025E   06176.82412014  .00008885  00000-0  12808-3 0  3985",
        "2 06251  58.0579  54.0425 0030035 139.1568 221.1854 15.56387291  6774" },
      { 3988.3102269938663 * km, 5498.966572352187 * km, 0.9005587865923731 * km, -3.290032737938881 * km / s, 2.3576528196347417 * km / s, 6.496623474956849 * km / s } },
};

} // namespace

TEST(TwoLineElementsSgp4Comparison, MeanElementsReproduceReferenceStateToTheAccuracyOfAFirstOrderTheory)
{
    // SGP4's mean elements are Brouwer-type, so the first-order J2 Brouwer map takes them to osculating elements at the
    // epoch. SGP4 uses a simplified short-period model including J3 and J4, so the two don't agree exactly: the
    // comparison is only meant to catch gross errors (the frame, the anomaly, the mean motion, units), which are
    // hundreds to thousands of kilometers, and holds to a few km per Earth radius. It doesn't validate the map itself,
    // which is checked against its own reference in the MeanKeplerian tests.
    const GravParam mu = get_mu<planets::Earth>();

    for (const Sgp4StateReference& reference : SGP4_STATE_REFERENCES) {
        const TwoLineElements tle(reference.tle);
        const auto sgp4Mean = MeanKeplerian<frames::earth::teme, MeanElementTheory::SGP4>(tle.get_mean_elements(), mu);

        const MeanKeplerian<frames::earth::teme, MeanElementTheory::BROUWER> brouwerMean{
            sgp4Mean.get_semimajor(),        sgp4Mean.get_eccentricity(),        sgp4Mean.get_inclination(),
            sgp4Mean.get_right_ascension(),  sgp4Mean.get_argument_of_perigee(), sgp4Mean.get_mean_anomaly()
        };
        const Cartesian<frames::earth::teme> state(Keplerian<frames::earth::teme>(brouwerMean, mu), mu);

        ASSERT_LT((state.get_position() - reference.state.get_position()).norm(), 15.0 * km) << reference.name;
        ASSERT_LT((state.get_velocity() - reference.state.get_velocity()).norm(), 0.01 * km / s) << reference.name;
    }
}

