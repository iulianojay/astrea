/*
 * The GNU Lesser General Public License (LGPL)
 *
 * Copyright (c) 2027 Jay Iuliano
 */

#include <gtest/gtest.h>

#include <math/operations.hpp>
#include <units/units.hpp>

#include <astro/estimation/estimators/ExtendedKalmanFilter.hpp>
#include <astro/platforms/Vehicle.hpp>
#include <astro/propagation/numerical/Integrator.hpp>
#include <astro/state/dynamics/Covariance.hpp>
#include <astro/state/orbital_elements/Cartesian.hpp>
#include <astro/systems/system_utilities.hpp>
#include <astro/time/Date.hpp>
#include <tests/utilities/orbit_presets.hpp>

using namespace astrea;
using namespace astro;
using namespace mp_units;
using mp_units::si::unit_symbols::km;

namespace {

State make_state_with_covariance(const Cartesian<frames::primary>& elements, const Date& epoch)
{
    State state(elements, epoch);
    state.set_covariance(Covariance(CartesianCovariance<frames::primary>::identity()));
    return state;
}

} // namespace

class ExtendedKalmanFilterEstimatorTest : public testing::Test {
  protected:
    Date epoch = Date(J2000);

    Cartesian<frames::primary> base_elements()
    {
        return make_orbit_preset<Cartesian<frames::primary>>(OrbitPreset::LEO, get_mu<frames::primary.origin>());
    }

    Cartesian<frames::primary> biased_elements()
    {
        const auto base = base_elements();
        return Cartesian<frames::primary>(
            base.get_x() + 1.0 * km, base.get_y() - 0.5 * km, base.get_z() + 0.25 * km, base.get_vx(), base.get_vy(), base.get_vz()
        );
    }
};

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

TEST_F(ExtendedKalmanFilterEstimatorTest, EmptyMeasurementHistoryThrows)
{
    ExtendedKalmanFilter filter;
    Integrator integrator;
    Vehicle vehicle;

    const State initial = make_state_with_covariance(base_elements(), epoch);
    const StateHistory measurements;

    EXPECT_THROW((void)filter.estimate(initial, measurements, integrator, vehicle), std::runtime_error);
}

TEST_F(ExtendedKalmanFilterEstimatorTest, DecreasingMeasurementEpochThrows)
{
    ExtendedKalmanFilter filter;
    Integrator integrator;
    Vehicle vehicle;

    const State initial = make_state_with_covariance(base_elements(), epoch);

    StateHistory measurements;
    measurements.fast_append(make_state_with_covariance(biased_elements(), epoch - seconds(1.0)));

    EXPECT_THROW((void)filter.estimate(initial, measurements, integrator, vehicle), std::runtime_error);
}

TEST_F(ExtendedKalmanFilterEstimatorTest, UpdatePullsEstimateTowardMeasurement)
{
    ExtendedKalmanFilter filter;
    Integrator integrator;
    Vehicle vehicle;

    const State initial = make_state_with_covariance(base_elements(), epoch);

    StateHistory measurements;
    measurements.fast_append(make_state_with_covariance(biased_elements(), epoch));

    const StateHistory refined = filter.estimate(initial, measurements, integrator, vehicle);

    ASSERT_EQ(refined.size(), 1U);
    ASSERT_TRUE(refined.first().has_covariance());

    const auto predicted = initial.in_element_set<Cartesian<frames::primary>>();
    const auto measured  = measurements.first().in_element_set<Cartesian<frames::primary>>();
    const auto estimated = refined.first().in_element_set<Cartesian<frames::primary>>();

    const auto predictedPosError = (predicted.get_position() - measured.get_position()).norm();
    const auto estimatedPosError = (estimated.get_position() - measured.get_position()).norm();

    EXPECT_LT(estimatedPosError, predictedPosError);
}
