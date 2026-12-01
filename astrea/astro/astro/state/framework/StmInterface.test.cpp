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
#include <astro/state/framework/StmInterface.hpp>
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
class TestCartesianStm : public StmInterface<TestCartesianStm<_frame_>, Cartesian<_frame_>> {
    using BaseType = StmInterface<TestCartesianStm<_frame_>, Cartesian<_frame_>>;

  public:
    static constexpr auto frame = _frame_;
    using BaseType::BaseType;
    using BaseType::operator=;
};

template <IsFrame auto _frame_>
class TestCartesianStm2 : public StmInterface<TestCartesianStm2<_frame_>, Cartesian<_frame_>> {
    using BaseType = StmInterface<TestCartesianStm2<_frame_>, Cartesian<_frame_>>;

  public:
    static constexpr auto frame = _frame_;
    using BaseType::BaseType;
    using BaseType::operator=;
};


template <IsFrame auto _frame_>
class TestKeplerianStm : public StmInterface<TestKeplerianStm<_frame_>, Keplerian<_frame_>> {
    using BaseType = StmInterface<TestKeplerianStm<_frame_>, Keplerian<_frame_>>;

  public:
    static constexpr auto frame = _frame_;
    using BaseType::BaseType;
    using BaseType::operator=;
};

// Convenient aliases
using EarthCartesianStm  = TestCartesianStm<frames::earth::icrf>;
using EarthCartesianStm2 = TestCartesianStm2<frames::earth::icrf>;
using EarthKeplerianStm  = TestKeplerianStm<frames::earth::icrf>;

// ---------------------------------------------------------------------------
// Test fixture
// ---------------------------------------------------------------------------

class StmInterfaceTest : public testing::Test {
  public:
    StmInterfaceTest() = default;

    static const EarthCartesianStm get_cartesian_stm(const double& start = 0.0)
    {
        return EarthCartesianStm(
            (start + 1.0) * one,
            (start + 2.0) * one,
            (start + 3.0) * one,
            (start + 4.0) * s,
            (start + 5.0) * s,
            (start + 6.0) * s,
            (start + 7.0) * one,
            (start + 8.0) * one,
            (start + 9.0) * one,
            (start + 10.0) * s,
            (start + 11.0) * s,
            (start + 12.0) * s,
            (start + 13.0) * one,
            (start + 14.0) * one,
            (start + 15.0) * one,
            (start + 16.0) / s,
            (start + 17.0) / s,
            (start + 18.0) / s,
            (start + 19.0) / s,
            (start + 20.0) / s,
            (start + 21.0) / s,
            (start + 22.0) * one,
            (start + 23.0) * one,
            (start + 24.0) * one,
            (start + 25.0) / s,
            (start + 26.0) / s,
            (start + 27.0) / s,
            (start + 28.0) / one,
            (start + 29.0) / one,
            (start + 30.0) / one,
            (start + 31.0) / s,
            (start + 32.0) / s,
            (start + 33.0) / s,
            (start + 34.0) / one,
            (start + 35.0) / one,
            (start + 36.0) / one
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

TEST_F(StmInterfaceTest, DefaultConstructor) { ASSERT_NO_THROW(EarthCartesianStm()); }

TEST_F(StmInterfaceTest, ElementConstructor)
{
    EarthCartesianStm stm{ (start + 1.0) * one,  (start + 2.0) * one,  (start + 3.0) * one,  (start + 4.0) * s,
                           (start + 5.0) * s,    (start + 6.0) * s,    (start + 7.0) * one,  (start + 8.0) * one,
                           (start + 9.0) * one,  (start + 10.0) * s,   (start + 11.0) * s,   (start + 12.0) * s,
                           (start + 13.0) * one, (start + 14.0) * one, (start + 15.0) * one, (start + 16.0) / s,
                           (start + 17.0) / s,   (start + 18.0) / s,   (start + 19.0) / s,   (start + 20.0) / s,
                           (start + 21.0) / s,   (start + 22.0) * one, (start + 23.0) * one, (start + 24.0) * one,
                           (start + 25.0) / s,   (start + 26.0) / s,   (start + 27.0) / s,   (start + 28.0) / one,
                           (start + 29.0) / one, (start + 30.0) / one, (start + 31.0) / s,   (start + 32.0) / s,
                           (start + 33.0) / s,   (start + 34.0) / one, (start + 35.0) / one, (start + 36.0) / one };
    SUCCEED();
}

TEST_F(StmInterfaceTest, CopyConstructor)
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

TEST_F(StmInterfaceTest, MoveConstructor)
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

TEST_F(StmInterfaceTest, MatrixTypeSize)
{
    static_assert(EarthKeplerianStm::MatrixType::size == 36);
    static_assert(EarthKeplerianStm::MatrixType::n_row == 6);
    static_assert(EarthKeplerianStm::MatrixType::n_col == 6);
}

// ---------------------------------------------------------------------------
// Compatible-type concept
// ---------------------------------------------------------------------------

TEST_F(StmInterfaceTest, CompatibleTypeConcept)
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

TEST_F(StmInterfaceTest, AdditionSubtraction)
{
    EarthCartesianStm stm1 = get_cartesian_stm(0.0);
    EarthCartesianStm stm2 = get_cartesian_stm(1.0);

    auto sum = stm1 + stm2;

    template for (auto _ : { 0 })
    {
        const auto [... f1]  = stm1.force_to_tuple();
        const auto [... f2]  = stm2.force_to_tuple();
        const auto [... res] = sum.force_to_tuple();

        ASSERT_TRUE((((f1 + f2) == res) && ...));
    }

    auto diff = stm1 - stm2;

    template for (auto _ : { 0 })
    {
        const auto [... f1]  = stm1.force_to_tuple();
        const auto [... f2]  = stm2.force_to_tuple();
        const auto [... res] = diff.force_to_tuple();

        ASSERT_TRUE((((f1 - f2) == res) && ...));
    }

    stm1 += stm2;
    ASSERT_EQ(stm1, sum);

    stm1 -= stm2;
    stm1 -= stm2;
    ASSERT_EQ(stm1, diff);
}

TEST_F(StmInterfaceTest, UnaryNegation)
{
    EarthCartesianStm stm = get_cartesian_stm();

    auto negated = -stm;

    template for (auto _ : { 0 })
    {
        const auto [... n] = negated.force_to_tuple();
        const auto [... f] = stm.force_to_tuple();

        ASSERT_TRUE((((n == -f) && ...)));
    }
}

// ---------------------------------------------------------------------------
// Arithmetic: scalar multiplication and division
// ---------------------------------------------------------------------------

TEST_F(StmInterfaceTest, MultiplicationDivisionByArithmeticScalar)
{
    EarthCartesianStm stm = get_cartesian_stm();

    auto scaled = stm * 2.0;
    template for (auto _ : { 0 })
    {
        const auto [... s] = scaled.force_to_tuple();
        const auto [... f] = stm.force_to_tuple();

        ASSERT_TRUE((((s == (f * 2.0)) && ...)));
    }
    // NOTE: scalar * state (free function) is not yet provided by Stm.

    auto halved = stm / 2.0;
    template for (auto _ : { 0 })
    {
        const auto [... h] = halved.force_to_tuple();
        const auto [... f] = stm.force_to_tuple();

        ASSERT_TRUE((((h == (f / 2.0)) && ...)));
    }

    stm *= 2.0;
    ASSERT_EQ(stm, scaled);

    stm /= 2.0;
    ASSERT_EQ(stm, get_cartesian_stm());
}

TEST_F(StmInterfaceTest, MultiplicationDivisionByUnitedScalar)
{
    EarthCartesianStm stm = get_cartesian_stm();

    Distance scale = 2.0 * km;

    auto scaledByDist = stm * scale;
    template for (auto _ : { 0 })
    {
        const auto [... s] = scaledByDist.to_tuple(); // Output type is impossible to determine so it decomposes into an element matrix
        const auto [... f] = stm.force_to_tuple();

        ASSERT_TRUE((((s == (f * scale)) && ...)));
    }
    // NOTE: scalar * state (free function) is not yet provided by Stm.

    auto dividedByDist = stm / scale;
    template for (auto _ : { 0 })
    {
        const auto [... d] = dividedByDist.to_tuple(); // Output type is impossible to determine so it decomposes into an element matrix
        const auto [... f] = stm.force_to_tuple();

        ASSERT_TRUE((((d == (f / scale)) && ...)));
    }
}

// ---------------------------------------------------------------------------
// Equality
// ---------------------------------------------------------------------------

TEST_F(StmInterfaceTest, Equality)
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

TEST_F(StmInterfaceTest, Transpose)
{
    EarthCartesianStm stm = get_cartesian_stm();

    auto stmTranspose = stm.transpose(); // stm^T is not necessarily a STM, so it gets decomposed to an element matrix

    static_assert(decltype(stmTranspose)::n_row == 6);
    static_assert(decltype(stmTranspose)::n_col == 6);

    template for (constexpr std::size_t idx : { 0, 1, 2, 3, 4, 5 })
    {
        const auto [... t] = stmTranspose.get_row<idx>().to_tuple();
        const auto [... f] = stm.get_col<idx>().to_tuple();

        ASSERT_TRUE((((t == f) && ...)));
    }
}