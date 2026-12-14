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

#include <units/units.hpp>

#include <astro/frames.hpp>
#include <astro/state/framework/CovarianceBase.hpp>
#include <astro/state/orbital_elements/Cartesian.hpp>

using namespace astrea;
using namespace astro;

using namespace mp_units;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;

// ---------------------------------------------------------------------------
// Concrete CRTP test types
// ---------------------------------------------------------------------------

template <IsFrame auto _frame_>
using TestCartesianCovariance = CovarianceBase<Cartesian<_frame_>>;

template <IsFrame auto _frame_>
using TestCartesianCovariance2 = CovarianceBase<Cartesian<_frame_>>;

template <IsFrame auto _frame_>
using TestKeplerianCovariance = CovarianceBase<Keplerian<_frame_>>;

// Convenient aliases
using EarthCartesianCovariance  = TestCartesianCovariance<frames::earth::icrf>;
using EarthCartesianCovariance2 = TestCartesianCovariance2<frames::earth::icrf>;
using EarthKeplerianCovariance  = TestKeplerianCovariance<frames::earth::icrf>;

// ---------------------------------------------------------------------------
// Test fixture
// ---------------------------------------------------------------------------

class CovarianceBaseTest : public testing::Test {
  public:
    CovarianceBaseTest() = default;

    static const EarthCartesianCovariance get_cartesian_covariance(const double& start = 0.0)
    {
        return EarthCartesianCovariance(
            (start + 1.0) * pow<2>(km),
            (start + 2.0) * pow<2>(km),
            (start + 3.0) * pow<2>(km),
            (start + 4.0) * pow<2>(km) / s,
            (start + 5.0) * pow<2>(km) / s,
            (start + 6.0) * pow<2>(km) / s,
            (start + 7.0) * pow<2>(km),
            (start + 8.0) * pow<2>(km),
            (start + 9.0) * pow<2>(km),
            (start + 10.0) * pow<2>(km) / s,
            (start + 11.0) * pow<2>(km) / s,
            (start + 12.0) * pow<2>(km) / s,
            (start + 13.0) * pow<2>(km),
            (start + 14.0) * pow<2>(km),
            (start + 15.0) * pow<2>(km),
            (start + 16.0) * pow<2>(km) / s,
            (start + 17.0) * pow<2>(km) / s,
            (start + 18.0) * pow<2>(km) / s,
            (start + 19.0) * pow<2>(km) / s,
            (start + 20.0) * pow<2>(km) / s,
            (start + 21.0) * pow<2>(km) / s,
            (start + 22.0) * pow<2>(km / s),
            (start + 23.0) * pow<2>(km / s),
            (start + 24.0) * pow<2>(km / s),
            (start + 25.0) * pow<2>(km) / s,
            (start + 26.0) * pow<2>(km) / s,
            (start + 27.0) * pow<2>(km) / s,
            (start + 28.0) * pow<2>(km / s),
            (start + 29.0) * pow<2>(km / s),
            (start + 30.0) * pow<2>(km / s),
            (start + 31.0) * pow<2>(km) / s,
            (start + 32.0) * pow<2>(km) / s,
            (start + 33.0) * pow<2>(km) / s,
            (start + 34.0) * pow<2>(km / s),
            (start + 35.0) * pow<2>(km / s),
            (start + 36.0) * pow<2>(km / s)
        );
    }
};

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

// ---------------------------------------------------------------------------
// Construction
// ---------------------------------------------------------------------------

TEST_F(CovarianceBaseTest, DefaultConstructor) { ASSERT_NO_THROW(EarthCartesianCovariance()); }

TEST_F(CovarianceBaseTest, ElementConstructor)
{
    EarthCartesianCovariance covariance{
        1.0 * pow<2>(km),      2.0 * pow<2>(km),      3.0 * pow<2>(km),      4.0 * pow<2>(km) / s,
        5.0 * pow<2>(km) / s,  6.0 * pow<2>(km) / s,  7.0 * pow<2>(km),      8.0 * pow<2>(km),
        9.0 * pow<2>(km),      10.0 * pow<2>(km) / s, 11.0 * pow<2>(km) / s, 12.0 * pow<2>(km) / s,
        13.0 * pow<2>(km),     14.0 * pow<2>(km),     15.0 * pow<2>(km),     16.0 * pow<2>(km) / s,
        17.0 * pow<2>(km) / s, 18.0 * pow<2>(km) / s, 19.0 * pow<2>(km) / s, 20.0 * pow<2>(km) / s,
        21.0 * pow<2>(km) / s, 22.0 * pow<2>(km / s), 23.0 * pow<2>(km / s), 24.0 * pow<2>(km / s),
        25.0 * pow<2>(km) / s, 26.0 * pow<2>(km) / s, 27.0 * pow<2>(km) / s, 28.0 * pow<2>(km / s),
        29.0 * pow<2>(km / s), 30.0 * pow<2>(km / s), 31.0 * pow<2>(km) / s, 32.0 * pow<2>(km) / s,
        33.0 * pow<2>(km) / s, 34.0 * pow<2>(km / s), 35.0 * pow<2>(km / s), 36.0 * pow<2>(km / s),
    };
    SUCCEED();
}

TEST_F(CovarianceBaseTest, CopyConstructor)
{
    EarthCartesianCovariance original = get_cartesian_covariance();
    EarthCartesianCovariance copy(original);

    const auto c00 = copy.get<0, 0>();
    const auto c01 = copy.get<0, 1>();
    const auto c02 = copy.get<0, 2>();
    const auto c03 = copy.get<0, 3>();
    const auto c04 = copy.get<0, 4>();
    const auto c05 = copy.get<0, 5>();

    ASSERT_EQ(c00, quantity{ 1.0 * pow<2>(km) });
    ASSERT_EQ(c01, quantity{ 2.0 * pow<2>(km) });
    ASSERT_EQ(c02, quantity{ 3.0 * pow<2>(km) });
    ASSERT_EQ(c03, quantity{ 4.0 * pow<2>(km) / s });
    ASSERT_EQ(c04, quantity{ 5.0 * pow<2>(km) / s });
    ASSERT_EQ(c05, quantity{ 6.0 * pow<2>(km) / s });
}

TEST_F(CovarianceBaseTest, MoveConstructor)
{
    auto original = get_cartesian_covariance();

    ASSERT_NO_THROW(EarthCartesianCovariance moved(std::move(original)));
    EarthCartesianCovariance moved(std::move(original));

    const auto c00 = moved.get<0, 0>();
    const auto c01 = moved.get<0, 1>();
    const auto c02 = moved.get<0, 2>();
    const auto c03 = moved.get<0, 3>();
    const auto c04 = moved.get<0, 4>();
    const auto c05 = moved.get<0, 5>();

    ASSERT_EQ(c00, quantity{ 1.0 * pow<2>(km) });
    ASSERT_EQ(c01, quantity{ 2.0 * pow<2>(km) });
    ASSERT_EQ(c02, quantity{ 3.0 * pow<2>(km) });
    ASSERT_EQ(c03, quantity{ 4.0 * pow<2>(km) / s });
    ASSERT_EQ(c04, quantity{ 5.0 * pow<2>(km) / s });
    ASSERT_EQ(c05, quantity{ 6.0 * pow<2>(km) / s });
}

// ---------------------------------------------------------------------------
// Metadata
// ---------------------------------------------------------------------------

TEST_F(CovarianceBaseTest, MatrixTypeSize)
{
    static_assert(EarthKeplerianCovariance::MatrixType::size == 36);
    static_assert(EarthKeplerianCovariance::MatrixType::n_row == 6);
    static_assert(EarthKeplerianCovariance::MatrixType::n_col == 6);
}

// ---------------------------------------------------------------------------
// Compatible-type concept
// ---------------------------------------------------------------------------

TEST_F(CovarianceBaseTest, CompatibleTypeConcept)
{
    // Same type is always compatible with itself.
    static_assert(IsCompatibleCovariance<EarthCartesianCovariance, EarthCartesianCovariance>);

    // A distinct derived type with identical element types and the same frame is compatible.
    static_assert(IsCompatibleCovariance<EarthCartesianCovariance, EarthCartesianCovariance2>);

    // Different frames → incompatible even if element types match.
    static_assert(!IsCompatibleCovariance<EarthCartesianCovariance, EarthKeplerianCovariance>);
}

// ---------------------------------------------------------------------------
// Arithmetic: addition and subtraction
// ---------------------------------------------------------------------------

TEST_F(CovarianceBaseTest, AdditionSubtraction)
{
    EarthCartesianCovariance covariance1 = get_cartesian_covariance(0.0);
    EarthCartesianCovariance covariance2 = get_cartesian_covariance(1.0);

    auto sum = covariance1 + covariance2;

    auto body = [&]<auto _>() {
        const auto [... f1]  = covariance1.force_to_tuple();
        const auto [... f2]  = covariance2.force_to_tuple();
        const auto [... res] = sum.force_to_tuple();

        ASSERT_TRUE((((f1 + f2) == res) && ...));
    };
    body.template operator()<0>();

    auto diff = covariance1 - covariance2;

    auto body2 = [&]<auto _>() {
        const auto [... f1]  = covariance1.force_to_tuple();
        const auto [... f2]  = covariance2.force_to_tuple();
        const auto [... res] = diff.force_to_tuple();

        ASSERT_TRUE((((f1 - f2) == res) && ...));
    };
    body2.template operator()<0>();

    covariance1 += covariance2;
    ASSERT_EQ(covariance1, sum);

    covariance1 -= covariance2;
    covariance1 -= covariance2;
    ASSERT_EQ(covariance1, diff);
}

TEST_F(CovarianceBaseTest, UnaryNegation)
{
    EarthCartesianCovariance covariance = get_cartesian_covariance();

    auto negated = -covariance;

    auto body = [&]<auto _>() {
        const auto [... n] = negated.force_to_tuple();
        const auto [... f] = covariance.force_to_tuple();

        ASSERT_TRUE((((n == -f) && ...)));
    };
    body.template operator()<0>();
}

// ---------------------------------------------------------------------------
// Arithmetic: scalar multiplication and division
// ---------------------------------------------------------------------------

TEST_F(CovarianceBaseTest, MultiplicationDivisionByArithmeticScalar)
{
    EarthCartesianCovariance covariance = get_cartesian_covariance();

    auto scaled = covariance * 2.0;
    auto body   = [&]<auto _>() {
        const auto [... s] = scaled.force_to_tuple();
        const auto [... f] = covariance.force_to_tuple();

        ASSERT_TRUE((((s == (f * 2.0)) && ...)));
    };
    body.template operator()<0>();
    // NOTE: scalar * state (free function) is not yet provided by Covariance.

    auto halved = covariance / 2.0;
    auto body2  = [&]<auto _>() {
        const auto [... h] = halved.force_to_tuple();
        const auto [... f] = covariance.force_to_tuple();

        ASSERT_TRUE((((h == (f / 2.0)) && ...)));
    };
    body2.template operator()<0>();

    covariance *= 2.0;
    ASSERT_EQ(covariance, scaled);

    covariance /= 2.0;
    ASSERT_EQ(covariance, get_cartesian_covariance());
}

TEST_F(CovarianceBaseTest, MultiplicationDivisionByUnitedScalar)
{
    EarthCartesianCovariance covariance = get_cartesian_covariance();

    Distance scale = 2.0 * km;

    auto scaledByDist = covariance * scale;
    auto body         = [&]<auto _>() {
        const auto [... s] = scaledByDist.to_tuple(); // Output type is impossible to determine so it decomposes into an element matrix
        const auto [... f] = covariance.force_to_tuple();

        ASSERT_TRUE((((s == (f * scale)) && ...)));
    };
    body.template operator()<0>();
    // NOTE: scalar * state (free function) is not yet provided by Covariance.

    auto dividedByDist = covariance / scale;
    auto body2         = [&]<auto _>() {
        const auto [... d] = dividedByDist.to_tuple(); // Output type is impossible to determine so it decomposes into an element matrix
        const auto [... f] = covariance.force_to_tuple();

        ASSERT_TRUE((((d == (f / scale)) && ...)));
    };
    body2.template operator()<0>();
}

// ---------------------------------------------------------------------------
// Equality
// ---------------------------------------------------------------------------

TEST_F(CovarianceBaseTest, Equality)
{
    EarthCartesianCovariance covariance1 = get_cartesian_covariance();
    EarthCartesianCovariance covariance2 = get_cartesian_covariance();
    EarthCartesianCovariance covariance3 = get_cartesian_covariance(1.0);

    ASSERT_EQ(covariance1, covariance2);
    ASSERT_NE(covariance1, covariance3);
}

// ---------------------------------------------------------------------------
// Transpose
// ---------------------------------------------------------------------------

TEST_F(CovarianceBaseTest, Transpose)
{
    EarthCartesianCovariance covariance = get_cartesian_covariance();

    auto covarianceTranspose =
        covariance.transpose(); // covariance^T is not necessarily a JACOBIAN, so it gets decomposed to an element matrix

    static_assert(decltype(covarianceTranspose)::n_row == 6);
    static_assert(decltype(covarianceTranspose)::n_col == 6);

    auto check_row = [&]<std::size_t idx> {
        const auto [... t] = covarianceTranspose.get_row<idx>().to_tuple();
        const auto [... f] = covariance.get_col<idx>().to_tuple();

        ASSERT_TRUE(((t == f) && ...));
    };

    [&]<std::size_t... Is>(std::index_sequence<Is...>) {
        (check_row.template operator()<Is>(), ...);
    }(std::make_index_sequence<6>{});
}