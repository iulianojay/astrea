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
#include <astro/state/framework/StmBase.hpp>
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
using TestCartesianStm = StmBase<Cartesian<_frame_>>;

template <IsFrame auto _frame_>
using TestCartesianStm2 = StmBase<Cartesian<_frame_>>;

template <IsFrame auto _frame_>
using TestKeplerianStm = StmBase<Keplerian<_frame_>>;

// Convenient aliases
using EarthCartesianStm  = TestCartesianStm<frames::earth::icrf>;
using EarthCartesianStm2 = TestCartesianStm2<frames::earth::icrf>;
using EarthKeplerianStm  = TestKeplerianStm<frames::earth::icrf>;

// ---------------------------------------------------------------------------
// Test fixture
// ---------------------------------------------------------------------------

class StmBaseTest : public testing::Test {
  public:
    StmBaseTest() = default;

    static const EarthCartesianStm get_cartesian_stm(const double& start = 0.0)
    {
        EarthCartesianStm stm;

        stm.get<0, 0>() = (start + 1.0) * one;
        stm.get<0, 1>() = (start + 2.0) * one;
        stm.get<0, 2>() = (start + 3.0) * one;
        stm.get<0, 3>() = (start + 4.0) * s;
        stm.get<0, 4>() = (start + 5.0) * s;
        stm.get<0, 5>() = (start + 6.0) * s;

        stm.get<1, 0>() = (start + 7.0) * one;
        stm.get<1, 1>() = (start + 8.0) * one;
        stm.get<1, 2>() = (start + 9.0) * one;
        stm.get<1, 3>() = (start + 10.0) * s;
        stm.get<1, 4>() = (start + 11.0) * s;
        stm.get<1, 5>() = (start + 12.0) * s;

        stm.get<2, 0>() = (start + 13.0) * one;
        stm.get<2, 1>() = (start + 14.0) * one;
        stm.get<2, 2>() = (start + 15.0) * one;
        stm.get<2, 3>() = (start + 16.0) * s;
        stm.get<2, 4>() = (start + 17.0) * s;
        stm.get<2, 5>() = (start + 18.0) * s;

        stm.get<3, 0>() = (start + 19.0) / s;
        stm.get<3, 1>() = (start + 20.0) / s;
        stm.get<3, 2>() = (start + 21.0) / s;
        stm.get<3, 3>() = (start + 22.0) * one;
        stm.get<3, 4>() = (start + 23.0) * one;
        stm.get<3, 5>() = (start + 24.0) * one;

        stm.get<4, 0>() = (start + 25.0) / s;
        stm.get<4, 1>() = (start + 26.0) / s;
        stm.get<4, 2>() = (start + 27.0) / s;
        stm.get<4, 3>() = (start + 28.0) * one;
        stm.get<4, 4>() = (start + 29.0) * one;
        stm.get<4, 5>() = (start + 30.0) * one;

        stm.get<5, 0>() = (start + 31.0) / s;
        stm.get<5, 1>() = (start + 32.0) / s;
        stm.get<5, 2>() = (start + 33.0) / s;
        stm.get<5, 3>() = (start + 34.0) * one;
        stm.get<5, 4>() = (start + 35.0) * one;
        stm.get<5, 5>() = (start + 36.0) * one;

        return stm;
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

TEST_F(StmBaseTest, DefaultConstructor) { ASSERT_NO_THROW(EarthCartesianStm()); }

TEST_F(StmBaseTest, ElementConstructor)
{
    EarthCartesianStm stm = get_cartesian_stm();
    SUCCEED();
}

TEST_F(StmBaseTest, CopyConstructor)
{
    EarthCartesianStm original = get_cartesian_stm();
    EarthCartesianStm copy(original);

    const auto c00 = copy.get<0, 0>();
    const auto c01 = copy.get<0, 1>();
    const auto c02 = copy.get<0, 2>();
    const auto c03 = copy.get<0, 3>();
    const auto c04 = copy.get<0, 4>();
    const auto c05 = copy.get<0, 5>();

    ASSERT_EQ(c00, Unitless{ 1.0 * one });
    ASSERT_EQ(c01, Unitless{ 2.0 * one });
    ASSERT_EQ(c02, Unitless{ 3.0 * one });
    ASSERT_EQ(c03, Time{ 4.0 * s });
    ASSERT_EQ(c04, Time{ 5.0 * s });
    ASSERT_EQ(c05, Time{ 6.0 * s });
}

TEST_F(StmBaseTest, MoveConstructor)
{
    auto original = get_cartesian_stm();

    ASSERT_NO_THROW(EarthCartesianStm moved(std::move(original)));
    EarthCartesianStm moved(std::move(original));

    const auto c00 = moved.get<0, 0>();
    const auto c01 = moved.get<0, 1>();
    const auto c02 = moved.get<0, 2>();
    const auto c03 = moved.get<0, 3>();
    const auto c04 = moved.get<0, 4>();
    const auto c05 = moved.get<0, 5>();

    ASSERT_EQ(c00, Unitless{ 1.0 * one });
    ASSERT_EQ(c01, Unitless{ 2.0 * one });
    ASSERT_EQ(c02, Unitless{ 3.0 * one });
    ASSERT_EQ(c03, Time{ 4.0 * s });
    ASSERT_EQ(c04, Time{ 5.0 * s });
    ASSERT_EQ(c05, Time{ 6.0 * s });
}

// ---------------------------------------------------------------------------
// Metadata
// ---------------------------------------------------------------------------

TEST_F(StmBaseTest, MatrixTypeSize)
{
    static_assert(EarthKeplerianStm::MatrixType::size == 36);
    static_assert(EarthKeplerianStm::MatrixType::n_row == 6);
    static_assert(EarthKeplerianStm::MatrixType::n_col == 6);
}

// ---------------------------------------------------------------------------
// Compatible-type concept
// ---------------------------------------------------------------------------

TEST_F(StmBaseTest, CompatibleTypeConcept)
{
    // Same type is always compatible with itself.
    static_assert(IsCompatibleStm<EarthCartesianStm, EarthCartesianStm>);

    // A distinct derived type with identical element types and the same frame is compatible.
    static_assert(IsCompatibleStm<EarthCartesianStm, EarthCartesianStm2>);

    // Different frames → incompatible even if element types match.
    static_assert(!IsCompatibleStm<EarthCartesianStm, EarthKeplerianStm>);
}

// ---------------------------------------------------------------------------
// Arithmetic: addition and subtraction
// ---------------------------------------------------------------------------

TEST_F(StmBaseTest, AdditionSubtraction)
{
    EarthCartesianStm stm1 = get_cartesian_stm(0.0);
    EarthCartesianStm stm2 = get_cartesian_stm(1.0);

    auto sum = stm1 + stm2;

    auto body = [&]<auto _>() {
        const auto [... f1]  = stm1.force_to_tuple();
        const auto [... f2]  = stm2.force_to_tuple();
        const auto [... res] = sum.force_to_tuple();

        ASSERT_TRUE((((f1 + f2) == res) && ...));
    };
    body.template operator()<0>();

    auto diff = stm1 - stm2;

    auto body2 = [&]<auto _>() {
        const auto [... f1]  = stm1.force_to_tuple();
        const auto [... f2]  = stm2.force_to_tuple();
        const auto [... res] = diff.force_to_tuple();

        ASSERT_TRUE((((f1 - f2) == res) && ...));
    };
    body2.template operator()<0>();

    stm1 += stm2;
    ASSERT_EQ(stm1, sum);

    stm1 -= stm2;
    stm1 -= stm2;
    ASSERT_EQ(stm1, diff);
}

TEST_F(StmBaseTest, UnaryNegation)
{
    EarthCartesianStm stm = get_cartesian_stm();

    auto negated = -stm;

    auto body = [&]<auto _>() {
        const auto [... n] = negated.force_to_tuple();
        const auto [... f] = stm.force_to_tuple();

        ASSERT_TRUE((((n == -f) && ...)));
    };
    body.template operator()<0>();
}

// ---------------------------------------------------------------------------
// Arithmetic: scalar multiplication and division
// ---------------------------------------------------------------------------

TEST_F(StmBaseTest, MultiplicationDivisionByArithmeticScalar)
{
    EarthCartesianStm stm = get_cartesian_stm();

    auto scaled = stm * 2.0;
    auto body   = [&]<auto _>() {
        const auto [... s] = scaled.force_to_tuple();
        const auto [... f] = stm.force_to_tuple();

        ASSERT_TRUE((((s == (f * 2.0)) && ...)));
    };
    body.template operator()<0>();
    // NOTE: scalar * state (free function) is not yet provided by Stm.

    auto halved = stm / 2.0;
    auto body2  = [&]<auto _>() {
        const auto [... h] = halved.force_to_tuple();
        const auto [... f] = stm.force_to_tuple();

        ASSERT_TRUE((((h == (f / 2.0)) && ...)));
    };
    body2.template operator()<0>();

    stm *= 2.0;
    ASSERT_EQ(stm, scaled);

    stm /= 2.0;
    ASSERT_EQ(stm, get_cartesian_stm());
}

TEST_F(StmBaseTest, MultiplicationDivisionByUnitedScalar)
{
    EarthCartesianStm stm = get_cartesian_stm();

    Distance scale = 2.0 * km;

    auto scaledByDist = stm * scale;
    auto body         = [&]<auto _>() {
        const auto [... s] = scaledByDist.to_tuple(); // Output type is impossible to determine so it decomposes into an element matrix
        const auto [... f] = stm.force_to_tuple();

        ASSERT_TRUE((((s == (f * scale)) && ...)));
    };
    body.template operator()<0>();
    // NOTE: scalar * state (free function) is not yet provided by Stm.

    auto dividedByDist = stm / scale;
    auto body2         = [&]<auto _>() {
        const auto [... d] = dividedByDist.to_tuple(); // Output type is impossible to determine so it decomposes into an element matrix
        const auto [... f] = stm.force_to_tuple();

        ASSERT_TRUE((((d == (f / scale)) && ...)));
    };
    body2.template operator()<0>();
}

// ---------------------------------------------------------------------------
// Equality
// ---------------------------------------------------------------------------

TEST_F(StmBaseTest, Equality)
{
    EarthCartesianStm stm1 = get_cartesian_stm();
    EarthCartesianStm stm2 = get_cartesian_stm();
    EarthCartesianStm stm3 = get_cartesian_stm(1.0);

    ASSERT_EQ(stm1, stm2);
    ASSERT_NE(stm1, stm3);
}

// ---------------------------------------------------------------------------
// Transpose
// ---------------------------------------------------------------------------

TEST_F(StmBaseTest, Transpose)
{
    EarthCartesianStm stm = get_cartesian_stm();

    auto stmTranspose = stm.transpose(); // stm^T is not necessarily a STM, so it gets decomposed to an element matrix

    static_assert(decltype(stmTranspose)::n_row == 6);
    static_assert(decltype(stmTranspose)::n_col == 6);

    auto check_row = [&]<std::size_t idx> {
        const auto [... t] = stmTranspose.get_row<idx>().to_tuple();
        const auto [... f] = stm.get_col<idx>().to_tuple();

        ASSERT_TRUE((((t == f) && ...)));
    };

    [&]<std::size_t... Is>(std::index_sequence<Is...>) {
        (check_row.template operator()<Is>(), ...);
    }(std::make_index_sequence<6>{});
}