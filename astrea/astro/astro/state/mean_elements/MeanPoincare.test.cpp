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
#include <astro/state/mean_elements/MeanDelaunay.hpp>
#include <astro/state/mean_elements/MeanKeplerian.hpp>
#include <astro/state/mean_elements/MeanPoincare.hpp>
#include <astro/systems/system_utilities.hpp>

using namespace astrea;
using namespace astro;
using namespace mp_units;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::rad;

namespace {

constexpr auto icrf = frames::earth::icrf;
using BrouwerPoincare = MeanPoincare<icrf, MeanElementTheory::BROUWER>;
using KozaiPoincare   = MeanPoincare<icrf, MeanElementTheory::KOZAI>;
using BrouwerMean     = MeanKeplerian<icrf, MeanElementTheory::BROUWER>;
using BrouwerDelaunay = MeanDelaunay<icrf, MeanElementTheory::BROUWER>;

template <typename T, typename U>
concept CanAdd = requires(T a, U b) { a + b; };

static_assert(BrouwerPoincare::theory == MeanElementTheory::BROUWER);
static_assert(CanAdd<BrouwerPoincare, BrouwerPoincare>);
static_assert(!CanAdd<BrouwerPoincare, KozaiPoincare>);
static_assert(!CanAdd<BrouwerPoincare, BrouwerMean>);
static_assert(std::is_constructible_v<BrouwerPoincare, BrouwerMean, GravParam>);
static_assert(std::is_constructible_v<BrouwerMean, BrouwerPoincare, GravParam>);

} // namespace

class MeanPoincareTest : public testing::Test {
  public:
    const GravParam mu = get_mu<icrf.origin>();

    BrouwerMean mean{ 7000.0 * km, 0.01 * one, 45.0 * deg, 40.0 * deg, 80.0 * deg, 30.0 * deg };
};

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

TEST_F(MeanPoincareTest, Stream)
{
    const BrouwerPoincare elements(mean, mu);
    std::stringstream ss;
    ss << elements;
    std::stringstream expected;
    expected << "[" << elements.get_lambda_momentum() << ", " << elements.get_mean_longitude() << ", " << elements.get_xi() << ", "
             << elements.get_eta() << ", " << elements.get_p() << ", " << elements.get_q() << "] (MeanPoincare, Brouwer)";
    ASSERT_EQ(ss.str(), expected.str());
}

TEST_F(MeanPoincareTest, FromMeanKeplerianMatchesDefinition)
{
    const BrouwerPoincare elements(mean, mu);
    const BrouwerDelaunay delaunay(mean, mu);

    // xi^2 + eta^2 = 2 (L - G) and p^2 + q^2 = 2 (G - H)
    ASSERT_LT(abs(elements.get_xi() * elements.get_xi() + elements.get_eta() * elements.get_eta() - 2.0 * (delaunay.get_L() - delaunay.get_G())),
              1.0e-9 * km * km / si::second);
    ASSERT_LT(abs(elements.get_p() * elements.get_p() + elements.get_q() * elements.get_q() - 2.0 * (delaunay.get_G() - delaunay.get_H())),
              1.0e-9 * km * km / si::second);
    ASSERT_LT(abs(elements.get_lambda_momentum() - delaunay.get_L()), 1.0e-9 * km * km / si::second);
    ASSERT_LT(abs(elements.get_mean_longitude() - 150.0 * deg), 1.0e-12 * rad);
}

TEST_F(MeanPoincareTest, RoundTrip)
{
    const BrouwerMean back(BrouwerPoincare(mean, mu), mu);

    ASSERT_LT(abs(back.get_semimajor() - mean.get_semimajor()), 1.0e-9 * km);
    ASSERT_LT(abs(back.get_eccentricity() - mean.get_eccentricity()), 1.0e-9 * one);
    ASSERT_LT(abs(back.get_inclination() - mean.get_inclination()), 1.0e-9 * rad);
    ASSERT_LT(abs(back.get_right_ascension() - mean.get_right_ascension()), 1.0e-9 * rad);
    ASSERT_LT(abs(back.get_argument_of_perigee() - mean.get_argument_of_perigee()), 1.0e-9 * rad);
    ASSERT_LT(abs(back.get_mean_anomaly() - mean.get_mean_anomaly()), 1.0e-9 * rad);
}

TEST_F(MeanPoincareTest, RegularForCircularEquatorialOrbit)
{
    const BrouwerMean circular{ 7000.0 * km, 0.0 * one, 0.0 * deg, 0.0 * deg, 0.0 * deg, 30.0 * deg };
    const BrouwerPoincare elements(circular, mu);

    ASSERT_EQ(elements.get_xi(), PoincareMomentum::zero());
    ASSERT_EQ(elements.get_p(), PoincareMomentum::zero());
    ASSERT_LT(abs(elements.get_mean_longitude() - 30.0 * deg), 1.0e-12 * rad);
}

TEST_F(MeanPoincareTest, MatchesDefinition)
{
    // The Poincare variables Lambda = sqrt(mu a), lambda = Omega + omega + M,
    //   xi  =  sqrt(2 (L - G)) cos(omega + Omega),   eta = -sqrt(2 (L - G)) sin(omega + Omega),
    //   p   =  sqrt(2 (G - H)) cos(Omega),           q   = -sqrt(2 (G - H)) sin(Omega),
    // with L, G, H the Delaunay variables. This is the common convention; signs and scalings differ between authors. I
    // found no published numerical example, so the expected values were evaluated from these definitions with a
    // separate (Python double precision) implementation, for a = 7000 km, e = 0.01, i = 45, Omega = 40, omega = 80 and
    // M = 30 degrees, and mu = 398600.44189 km^3/s^2.
    const BrouwerPoincare elements(mean, mu);

    constexpr Unitless TOL                   = 1.0e-12 * one;
    const SpecificAngularMomentum actionUnit = 1.0 * km * km / si::second;
    const PoincareMomentum momentumUnit      = sqrt(actionUnit);
    ASSERT_LT(abs(elements.get_lambda_momentum() - 52822.37303671618 * actionUnit), TOL * elements.get_lambda_momentum());
    ASSERT_LT(abs(elements.get_mean_longitude() - 2.617993877991494 * rad), TOL * rad);
    ASSERT_LT(abs(elements.get_xi() + 1.1491702839665114 * momentumUnit), TOL * 1.2 * momentumUnit);
    ASSERT_LT(abs(elements.get_eta() + 1.990421318378353 * momentumUnit), TOL * 2.0 * momentumUnit);
    ASSERT_LT(abs(elements.get_p() - 134.74781103834567 * momentumUnit), TOL * 135.0 * momentumUnit);
    ASSERT_LT(abs(elements.get_q() + 113.06683854422167 * momentumUnit), TOL * 113.0 * momentumUnit);
}

