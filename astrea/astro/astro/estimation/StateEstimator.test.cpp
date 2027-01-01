/*
 * The GNU Lesser General Public License (LGPL)
 *
 * Copyright (c) 2027 Jay Iuliano
 */

#include <gtest/gtest.h>

#include <astro/estimation/StateEstimator.hpp>
#include <astro/estimation/estimators/BatchLeastSquare.hpp>
#include <astro/estimation/estimators/ExtendedKalmanFilter.hpp>
#include <astro/estimation/estimators/KalmanFilter.hpp>
#include <astro/platforms/Vehicle.hpp>
#include <astro/propagation/numerical/Integrator.hpp>
#include <astro/state/dynamics/Covariance.hpp>
#include <astro/state/orbital_elements/Cartesian.hpp>
#include <astro/systems/system_utilities.hpp>
#include <astro/time/Date.hpp>
#include <tests/utilities/orbit_presets.hpp>

using namespace astrea;
using namespace astro;

namespace {

State make_state_with_covariance(const Cartesian<frames::primary>& elements, const Date& epoch)
{
    State state(elements, epoch);
    state.set_covariance(Covariance(CartesianCovariance<frames::primary>::identity()));
    return state;
}

} // namespace

class StateEstimatorTypeErasureTest : public testing::Test {
  protected:
    Date epoch = Date(J2000);

    Cartesian<frames::primary> base_elements()
    {
        return make_orbit_preset<Cartesian<frames::primary>>(OrbitPreset::LEO, get_mu<frames::primary.origin>());
    }
};

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

TEST_F(StateEstimatorTypeErasureTest, DefaultEstimatorPassesThroughMeasurements)
{
    StateEstimator estimator;
    Integrator integrator;
    Vehicle vehicle;

    StateHistory measurements;
    measurements.fast_append(make_state_with_covariance(base_elements(), epoch));

    const State initial = make_state_with_covariance(base_elements(), epoch);

    const StateHistory result = estimator.estimate(initial, measurements, integrator, vehicle);

    ASSERT_EQ(result.size(), measurements.size());
    EXPECT_EQ(result.first(), measurements.first());
}

TEST_F(StateEstimatorTypeErasureTest, ExtractsWrappedConcreteEstimator)
{
    StateEstimator estimator(KalmanFilter{});

    EXPECT_NE(estimator.extract<KalmanFilter>(), nullptr);
    EXPECT_EQ(estimator.extract<ExtendedKalmanFilter>(), nullptr);
}

TEST_F(StateEstimatorTypeErasureTest, CopyRetainsWrappedType)
{
    StateEstimator original(ExtendedKalmanFilter{});
    StateEstimator copied = original;

    EXPECT_NE(copied.extract<ExtendedKalmanFilter>(), nullptr);
    EXPECT_EQ(copied.extract<KalmanFilter>(), nullptr);
}

TEST_F(StateEstimatorTypeErasureTest, ExtractsBatchLeastSquare)
{
    StateEstimator estimator(BatchLeastSquare{});

    EXPECT_NE(estimator.extract<BatchLeastSquare>(), nullptr);
    EXPECT_EQ(estimator.extract<KalmanFilter>(), nullptr);
    EXPECT_EQ(estimator.extract<ExtendedKalmanFilter>(), nullptr);
}
