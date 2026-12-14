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
#include <astro/state/dynamics/Jacobian.hpp>

using namespace astrea;
using namespace astro;
using namespace mp_units;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;

class JacobianTest : public testing::Test {
  public:
    JacobianTest() = default;

    void SetUp() override
    {
        _cartJac = get_cartesian_jacobian();
        _keplJac = get_keplerian_jacobian();
        _equiJac = get_equinoctial_jacobian();
    }

    static const Jacobian get_cartesian_jacobian(const double& start = 0.0)
    {
        return CartesianJacobian<frames::earth::icrf>(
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

    static const Jacobian get_keplerian_jacobian(const double& start = 0.0)
    {
        return KeplerianJacobian<frames::earth::icrf>(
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

    static const Jacobian get_equinoctial_jacobian(const double& start = 0.0)
    {
        return EquinoctialJacobian<frames::earth::icrf>(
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

    static const Covariance get_cartesian_covariance(const double& start = 0.0)
    {
        return CartesianCovariance<frames::earth::icrf>(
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

    static const Covariance get_keplerian_covariance(const double& start = 0.0)
    {
        return KeplerianCovariance<frames::earth::icrf>(
            (start + 1.0) * pow<2>(km),
            (start + 2.0) * km,
            (start + 3.0) * km * rad,
            (start + 4.0) * km * rad,
            (start + 5.0) * km * rad,
            (start + 6.0) * km * rad,
            (start + 7.0) * km,
            (start + 8.0) * one,
            (start + 9.0) * rad,
            (start + 10.0) * rad,
            (start + 11.0) * rad,
            (start + 12.0) * rad,
            (start + 13.0) * km * rad,
            (start + 14.0) * rad,
            (start + 15.0) * pow<2>(rad),
            (start + 16.0) * pow<2>(rad),
            (start + 17.0) * pow<2>(rad),
            (start + 18.0) * pow<2>(rad),
            (start + 19.0) * km * rad,
            (start + 20.0) * rad,
            (start + 21.0) * pow<2>(rad),
            (start + 22.0) * pow<2>(rad),
            (start + 23.0) * pow<2>(rad),
            (start + 24.0) * pow<2>(rad),
            (start + 25.0) * km * rad,
            (start + 26.0) * rad,
            (start + 27.0) * pow<2>(rad),
            (start + 28.0) * pow<2>(rad),
            (start + 29.0) * pow<2>(rad),
            (start + 30.0) * pow<2>(rad),
            (start + 31.0) * km * rad,
            (start + 32.0) * rad,
            (start + 33.0) * pow<2>(rad),
            (start + 34.0) * pow<2>(rad),
            (start + 35.0) * pow<2>(rad),
            (start + 36.0) * pow<2>(rad)
        );
    }

    static const Covariance get_equinoctial_covariance(const double& start = 0.0)
    {
        return EquinoctialCovariance<frames::earth::icrf>(
            (start + 1.0) * pow<2>(km),
            (start + 2.0) * km,
            (start + 3.0) * km,
            (start + 4.0) * km,
            (start + 5.0) * km,
            (start + 6.0) * km * rad,
            (start + 7.0) * km,
            (start + 8.0) * one,
            (start + 9.0) * one,
            (start + 10.0) * one,
            (start + 11.0) * one,
            (start + 12.0) * rad,
            (start + 13.0) * km,
            (start + 14.0) * one,
            (start + 15.0) * one,
            (start + 16.0) * one,
            (start + 17.0) * one,
            (start + 18.0) * rad,
            (start + 19.0) * km,
            (start + 20.0) * one,
            (start + 21.0) * one,
            (start + 22.0) * one,
            (start + 23.0) * one,
            (start + 24.0) * rad,
            (start + 25.0) * km,
            (start + 26.0) * one,
            (start + 27.0) * one,
            (start + 28.0) * one,
            (start + 29.0) * one,
            (start + 30.0) * rad,
            (start + 31.0) * km * rad,
            (start + 32.0) * rad,
            (start + 33.0) * rad,
            (start + 34.0) * rad,
            (start + 35.0) * rad,
            (start + 36.0) * pow<2>(rad)
        );
    }

    const CovarianceRate calculate_covariance_rate(const Jacobian& jacobian, const Covariance& covariance)
    {
        return std::visit(
            [&jacobian, &covariance](const auto& jac, const auto& cov) -> CovarianceRate {
                using JacobianT   = std::remove_cvref_t<decltype(jac)>;
                using CovarianceT = std::remove_cvref_t<decltype(cov)>;
                using JacStateT   = typename JacobianT::StateType;
                using CovStateT   = typename CovarianceT::StateType;

                static constexpr auto jacFrame = JacobianT::frame;
                static constexpr auto covFrame = CovarianceT::frame;

                const auto jacMat = jac.force_to_element_matrix();
                const auto covMat = cov.force_to_element_matrix();

                if constexpr (IsSameDerivedType<JacStateT, Cartesian<jacFrame>> &&
                              IsSameDerivedType<CovStateT, Cartesian<covFrame>>) {

                    const auto result = jacMat * covMat + covMat * jacMat.transpose();

                    return CartesianCovarianceRate<jacFrame>(result);
                }
                else if constexpr (IsSameDerivedType<JacStateT, Keplerian<jacFrame>> &&
                                   IsSameDerivedType<CovStateT, Keplerian<covFrame>>) {

                    const auto result = jacMat * covMat + covMat * jacMat.transpose();

                    return KeplerianCovarianceRate<jacFrame>(result);
                }
                else if constexpr (IsSameDerivedType<JacStateT, Equinoctial<jacFrame>> &&
                                   IsSameDerivedType<CovStateT, Equinoctial<covFrame>>) {

                    const auto result = jacMat * covMat + covMat * jacMat.transpose();

                    return EquinoctialCovarianceRate<jacFrame>(result);
                }
                else {
                    throw std::runtime_error("Unsupported Jacobian state type for covariance rate computation.");
                }
            },
            jacobian.extract(),
            covariance.extract()
        );
    }

    const Unitless REL_TOL = 1.0e-6;

    Jacobian _cartJac;
    Jacobian _keplJac;
    Jacobian _equiJac;
    Unitless _scalar = 2.0 * astrea::detail::unitless;
    Time _time       = seconds(1);
};

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

static_assert(IsJacobian<CartesianJacobian<frames::earth::icrf>>);
static_assert(IsJacobian<KeplerianJacobian<frames::earth::icrf>>);
static_assert(IsJacobian<EquinoctialJacobian<frames::earth::icrf>>);

TEST_F(JacobianTest, DefaultConstructor) { ASSERT_NO_THROW(Jacobian()); }

TEST_F(JacobianTest, CartesianConstructor) { ASSERT_NO_THROW(get_cartesian_jacobian()); }

TEST_F(JacobianTest, KeplerianConstructor) { ASSERT_NO_THROW(get_keplerian_jacobian()); }

TEST_F(JacobianTest, EquinoctialConstructor) { ASSERT_NO_THROW(get_equinoctial_jacobian()); }

TEST_F(JacobianTest, EqualityOperator)
{
    ASSERT_TRUE(_cartJac == _cartJac);
    ASSERT_TRUE(_keplJac == _keplJac);
    ASSERT_TRUE(_equiJac == _equiJac);

    ASSERT_FALSE(_cartJac == _keplJac);
    ASSERT_FALSE(_cartJac == _equiJac);
    ASSERT_FALSE(_keplJac == _equiJac);
}

TEST_F(JacobianTest, Addition)
{
    ASSERT_NO_THROW(_cartJac + _cartJac);
    ASSERT_NO_THROW(_keplJac + _keplJac);
    ASSERT_NO_THROW(_equiJac + _equiJac);

    ASSERT_ANY_THROW(_cartJac + _keplJac);
    ASSERT_ANY_THROW(_cartJac + _equiJac);
    ASSERT_ANY_THROW(_keplJac + _equiJac);
}

TEST_F(JacobianTest, InPlaceAddition)
{
    ASSERT_NO_THROW(_cartJac += _cartJac);
    ASSERT_NO_THROW(_keplJac += _keplJac);
    ASSERT_NO_THROW(_equiJac += _equiJac);

    ASSERT_ANY_THROW(_cartJac += _keplJac);
    ASSERT_ANY_THROW(_cartJac += _equiJac);
    ASSERT_ANY_THROW(_keplJac += _equiJac);
}

TEST_F(JacobianTest, Subtraction)
{
    ASSERT_NO_THROW(_cartJac - _cartJac);
    ASSERT_NO_THROW(_keplJac - _keplJac);
    ASSERT_NO_THROW(_equiJac - _equiJac);

    ASSERT_ANY_THROW(_cartJac - _keplJac);
    ASSERT_ANY_THROW(_cartJac - _equiJac);
    ASSERT_ANY_THROW(_keplJac - _equiJac);
}

TEST_F(JacobianTest, InPlaceSubtraction)
{
    ASSERT_NO_THROW(_cartJac -= _cartJac);
    ASSERT_NO_THROW(_keplJac -= _keplJac);
    ASSERT_NO_THROW(_equiJac -= _equiJac);

    ASSERT_ANY_THROW(_cartJac -= _keplJac);
    ASSERT_ANY_THROW(_cartJac -= _equiJac);
    ASSERT_ANY_THROW(_keplJac -= _equiJac);
}

TEST_F(JacobianTest, Multiplication)
{
    ASSERT_NO_THROW(_cartJac * _scalar);
    ASSERT_NO_THROW(_keplJac * _scalar);
    ASSERT_NO_THROW(_equiJac * _scalar);
}

TEST_F(JacobianTest, InPlaceMultiplication)
{
    ASSERT_NO_THROW(_cartJac *= _scalar);
    ASSERT_NO_THROW(_keplJac *= _scalar);
    ASSERT_NO_THROW(_equiJac *= _scalar);
}

TEST_F(JacobianTest, ScalarDivision)
{
    ASSERT_NO_THROW(_cartJac / _scalar);
    ASSERT_NO_THROW(_keplJac / _scalar);
    ASSERT_NO_THROW(_equiJac / _scalar);
}

TEST_F(JacobianTest, InPlaceScalarDivision)
{
    ASSERT_NO_THROW(_cartJac /= _scalar);
    ASSERT_NO_THROW(_keplJac /= _scalar);
    ASSERT_NO_THROW(_equiJac /= _scalar);
}

TEST_F(JacobianTest, ToVector)
{
    ASSERT_NO_THROW(_cartJac.force_to_double_vector());
    ASSERT_NO_THROW(_keplJac.force_to_double_vector());
    ASSERT_NO_THROW(_equiJac.force_to_double_vector());
}

TEST_F(JacobianTest, Extract)
{
    ASSERT_NO_THROW(_cartJac.extract());
    ASSERT_NO_THROW(_keplJac.extract());
    ASSERT_NO_THROW(_equiJac.extract());
}

TEST_F(JacobianTest, Index)
{
    ASSERT_EQ(_cartJac.index(), 0);
    ASSERT_EQ(_keplJac.index(), 1);
    ASSERT_EQ(_equiJac.index(), 2);
}

TEST_F(JacobianTest, Stream)
{
    std::stringstream ss;
    std::stringstream exp;

    ss << _cartJac;
    exp << get_cartesian_jacobian();
    ASSERT_EQ(ss.str(), exp.str());

    ss.str("");
    ss << _keplJac;
    exp.str("");
    exp << get_keplerian_jacobian();
    ASSERT_EQ(ss.str(), exp.str());

    ss.str("");
    ss << _equiJac;
    exp.str("");
    exp << get_equinoctial_jacobian();
    ASSERT_EQ(ss.str(), exp.str());
}

TEST_F(JacobianTest, CovarianceRateComputation)
{
    Jacobian jacobian     = get_cartesian_jacobian();
    Covariance covariance = get_cartesian_covariance();

    CovarianceRate rate = calculate_covariance_rate(jacobian, covariance);

    jacobian   = get_keplerian_jacobian();
    covariance = get_keplerian_covariance();

    rate = calculate_covariance_rate(jacobian, covariance);

    jacobian   = get_equinoctial_jacobian();
    covariance = get_equinoctial_covariance();

    rate = calculate_covariance_rate(jacobian, covariance);
}