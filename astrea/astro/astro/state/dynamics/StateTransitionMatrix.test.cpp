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

#include <gtest/gtest.h>

#include <math/operations.hpp>
#include <units/units.hpp>

#include <astro/state/dynamics/StateTransitionMatrix.hpp>
#include <astro/state/dynamics/StateTransitionMatrixRate.hpp>

using namespace astrea;
using namespace astro;
using namespace mp_units;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;

class StateTransitionMatrixTest : public testing::Test {
  public:
    StateTransitionMatrixTest() = default;

    void SetUp() override
    {
        _cartStm = get_cartesian_stm();
        _keplStm = get_keplerian_stm();
        _equiStm = get_equinoctial_stm();
    }

    static const StateTransitionMatrix get_cartesian_stm(const double& start = 0.0)
    {
        return CartesianStm<frames::earth::icrf>(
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
            (start + 16.0) * s,
            (start + 17.0) * s,
            (start + 18.0) * s,
            (start + 19.0) / s,
            (start + 20.0) / s,
            (start + 21.0) / s,
            (start + 22.0) * one,
            (start + 23.0) * one,
            (start + 24.0) * one,
            (start + 25.0) / s,
            (start + 26.0) / s,
            (start + 27.0) / s,
            (start + 28.0) * one,
            (start + 29.0) * one,
            (start + 30.0) * one,
            (start + 31.0) / s,
            (start + 32.0) / s,
            (start + 33.0) / s,
            (start + 34.0) * one,
            (start + 35.0) * one,
            (start + 36.0) * one
        );
    }

    static const StateTransitionMatrix get_keplerian_stm(const double& start = 0.0)
    {
        return KeplerianStm<frames::earth::icrf>(
            (start + 1.0) * one,
            (start + 2.0) * km,
            (start + 3.0) * km / rad,
            (start + 4.0) * km / rad,
            (start + 5.0) * km / rad,
            (start + 6.0) * km / rad,
            (start + 7.0) / km,
            (start + 8.0) * one,
            (start + 9.0) / rad,
            (start + 10.0) / rad,
            (start + 11.0) / rad,
            (start + 12.0) / rad,
            (start + 13.0) * rad / km,
            (start + 14.0) * rad,
            (start + 15.0) * one,
            (start + 16.0) * one,
            (start + 17.0) * one,
            (start + 18.0) * one,
            (start + 19.0) * rad / km,
            (start + 20.0) * rad,
            (start + 21.0) * one,
            (start + 22.0) * one,
            (start + 23.0) * one,
            (start + 24.0) * one,
            (start + 25.0) * rad / km,
            (start + 26.0) * rad,
            (start + 27.0) * one,
            (start + 28.0) * one,
            (start + 29.0) * one,
            (start + 30.0) * one,
            (start + 31.0) * rad / km,
            (start + 32.0) * rad,
            (start + 33.0) * one,
            (start + 34.0) * one,
            (start + 35.0) * one,
            (start + 36.0) * one
        );
    }

    static const StateTransitionMatrix get_equinoctial_stm(const double& start = 0.0)
    {
        return EquinoctialStm<frames::earth::icrf>(
            (start + 1.0) * one,
            (start + 2.0) * km,
            (start + 3.0) * km,
            (start + 4.0) * km,
            (start + 5.0) * km,
            (start + 6.0) * km / rad,
            (start + 7.0) / km,
            (start + 8.0) * one,
            (start + 9.0) * one,
            (start + 10.0) * one,
            (start + 11.0) * one,
            (start + 12.0) / rad,
            (start + 13.0) / km,
            (start + 14.0) * one,
            (start + 15.0) * one,
            (start + 16.0) * one,
            (start + 17.0) * one,
            (start + 18.0) / rad,
            (start + 19.0) / km,
            (start + 20.0) * one,
            (start + 21.0) * one,
            (start + 22.0) * one,
            (start + 23.0) * one,
            (start + 24.0) / rad,
            (start + 25.0) / km,
            (start + 26.0) * one,
            (start + 27.0) * one,
            (start + 28.0) * one,
            (start + 29.0) * one,
            (start + 30.0) / rad,
            (start + 31.0) * rad / km,
            (start + 32.0) * rad,
            (start + 33.0) * rad,
            (start + 34.0) * rad,
            (start + 35.0) * rad,
            (start + 36.0) * one
        );
    }

    const Unitless REL_TOL = 1.0e-6;

    StateTransitionMatrix _cartStm;
    StateTransitionMatrix _keplStm;
    StateTransitionMatrix _equiStm;
    Unitless _scalar = 2.0 * astrea::detail::unitless;
    Time _time       = seconds(1);
};

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

static_assert(IsStm<CartesianStm<frames::earth::icrf>>);
static_assert(IsStm<KeplerianStm<frames::earth::icrf>>);
static_assert(IsStm<EquinoctialStm<frames::earth::icrf>>);

TEST_F(StateTransitionMatrixTest, DefaultConstructor) { ASSERT_NO_THROW(StateTransitionMatrix()); }

TEST_F(StateTransitionMatrixTest, CartesianConstructor) { ASSERT_NO_THROW(get_cartesian_stm()); }

TEST_F(StateTransitionMatrixTest, KeplerianConstructor) { ASSERT_NO_THROW(get_keplerian_stm()); }

TEST_F(StateTransitionMatrixTest, EquinoctialConstructor) { ASSERT_NO_THROW(get_equinoctial_stm()); }

TEST_F(StateTransitionMatrixTest, EqualityOperator)
{
    ASSERT_TRUE(_cartStm == _cartStm);
    ASSERT_TRUE(_keplStm == _keplStm);
    ASSERT_TRUE(_equiStm == _equiStm);

    ASSERT_FALSE(_cartStm == _keplStm);
    ASSERT_FALSE(_cartStm == _equiStm);
    ASSERT_FALSE(_keplStm == _equiStm);
}

TEST_F(StateTransitionMatrixTest, Addition)
{
    ASSERT_NO_THROW(_cartStm + _cartStm);
    ASSERT_NO_THROW(_keplStm + _keplStm);
    ASSERT_NO_THROW(_equiStm + _equiStm);

    ASSERT_ANY_THROW(_cartStm + _keplStm);
    ASSERT_ANY_THROW(_cartStm + _equiStm);
    ASSERT_ANY_THROW(_keplStm + _equiStm);
}

TEST_F(StateTransitionMatrixTest, InPlaceAddition)
{
    ASSERT_NO_THROW(_cartStm += _cartStm);
    ASSERT_NO_THROW(_keplStm += _keplStm);
    ASSERT_NO_THROW(_equiStm += _equiStm);

    ASSERT_ANY_THROW(_cartStm += _keplStm);
    ASSERT_ANY_THROW(_cartStm += _equiStm);
    ASSERT_ANY_THROW(_keplStm += _equiStm);
}

TEST_F(StateTransitionMatrixTest, Subtraction)
{
    ASSERT_NO_THROW(_cartStm - _cartStm);
    ASSERT_NO_THROW(_keplStm - _keplStm);
    ASSERT_NO_THROW(_equiStm - _equiStm);

    ASSERT_ANY_THROW(_cartStm - _keplStm);
    ASSERT_ANY_THROW(_cartStm - _equiStm);
    ASSERT_ANY_THROW(_keplStm - _equiStm);
}

TEST_F(StateTransitionMatrixTest, InPlaceSubtraction)
{
    ASSERT_NO_THROW(_cartStm -= _cartStm);
    ASSERT_NO_THROW(_keplStm -= _keplStm);
    ASSERT_NO_THROW(_equiStm -= _equiStm);

    ASSERT_ANY_THROW(_cartStm -= _keplStm);
    ASSERT_ANY_THROW(_cartStm -= _equiStm);
    ASSERT_ANY_THROW(_keplStm -= _equiStm);
}

TEST_F(StateTransitionMatrixTest, Multiplication)
{
    ASSERT_NO_THROW(_cartStm * _scalar);
    ASSERT_NO_THROW(_keplStm * _scalar);
    ASSERT_NO_THROW(_equiStm * _scalar);
}

TEST_F(StateTransitionMatrixTest, InPlaceMultiplication)
{
    ASSERT_NO_THROW(_cartStm *= _scalar);
    ASSERT_NO_THROW(_keplStm *= _scalar);
    ASSERT_NO_THROW(_equiStm *= _scalar);
}

TEST_F(StateTransitionMatrixTest, ScalarDivision)
{
    ASSERT_NO_THROW(_cartStm / _scalar);
    ASSERT_NO_THROW(_keplStm / _scalar);
    ASSERT_NO_THROW(_equiStm / _scalar);
}

TEST_F(StateTransitionMatrixTest, InPlaceScalarDivision)
{
    ASSERT_NO_THROW(_cartStm /= _scalar);
    ASSERT_NO_THROW(_keplStm /= _scalar);
    ASSERT_NO_THROW(_equiStm /= _scalar);
}

// TEST_F(StateTransitionMatrixTest, DivisionByTime)
// {
//     ASSERT_NO_THROW(_cartStm / _time);
//     ASSERT_NO_THROW(_keplStm / _time);
//     ASSERT_NO_THROW(_equiStm / _time);
// }

TEST_F(StateTransitionMatrixTest, ToVector)
{
    ASSERT_NO_THROW(_cartStm.force_to_double_vector());
    ASSERT_NO_THROW(_keplStm.force_to_double_vector());
    ASSERT_NO_THROW(_equiStm.force_to_double_vector());
}

TEST_F(StateTransitionMatrixTest, Extract)
{
    ASSERT_NO_THROW(_cartStm.extract());
    ASSERT_NO_THROW(_keplStm.extract());
    ASSERT_NO_THROW(_equiStm.extract());
}

TEST_F(StateTransitionMatrixTest, Index)
{
    ASSERT_EQ(_cartStm.index(), 0);
    ASSERT_EQ(_keplStm.index(), 1);
    ASSERT_EQ(_equiStm.index(), 2);
}

TEST_F(StateTransitionMatrixTest, Stream)
{
    std::stringstream ss;
    std::stringstream exp;

    ss << _cartStm;
    exp << get_cartesian_stm();
    ASSERT_EQ(ss.str(), exp.str());

    ss.str("");
    ss << _keplStm;
    exp.str("");
    exp << get_keplerian_stm();
    ASSERT_EQ(ss.str(), exp.str());

    ss.str("");
    ss << _equiStm;
    exp.str("");
    exp << get_equinoctial_stm();
    ASSERT_EQ(ss.str(), exp.str());
}

// TEST_F(StateTransitionMatrixTest, PartialStream)
// {
//     std::stringstream ss;
//     ss << (_cartStm / _time);
//     ASSERT_FALSE(ss.str().empty());

//     ss.str("");
//     ss << (_keplStm / _time);
//     ASSERT_FALSE(ss.str().empty());

//     ss.str("");
//     ss << (_equiStm / _time);
//     ASSERT_FALSE(ss.str().empty());
// }
