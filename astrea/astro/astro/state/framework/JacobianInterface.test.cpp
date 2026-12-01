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
#include <astro/state/framework/JacobianInterface.hpp>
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
class TestCartesianJacobian : public JacobianInterface<TestCartesianJacobian<_frame_>, Cartesian<_frame_>> {
    using BaseType = JacobianInterface<TestCartesianJacobian<_frame_>, Cartesian<_frame_>>;

  public:
    static constexpr auto frame = _frame_;
    using BaseType::BaseType;
    using BaseType::operator=;
};

template <IsFrame auto _frame_>
class TestCartesianJacobian2 : public JacobianInterface<TestCartesianJacobian2<_frame_>, Cartesian<_frame_>> {
    using BaseType = JacobianInterface<TestCartesianJacobian2<_frame_>, Cartesian<_frame_>>;

  public:
    static constexpr auto frame = _frame_;
    using BaseType::BaseType;
    using BaseType::operator=;
};


template <IsFrame auto _frame_>
class TestKeplerianJacobian : public JacobianInterface<TestKeplerianJacobian<_frame_>, Keplerian<_frame_>> {
    using BaseType = JacobianInterface<TestKeplerianJacobian<_frame_>, Keplerian<_frame_>>;

  public:
    static constexpr auto frame = _frame_;
    using BaseType::BaseType;
    using BaseType::operator=;
};

// Convenient aliases
using EarthCartesianJacobian  = TestCartesianJacobian<frames::earth::icrf>;
using EarthCartesianJacobian2 = TestCartesianJacobian2<frames::earth::icrf>;
using EarthKeplerianJacobian  = TestKeplerianJacobian<frames::earth::icrf>;

// ---------------------------------------------------------------------------
// Test fixture
// ---------------------------------------------------------------------------

class JacobianInterfaceTest : public testing::Test {
  public:
    JacobianInterfaceTest() = default;

    static const EarthCartesianJacobian get_cartesian_jacobian(const double& start = 0.0)
    {
        return EarthCartesianJacobian(
            (start + 1.0) / s,
            (start + 2.0) / s,
            (start + 3.0) / s,
            (start + 4.0) * one,
            (start + 5.0) * one,
            (start + 6.0) * one,
            (start + 7.0) / s,
            (start + 8.0) / s,
            (start + 9.0) / s,
            (start + 10.0) * one,
            (start + 11.0) * one,
            (start + 12.0) * one,
            (start + 13.0) / s,
            (start + 14.0) / s,
            (start + 15.0) / s,
            (start + 16.0) * one,
            (start + 17.0) * one,
            (start + 18.0) * one,
            (start + 19.0) / (s * s),
            (start + 20.0) / (s * s),
            (start + 21.0) / (s * s),
            (start + 22.0) / s,
            (start + 23.0) / s,
            (start + 24.0) / s,
            (start + 25.0) / (s * s),
            (start + 26.0) / (s * s),
            (start + 27.0) / (s * s),
            (start + 28.0) / s,
            (start + 29.0) / s,
            (start + 30.0) / s,
            (start + 31.0) / (s * s),
            (start + 32.0) / (s * s),
            (start + 33.0) / (s * s),
            (start + 34.0) / s,
            (start + 35.0) / s,
            (start + 36.0) / s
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

TEST_F(JacobianInterfaceTest, DefaultConstructor) { ASSERT_NO_THROW(EarthCartesianJacobian()); }

TEST_F(JacobianInterfaceTest, ElementConstructor)
{
    EarthCartesianJacobian jacobian{
        1.0 / s,        2.0 / s,        3.0 / s,        4.0 * one,  5.0 * one,  6.0 * one,
        7.0 / s,        8.0 / s,        9.0 / s,        10.0 * one, 11.0 * one, 12.0 * one,
        13.0 / s,       14.0 / s,       15.0 / s,       16.0 * one, 17.0 * one, 18.0 * one,
        19.0 / (s * s), 20.0 / (s * s), 21.0 / (s * s), 22.0 / s,   23.0 / s,   24.0 / s,
        25.0 / (s * s), 26.0 / (s * s), 27.0 / (s * s), 28.0 / s,   29.0 / s,   30.0 / s,
        31.0 / (s * s), 32.0 / (s * s), 33.0 / (s * s), 34.0 / s,   35.0 / s,   36.0 / s,
    };
    SUCCEED();
}

TEST_F(JacobianInterfaceTest, CopyConstructor)
{
    EarthCartesianJacobian original = get_cartesian_jacobian();
    EarthCartesianJacobian copy(original);

    const auto c00 = copy.get<0, 0>();
    const auto c01 = copy.get<0, 1>();
    const auto c02 = copy.get<0, 2>();
    const auto c03 = copy.get<0, 3>();
    const auto c04 = copy.get<0, 4>();
    const auto c05 = copy.get<0, 5>();

    ASSERT_EQ(c00, Frequency{ 1.0 / s });
    ASSERT_EQ(c01, Frequency{ 2.0 / s });
    ASSERT_EQ(c02, Frequency{ 3.0 / s });
    ASSERT_EQ(c03, Unitless{ 4.0 * one });
    ASSERT_EQ(c04, Unitless{ 5.0 * one });
    ASSERT_EQ(c05, Unitless{ 6.0 * one });
}

TEST_F(JacobianInterfaceTest, MoveConstructor)
{
    auto original = get_cartesian_jacobian();

    ASSERT_NO_THROW(EarthCartesianJacobian moved(std::move(original)));
    EarthCartesianJacobian moved(std::move(original));

    const auto c00 = moved.get<0, 0>();
    const auto c01 = moved.get<0, 1>();
    const auto c02 = moved.get<0, 2>();
    const auto c03 = moved.get<0, 3>();
    const auto c04 = moved.get<0, 4>();
    const auto c05 = moved.get<0, 5>();

    ASSERT_EQ(c00, Frequency{ 1.0 / s });
    ASSERT_EQ(c01, Frequency{ 2.0 / s });
    ASSERT_EQ(c02, Frequency{ 3.0 / s });
    ASSERT_EQ(c03, Unitless{ 4.0 * one });
    ASSERT_EQ(c04, Unitless{ 5.0 * one });
    ASSERT_EQ(c05, Unitless{ 6.0 * one });
}

// ---------------------------------------------------------------------------
// Metadata
// ---------------------------------------------------------------------------

TEST_F(JacobianInterfaceTest, MatrixTypeSize)
{
    static_assert(EarthKeplerianJacobian::MatrixType::size == 36);
    static_assert(EarthKeplerianJacobian::MatrixType::n_row == 6);
    static_assert(EarthKeplerianJacobian::MatrixType::n_col == 6);
}

// ---------------------------------------------------------------------------
// Compatible-type concept
// ---------------------------------------------------------------------------

TEST_F(JacobianInterfaceTest, CompatibleTypeConcept)
{
    // Same type is always compatible with itself.
    static_assert(IsCompatibleJacobian<EarthCartesianJacobian, EarthCartesianJacobian>);

    // A distinct derived type with identical element types and the same frame is compatible.
    static_assert(IsCompatibleJacobian<EarthCartesianJacobian, EarthCartesianJacobian2>);

    // Different frames → incompatible even if element types match.
    static_assert(!IsCompatibleJacobian<EarthCartesianJacobian, EarthKeplerianJacobian>);
}

// ---------------------------------------------------------------------------
// Arithmetic: addition and subtraction
// ---------------------------------------------------------------------------

TEST_F(JacobianInterfaceTest, AdditionSubtraction)
{
    EarthCartesianJacobian jacobian1 = get_cartesian_jacobian(0.0);
    EarthCartesianJacobian jacobian2 = get_cartesian_jacobian(1.0);

    auto sum = jacobian1 + jacobian2;

    template for (auto _ : { 0 })
    {
        const auto [... f1]  = jacobian1.force_to_tuple();
        const auto [... f2]  = jacobian2.force_to_tuple();
        const auto [... res] = sum.force_to_tuple();

        ASSERT_TRUE((((f1 + f2) == res) && ...));
    }

    auto diff = jacobian1 - jacobian2;

    template for (auto _ : { 0 })
    {
        const auto [... f1]  = jacobian1.force_to_tuple();
        const auto [... f2]  = jacobian2.force_to_tuple();
        const auto [... res] = diff.force_to_tuple();

        ASSERT_TRUE((((f1 - f2) == res) && ...));
    }

    jacobian1 += jacobian2;
    ASSERT_EQ(jacobian1, sum);

    jacobian1 -= jacobian2;
    jacobian1 -= jacobian2;
    ASSERT_EQ(jacobian1, diff);
}

TEST_F(JacobianInterfaceTest, UnaryNegation)
{
    EarthCartesianJacobian jacobian = get_cartesian_jacobian();

    auto negated = -jacobian;

    template for (auto _ : { 0 })
    {
        const auto [... n] = negated.force_to_tuple();
        const auto [... f] = jacobian.force_to_tuple();

        ASSERT_TRUE((((n == -f) && ...)));
    }
}

// ---------------------------------------------------------------------------
// Arithmetic: scalar multiplication and division
// ---------------------------------------------------------------------------

TEST_F(JacobianInterfaceTest, MultiplicationDivisionByArithmeticScalar)
{
    EarthCartesianJacobian jacobian = get_cartesian_jacobian();

    auto scaled = jacobian * 2.0;
    template for (auto _ : { 0 })
    {
        const auto [... s] = scaled.force_to_tuple();
        const auto [... f] = jacobian.force_to_tuple();

        ASSERT_TRUE((((s == (f * 2.0)) && ...)));
    }
    // NOTE: scalar * state (free function) is not yet provided by Jacobian.

    auto halved = jacobian / 2.0;
    template for (auto _ : { 0 })
    {
        const auto [... h] = halved.force_to_tuple();
        const auto [... f] = jacobian.force_to_tuple();

        ASSERT_TRUE((((h == (f / 2.0)) && ...)));
    }

    jacobian *= 2.0;
    ASSERT_EQ(jacobian, scaled);

    jacobian /= 2.0;
    ASSERT_EQ(jacobian, get_cartesian_jacobian());
}

TEST_F(JacobianInterfaceTest, MultiplicationDivisionByUnitedScalar)
{
    EarthCartesianJacobian jacobian = get_cartesian_jacobian();

    Distance scale = 2.0 * km;

    auto scaledByDist = jacobian * scale;
    template for (auto _ : { 0 })
    {
        const auto [... s] = scaledByDist.to_tuple(); // Output type is impossible to determine so it decomposes into an element matrix
        const auto [... f] = jacobian.force_to_tuple();

        ASSERT_TRUE((((s == (f * scale)) && ...)));
    }
    // NOTE: scalar * state (free function) is not yet provided by Jacobian.

    auto dividedByDist = jacobian / scale;
    template for (auto _ : { 0 })
    {
        const auto [... d] = dividedByDist.to_tuple(); // Output type is impossible to determine so it decomposes into an element matrix
        const auto [... f] = jacobian.force_to_tuple();

        ASSERT_TRUE((((d == (f / scale)) && ...)));
    }
}

// ---------------------------------------------------------------------------
// Equality
// ---------------------------------------------------------------------------

TEST_F(JacobianInterfaceTest, Equality)
{
    EarthCartesianJacobian jacobian1 = get_cartesian_jacobian();
    EarthCartesianJacobian jacobian2 = get_cartesian_jacobian();
    EarthCartesianJacobian jacobian3 = get_cartesian_jacobian(1.0);

    ASSERT_EQ(jacobian1, jacobian2);
    ASSERT_NE(jacobian1, jacobian3);
}

// ---------------------------------------------------------------------------
// Transpose
// ---------------------------------------------------------------------------

TEST_F(JacobianInterfaceTest, Transpose)
{
    EarthCartesianJacobian jacobian = get_cartesian_jacobian();

    auto jacobianTranspose = jacobian.transpose(); // jacobian^T is not necessarily a JACOBIAN, so it gets decomposed to an element matrix

    static_assert(decltype(jacobianTranspose)::n_row == 6);
    static_assert(decltype(jacobianTranspose)::n_col == 6);

    template for (constexpr std::size_t idx : { 0, 1, 2, 3, 4, 5 })
    {
        const auto [... t] = jacobianTranspose.get_row<idx>().to_tuple();
        const auto [... f] = jacobian.get_col<idx>().to_tuple();

        ASSERT_TRUE((((t == f) && ...)));
    }
}