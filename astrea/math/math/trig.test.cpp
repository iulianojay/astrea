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

#include <cmath>
#include <gtest/gtest.h>
#include <math/trig.hpp>
#include <mp-units/systems/si.h>

using namespace astrea;
using namespace astrea::math;

using mp_units::one;
using mp_units::quantity;
using mp_units::si::unit_symbols::rad;

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

TEST(TrigTest, Sinc)
{
    auto x      = 1.0 * rad;
    auto result = sinc(x);
    ASSERT_NEAR(result.numerical_value_ref_in(result.unit), std::sin(x.numerical_value_ref_in(x.unit)), 1e-10);

    quantity<rad, int> y = 1 * rad;
    auto result2         = sinc(y);
    ASSERT_NEAR(result2.numerical_value_ref_in(result2.unit), std::sin(y.numerical_value_ref_in(y.unit)), 1e-10);
}

TEST(TrigTest, Cosh)
{
    auto x      = 1.0 * rad;
    auto result = cosh(x);
    ASSERT_NEAR(result.numerical_value_ref_in(result.unit), std::cosh(x.numerical_value_ref_in(x.unit)), 1e-10);

    quantity<rad, int> y = 1 * rad;
    auto result2         = cosh(y);
    ASSERT_NEAR(result2.numerical_value_ref_in(result2.unit), std::cosh(y.numerical_value_ref_in(y.unit)), 1e-10);
}

TEST(TrigTest, Sinh)
{
    auto x      = 1.0 * rad;
    auto result = sinh(x);
    ASSERT_NEAR(result.numerical_value_ref_in(result.unit), std::sinh(x.numerical_value_ref_in(x.unit)), 1e-10);

    quantity<rad, int> y = 1 * rad;
    auto result2         = sinh(y);
    ASSERT_NEAR(result2.numerical_value_ref_in(result2.unit), std::sinh(y.numerical_value_ref_in(y.unit)), 1e-10);
}

TEST(TrigTest, Asinh)
{
    const auto x = 1.5 * one;
    const auto result = asinh(x);
    ASSERT_NEAR(result.numerical_value_ref_in(result.unit), std::asinh(x.numerical_value_ref_in(x.unit)), 1e-10);

    // It inverts sinh
    ASSERT_NEAR(sinh(result).numerical_value_in(one), 1.5, 1e-12);
}

TEST(TrigTest, Atanh)
{
    const auto x = 0.4 * one;
    const auto result = atanh(x);
    ASSERT_NEAR(result.numerical_value_ref_in(result.unit), std::atanh(x.numerical_value_ref_in(x.unit)), 1e-10);

    // It inverts tanh = sinh / cosh
    ASSERT_NEAR((sinh(result) / cosh(result)).numerical_value_in(one), 0.4, 1e-12);
}

TEST(TrigTest, CylBesselJ)
{
    auto x      = 1.0 * one;
    auto result = cyl_bessel_j(0.0, x);
    ASSERT_NEAR(result.numerical_value_ref_in(result.unit), std::cyl_bessel_j(0.0, 1.0), 1e-10);
}

TEST(TrigTest, AssocLegendre)
{
    auto x      = 0.5 * one;
    auto result = assoc_legendre(1, 0, x);
    ASSERT_NEAR(result.numerical_value_ref_in(result.unit), std::assoc_legendre(1, 0, 0.5), 1e-10);
}

// TEST(TrigTest, Atan3)
// {
//     ASSERT_NEAR(atan3(1.0, 1.0), std::atan2(1.0, 1.0), 1e-10);
//     ASSERT_NEAR(atan3(-1.0, 1.0), std::atan2(-1.0, 1.0), 1e-10);
//     ASSERT_NEAR(atan3(1.0, -1.0), std::atan2(1.0, -1.0), 1e-10);
//     ASSERT_NEAR(atan3(-1.0, -1.0), std::atan2(-1.0, -1.0), 1e-10);
// }
