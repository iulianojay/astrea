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

class StateTransitionMatrixRateTest : public testing::Test {
  public:
    StateTransitionMatrixRateTest() = default;

    void SetUp() override
    {
        _cartStmRate = get_cartesian_stm_rate();
        _keplStmRate = get_keplerian_stm_rate();
        _equiStmRate = get_equinoctial_stm_rate();
    }

    static const StateTransitionMatrixRate get_cartesian_stm_rate(const double& start = 0.0)
    {
        return CartesianStmRate<frames::earth::icrf>(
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
            (start + 19.0) / pow<2>(s),
            (start + 20.0) / pow<2>(s),
            (start + 21.0) / pow<2>(s),
            (start + 22.0) / s,
            (start + 23.0) / s,
            (start + 24.0) / s,
            (start + 25.0) / pow<2>(s),
            (start + 26.0) / pow<2>(s),
            (start + 27.0) / pow<2>(s),
            (start + 28.0) / s,
            (start + 29.0) / s,
            (start + 30.0) / s,
            (start + 31.0) / pow<2>(s),
            (start + 32.0) / pow<2>(s),
            (start + 33.0) / pow<2>(s),
            (start + 34.0) / s,
            (start + 35.0) / s,
            (start + 36.0) / s
        );
    }

    static const StateTransitionMatrixRate get_keplerian_stm_rate(const double& start = 0.0)
    {
        return KeplerianStmRate<frames::earth::icrf>(
            (start + 1.0) / s,
            (start + 2.0) * km / s,
            (start + 3.0) * km / (rad * s),
            (start + 4.0) * km / (rad * s),
            (start + 5.0) * km / (rad * s),
            (start + 6.0) * km / (rad * s),
            (start + 7.0) / (km * s),
            (start + 8.0) / s,
            (start + 9.0) / (rad * s),
            (start + 10.0) / (rad * s),
            (start + 11.0) / (rad * s),
            (start + 12.0) / (rad * s),
            (start + 13.0) * rad / (km * s),
            (start + 14.0) * rad / s,
            (start + 15.0) / s,
            (start + 16.0) / s,
            (start + 17.0) / s,
            (start + 18.0) / s,
            (start + 19.0) * rad / (km * s),
            (start + 20.0) * rad / s,
            (start + 21.0) / s,
            (start + 22.0) / s,
            (start + 23.0) / s,
            (start + 24.0) / s,
            (start + 25.0) * rad / (km * s),
            (start + 26.0) * rad / s,
            (start + 27.0) / s,
            (start + 28.0) / s,
            (start + 29.0) / s,
            (start + 30.0) / s,
            (start + 31.0) * rad / (km * s),
            (start + 32.0) * rad / s,
            (start + 33.0) / s,
            (start + 34.0) / s,
            (start + 35.0) / s,
            (start + 36.0) / s
        );
    }

    static const StateTransitionMatrixRate get_equinoctial_stm_rate(const double& start = 0.0)
    {
        return EquinoctialStmRate<frames::earth::icrf>(
            (start + 1.0) / s,
            (start + 2.0) * km / s,
            (start + 3.0) * km / s,
            (start + 4.0) * km / s,
            (start + 5.0) * km / s,
            (start + 6.0) * km / (rad * s),
            (start + 7.0) / (km * s),
            (start + 8.0) / s,
            (start + 9.0) / s,
            (start + 10.0) / s,
            (start + 11.0) / s,
            (start + 12.0) / (rad * s),
            (start + 13.0) / (km * s),
            (start + 14.0) / s,
            (start + 15.0) / s,
            (start + 16.0) / s,
            (start + 17.0) / s,
            (start + 18.0) / (rad * s),
            (start + 19.0) / (km * s),
            (start + 20.0) / s,
            (start + 21.0) / s,
            (start + 22.0) / s,
            (start + 23.0) / s,
            (start + 24.0) / (rad * s),
            (start + 25.0) / (km * s),
            (start + 26.0) / s,
            (start + 27.0) / s,
            (start + 28.0) / s,
            (start + 29.0) / s,
            (start + 30.0) / (rad * s),
            (start + 31.0) * rad / (km * s),
            (start + 32.0) * rad / s,
            (start + 33.0) * rad / s,
            (start + 34.0) * rad / s,
            (start + 35.0) * rad / s,
            (start + 36.0) / s
        );
    }

    const Unitless REL_TOL = 1.0e-6;

    StateTransitionMatrixRate _cartStmRate;
    StateTransitionMatrixRate _keplStmRate;
    StateTransitionMatrixRate _equiStmRate;
    Unitless _scalar = 2.0 * astrea::detail::unitless;
    Time _time       = seconds(1);
};

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

static_assert(IsStmRate<CartesianStmRate<frames::earth::icrf>>);
static_assert(IsStmRate<KeplerianStmRate<frames::earth::icrf>>);
static_assert(IsStmRate<EquinoctialStmRate<frames::earth::icrf>>);

TEST_F(StateTransitionMatrixRateTest, DefaultConstructor) { ASSERT_NO_THROW(StateTransitionMatrixRate()); }

TEST_F(StateTransitionMatrixRateTest, CartesianConstructor) { ASSERT_NO_THROW(get_cartesian_stm_rate()); }

TEST_F(StateTransitionMatrixRateTest, KeplerianConstructor) { ASSERT_NO_THROW(get_keplerian_stm_rate()); }

TEST_F(StateTransitionMatrixRateTest, EquinoctialConstructor) { ASSERT_NO_THROW(get_equinoctial_stm_rate()); }

TEST_F(StateTransitionMatrixRateTest, EqualityOperator)
{
    ASSERT_TRUE(_cartStmRate == _cartStmRate);
    ASSERT_TRUE(_keplStmRate == _keplStmRate);
    ASSERT_TRUE(_equiStmRate == _equiStmRate);

    ASSERT_FALSE(_cartStmRate == _keplStmRate);
    ASSERT_FALSE(_cartStmRate == _equiStmRate);
    ASSERT_FALSE(_keplStmRate == _equiStmRate);
}

TEST_F(StateTransitionMatrixRateTest, Addition)
{
    ASSERT_NO_THROW(_cartStmRate + _cartStmRate);
    ASSERT_NO_THROW(_keplStmRate + _keplStmRate);
    ASSERT_NO_THROW(_equiStmRate + _equiStmRate);

    ASSERT_ANY_THROW(_cartStmRate + _keplStmRate);
    ASSERT_ANY_THROW(_cartStmRate + _equiStmRate);
    ASSERT_ANY_THROW(_keplStmRate + _equiStmRate);
}

TEST_F(StateTransitionMatrixRateTest, InPlaceAddition)
{
    ASSERT_NO_THROW(_cartStmRate += _cartStmRate);
    ASSERT_NO_THROW(_keplStmRate += _keplStmRate);
    ASSERT_NO_THROW(_equiStmRate += _equiStmRate);

    ASSERT_ANY_THROW(_cartStmRate += _keplStmRate);
    ASSERT_ANY_THROW(_cartStmRate += _equiStmRate);
    ASSERT_ANY_THROW(_keplStmRate += _equiStmRate);
}

TEST_F(StateTransitionMatrixRateTest, Subtraction)
{
    ASSERT_NO_THROW(_cartStmRate - _cartStmRate);
    ASSERT_NO_THROW(_keplStmRate - _keplStmRate);
    ASSERT_NO_THROW(_equiStmRate - _equiStmRate);

    ASSERT_ANY_THROW(_cartStmRate - _keplStmRate);
    ASSERT_ANY_THROW(_cartStmRate - _equiStmRate);
    ASSERT_ANY_THROW(_keplStmRate - _equiStmRate);
}

TEST_F(StateTransitionMatrixRateTest, InPlaceSubtraction)
{
    ASSERT_NO_THROW(_cartStmRate -= _cartStmRate);
    ASSERT_NO_THROW(_keplStmRate -= _keplStmRate);
    ASSERT_NO_THROW(_equiStmRate -= _equiStmRate);

    ASSERT_ANY_THROW(_cartStmRate -= _keplStmRate);
    ASSERT_ANY_THROW(_cartStmRate -= _equiStmRate);
    ASSERT_ANY_THROW(_keplStmRate -= _equiStmRate);
}

TEST_F(StateTransitionMatrixRateTest, Multiplication)
{
    ASSERT_NO_THROW(_cartStmRate * _scalar);
    ASSERT_NO_THROW(_keplStmRate * _scalar);
    ASSERT_NO_THROW(_equiStmRate * _scalar);
}

TEST_F(StateTransitionMatrixRateTest, InPlaceMultiplication)
{
    ASSERT_NO_THROW(_cartStmRate *= _scalar);
    ASSERT_NO_THROW(_keplStmRate *= _scalar);
    ASSERT_NO_THROW(_equiStmRate *= _scalar);
}

TEST_F(StateTransitionMatrixRateTest, ScalarDivision)
{
    ASSERT_NO_THROW(_cartStmRate / _scalar);
    ASSERT_NO_THROW(_keplStmRate / _scalar);
    ASSERT_NO_THROW(_equiStmRate / _scalar);
}

TEST_F(StateTransitionMatrixRateTest, InPlaceScalarDivision)
{
    ASSERT_NO_THROW(_cartStmRate /= _scalar);
    ASSERT_NO_THROW(_keplStmRate /= _scalar);
    ASSERT_NO_THROW(_equiStmRate /= _scalar);
}

TEST_F(StateTransitionMatrixRateTest, ToVector)
{
    ASSERT_NO_THROW(_cartStmRate.force_to_double_vector());
    ASSERT_NO_THROW(_keplStmRate.force_to_double_vector());
    ASSERT_NO_THROW(_equiStmRate.force_to_double_vector());
}

TEST_F(StateTransitionMatrixRateTest, Extract)
{
    ASSERT_NO_THROW(_cartStmRate.extract());
    ASSERT_NO_THROW(_keplStmRate.extract());
    ASSERT_NO_THROW(_equiStmRate.extract());
}

TEST_F(StateTransitionMatrixRateTest, Index)
{
    ASSERT_EQ(_cartStmRate.index(), 0);
    ASSERT_EQ(_keplStmRate.index(), 1);
    ASSERT_EQ(_equiStmRate.index(), 2);
}

TEST_F(StateTransitionMatrixRateTest, Stream)
{
    std::stringstream ss;
    std::stringstream exp;

    ss << _cartStmRate;
    exp << get_cartesian_stm_rate();
    ASSERT_EQ(ss.str(), exp.str());

    ss.str("");
    ss << _keplStmRate;
    exp.str("");
    exp << get_keplerian_stm_rate();
    ASSERT_EQ(ss.str(), exp.str());

    ss.str("");
    ss << _equiStmRate;
    exp.str("");
    exp << get_equinoctial_stm_rate();
    ASSERT_EQ(ss.str(), exp.str());
}
