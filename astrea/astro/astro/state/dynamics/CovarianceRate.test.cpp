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

#include <astro/state/dynamics/Covariance.hpp>
#include <astro/state/dynamics/CovarianceRate.hpp>

using namespace astrea;
using namespace astro;
using namespace mp_units;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;

class CovarianceRateTest : public testing::Test {
  public:
    CovarianceRateTest() = default;

    void SetUp() override
    {
        _cartCov = get_cartesian_covariance_rate();
        _keplCov = get_keplerian_covariance_rate();
        _equiCov = get_equinoctial_covariance_rate();
    }

    static const CovarianceRate get_cartesian_covariance_rate(const double& start = 0.0)
    {
        return CartesianCovarianceRate<frames::earth::icrf>(
            (start + 1.0) * pow<2>(km) / s,
            (start + 2.0) * pow<2>(km) / s,
            (start + 3.0) * pow<2>(km) / s,
            (start + 4.0) * pow<2>(km / s),
            (start + 5.0) * pow<2>(km / s),
            (start + 6.0) * pow<2>(km / s),
            (start + 7.0) * pow<2>(km) / s,
            (start + 8.0) * pow<2>(km) / s,
            (start + 9.0) * pow<2>(km) / s,
            (start + 10.0) * pow<2>(km / s),
            (start + 11.0) * pow<2>(km / s),
            (start + 12.0) * pow<2>(km / s),
            (start + 13.0) * pow<2>(km) / s,
            (start + 14.0) * pow<2>(km) / s,
            (start + 15.0) * pow<2>(km) / s,
            (start + 16.0) * pow<2>(km / s),
            (start + 17.0) * pow<2>(km / s),
            (start + 18.0) * pow<2>(km / s),
            (start + 19.0) * pow<2>(km / s),
            (start + 20.0) * pow<2>(km / s),
            (start + 21.0) * pow<2>(km / s),
            (start + 22.0) * pow<2>(km) / pow<3>(s),
            (start + 23.0) * pow<2>(km) / pow<3>(s),
            (start + 24.0) * pow<2>(km) / pow<3>(s),
            (start + 25.0) * pow<2>(km / s),
            (start + 26.0) * pow<2>(km / s),
            (start + 27.0) * pow<2>(km / s),
            (start + 28.0) * pow<2>(km) / pow<3>(s),
            (start + 29.0) * pow<2>(km) / pow<3>(s),
            (start + 30.0) * pow<2>(km) / pow<3>(s),
            (start + 31.0) * pow<2>(km / s),
            (start + 32.0) * pow<2>(km / s),
            (start + 33.0) * pow<2>(km / s),
            (start + 34.0) * pow<2>(km) / pow<3>(s),
            (start + 35.0) * pow<2>(km) / pow<3>(s),
            (start + 36.0) * pow<2>(km) / pow<3>(s)
        );
    }

    static const CovarianceRate get_keplerian_covariance_rate(const double& start = 0.0)
    {
        return KeplerianCovarianceRate<frames::earth::icrf>(
            (start + 1.0) * pow<2>(km) / s,
            (start + 2.0) * km / s,
            (start + 3.0) * km * rad / s,
            (start + 4.0) * km * rad / s,
            (start + 5.0) * km * rad / s,
            (start + 6.0) * km * rad / s,
            (start + 7.0) * km / s,
            (start + 8.0) * one / s,
            (start + 9.0) * rad / s,
            (start + 10.0) * rad / s,
            (start + 11.0) * rad / s,
            (start + 12.0) * rad / s,
            (start + 13.0) * km * rad / s,
            (start + 14.0) * rad / s,
            (start + 15.0) * pow<2>(rad) / s,
            (start + 16.0) * pow<2>(rad) / s,
            (start + 17.0) * pow<2>(rad) / s,
            (start + 18.0) * pow<2>(rad) / s,
            (start + 19.0) * km * rad / s,
            (start + 20.0) * rad / s,
            (start + 21.0) * pow<2>(rad) / s,
            (start + 22.0) * pow<2>(rad) / s,
            (start + 23.0) * pow<2>(rad) / s,
            (start + 24.0) * pow<2>(rad) / s,
            (start + 25.0) * km * rad / s,
            (start + 26.0) * rad / s,
            (start + 27.0) * pow<2>(rad) / s,
            (start + 28.0) * pow<2>(rad) / s,
            (start + 29.0) * pow<2>(rad) / s,
            (start + 30.0) * pow<2>(rad) / s,
            (start + 31.0) * km * rad / s,
            (start + 32.0) * rad / s,
            (start + 33.0) * pow<2>(rad) / s,
            (start + 34.0) * pow<2>(rad) / s,
            (start + 35.0) * pow<2>(rad) / s,
            (start + 36.0) * pow<2>(rad) / s
        );
    }

    static const CovarianceRate get_equinoctial_covariance_rate(const double& start = 0.0)
    {
        return EquinoctialCovarianceRate<frames::earth::icrf>(
            (start + 1.0) * pow<2>(km) / s,
            (start + 2.0) * km / s,
            (start + 3.0) * km / s,
            (start + 4.0) * km / s,
            (start + 5.0) * km / s,
            (start + 6.0) * km * rad / s,
            (start + 7.0) * km / s,
            (start + 8.0) * one / s,
            (start + 9.0) * one / s,
            (start + 10.0) * one / s,
            (start + 11.0) * one / s,
            (start + 12.0) * rad / s,
            (start + 13.0) * km / s,
            (start + 14.0) * one / s,
            (start + 15.0) * one / s,
            (start + 16.0) * one / s,
            (start + 17.0) * one / s,
            (start + 18.0) * rad / s,
            (start + 19.0) * km / s,
            (start + 20.0) * one / s,
            (start + 21.0) * one / s,
            (start + 22.0) * one / s,
            (start + 23.0) * one / s,
            (start + 24.0) * rad / s,
            (start + 25.0) * km / s,
            (start + 26.0) * one / s,
            (start + 27.0) * one / s,
            (start + 28.0) * one / s,
            (start + 29.0) * one / s,
            (start + 30.0) * rad / s,
            (start + 31.0) * km * rad / s,
            (start + 32.0) * rad / s,
            (start + 33.0) * rad / s,
            (start + 34.0) * rad / s,
            (start + 35.0) * rad / s,
            (start + 36.0) * pow<2>(rad) / s
        );
    }

    const Unitless REL_TOL = 1.0e-6;

    CovarianceRate _cartCov;
    CovarianceRate _keplCov;
    CovarianceRate _equiCov;
    Unitless _scalar = 2.0 * astrea::detail::unitless;
    Time _time       = seconds(1);
};

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

static_assert(IsCovarianceRate<CartesianCovarianceRate<frames::earth::icrf>>);
static_assert(IsCovarianceRate<KeplerianCovarianceRate<frames::earth::icrf>>);
static_assert(IsCovarianceRate<EquinoctialCovarianceRate<frames::earth::icrf>>);

TEST_F(CovarianceRateTest, DefaultConstructor) { ASSERT_NO_THROW(CovarianceRate()); }

TEST_F(CovarianceRateTest, CartesianConstructor) { ASSERT_NO_THROW(get_cartesian_covariance_rate()); }

TEST_F(CovarianceRateTest, KeplerianConstructor) { ASSERT_NO_THROW(get_keplerian_covariance_rate()); }

TEST_F(CovarianceRateTest, EquinoctialConstructor) { ASSERT_NO_THROW(get_equinoctial_covariance_rate()); }

TEST_F(CovarianceRateTest, EqualityOperator)
{
    ASSERT_TRUE(_cartCov == _cartCov);
    ASSERT_TRUE(_keplCov == _keplCov);
    ASSERT_TRUE(_equiCov == _equiCov);

    ASSERT_FALSE(_cartCov == _keplCov);
    ASSERT_FALSE(_cartCov == _equiCov);
    ASSERT_FALSE(_keplCov == _equiCov);
}

TEST_F(CovarianceRateTest, Addition)
{
    ASSERT_NO_THROW(_cartCov + _cartCov);
    ASSERT_NO_THROW(_keplCov + _keplCov);
    ASSERT_NO_THROW(_equiCov + _equiCov);

    ASSERT_ANY_THROW(_cartCov + _keplCov);
    ASSERT_ANY_THROW(_cartCov + _equiCov);
    ASSERT_ANY_THROW(_keplCov + _equiCov);
}

TEST_F(CovarianceRateTest, InPlaceAddition)
{
    ASSERT_NO_THROW(_cartCov += _cartCov);
    ASSERT_NO_THROW(_keplCov += _keplCov);
    ASSERT_NO_THROW(_equiCov += _equiCov);

    ASSERT_ANY_THROW(_cartCov += _keplCov);
    ASSERT_ANY_THROW(_cartCov += _equiCov);
    ASSERT_ANY_THROW(_keplCov += _equiCov);
}

TEST_F(CovarianceRateTest, Subtraction)
{
    ASSERT_NO_THROW(_cartCov - _cartCov);
    ASSERT_NO_THROW(_keplCov - _keplCov);
    ASSERT_NO_THROW(_equiCov - _equiCov);

    ASSERT_ANY_THROW(_cartCov - _keplCov);
    ASSERT_ANY_THROW(_cartCov - _equiCov);
    ASSERT_ANY_THROW(_keplCov - _equiCov);
}

TEST_F(CovarianceRateTest, InPlaceSubtraction)
{
    ASSERT_NO_THROW(_cartCov -= _cartCov);
    ASSERT_NO_THROW(_keplCov -= _keplCov);
    ASSERT_NO_THROW(_equiCov -= _equiCov);

    ASSERT_ANY_THROW(_cartCov -= _keplCov);
    ASSERT_ANY_THROW(_cartCov -= _equiCov);
    ASSERT_ANY_THROW(_keplCov -= _equiCov);
}

TEST_F(CovarianceRateTest, Multiplication)
{
    ASSERT_NO_THROW(_cartCov * _scalar);
    ASSERT_NO_THROW(_keplCov * _scalar);
    ASSERT_NO_THROW(_equiCov * _scalar);
}

TEST_F(CovarianceRateTest, InPlaceMultiplication)
{
    ASSERT_NO_THROW(_cartCov *= _scalar);
    ASSERT_NO_THROW(_keplCov *= _scalar);
    ASSERT_NO_THROW(_equiCov *= _scalar);
}

TEST_F(CovarianceRateTest, ScalarDivision)
{
    ASSERT_NO_THROW(_cartCov / _scalar);
    ASSERT_NO_THROW(_keplCov / _scalar);
    ASSERT_NO_THROW(_equiCov / _scalar);
}

TEST_F(CovarianceRateTest, InPlaceScalarDivision)
{
    ASSERT_NO_THROW(_cartCov /= _scalar);
    ASSERT_NO_THROW(_keplCov /= _scalar);
    ASSERT_NO_THROW(_equiCov /= _scalar);
}

// TEST_F(CovarianceRateTest, DivisionByTime)
// {
//     ASSERT_NO_THROW(_cartCov / _time);
//     ASSERT_NO_THROW(_keplCov / _time);
//     ASSERT_NO_THROW(_equiCov / _time);
// }

TEST_F(CovarianceRateTest, ToVector)
{
    ASSERT_NO_THROW(_cartCov.force_to_double_vector());
    ASSERT_NO_THROW(_keplCov.force_to_double_vector());
    ASSERT_NO_THROW(_equiCov.force_to_double_vector());
}

TEST_F(CovarianceRateTest, Extract)
{
    ASSERT_NO_THROW(_cartCov.extract());
    ASSERT_NO_THROW(_keplCov.extract());
    ASSERT_NO_THROW(_equiCov.extract());
}

TEST_F(CovarianceRateTest, Index)
{
    ASSERT_EQ(_cartCov.index(), 0);
    ASSERT_EQ(_keplCov.index(), 1);
    ASSERT_EQ(_equiCov.index(), 2);
}

TEST_F(CovarianceRateTest, Stream)
{
    std::stringstream ss;
    std::stringstream exp;

    ss << _cartCov;
    exp << get_cartesian_covariance_rate();
    ASSERT_EQ(ss.str(), exp.str());

    ss.str("");
    ss << _keplCov;
    exp.str("");
    exp << get_keplerian_covariance_rate();
    ASSERT_EQ(ss.str(), exp.str());

    ss.str("");
    ss << _equiCov;
    exp.str("");
    exp << get_equinoctial_covariance_rate();
    ASSERT_EQ(ss.str(), exp.str());
}

// TEST_F(CovarianceRateTest, PartialStream)
// {
//     std::stringstream ss;
//     ss << (_cartCov / _time);
//     ASSERT_FALSE(ss.str().empty());

//     ss.str("");
//     ss << (_keplCov / _time);
//     ASSERT_FALSE(ss.str().empty());

//     ss.str("");
//     ss << (_equiCov / _time);
//     ASSERT_FALSE(ss.str().empty());
// }
