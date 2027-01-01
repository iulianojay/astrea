/*
 * The GNU Lesser General Public License (LGPL)
 *
 * Copyright (c) 2027 Jay Iuliano
 */

#include <gtest/gtest.h>

#include <math/operations.hpp>

#include <astro/estimation/EstimatorDiagnostics.hpp>
#include <astro/platforms/Vehicle.hpp>
#include <astro/propagation/numerical/Integrator.hpp>
#include <astro/state/dynamics/Covariance.hpp>
#include <astro/state/orbital_elements/Cartesian.hpp>
#include <astro/time/Date.hpp>
#include <tests/utilities/orbit_presets.hpp>
#include <units/units.hpp>

using namespace astrea;
using namespace astro;
using namespace mp_units;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::s;

namespace {

State make_state_with_covariance(const Cartesian<frames::primary>& elements, const Date& epoch)
{
    State state(elements, epoch);
    state.set_covariance(Covariance(CartesianCovariance<frames::primary>::identity()));
    return state;
}

} // namespace

class EstimatorDiagnosticsTest : public testing::Test {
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

TEST_F(EstimatorDiagnosticsTest, EmptyEstimatedHistoryThrows)
{
    Integrator integrator;
    Vehicle vehicle;

    const State initial = make_state_with_covariance(base_elements(), epoch);

    StateHistory referenceHistory;
    referenceHistory.fast_append(make_state_with_covariance(base_elements(), epoch));

    StateHistory measurementHistory = referenceHistory;
    StateHistory estimatedHistory;

    auto covarianceExtractor = [](const Covariance& covariance) {
        return std::get<CartesianCovariance<frames::primary>>(covariance.extract()).force_to_element_matrix();
    };

    EXPECT_THROW(
        (void)estimation::evaluate_estimator_output<Cartesian<frames::primary>>(
            initial, referenceHistory, measurementHistory, estimatedHistory, integrator, vehicle, covarianceExtractor
        ),
        std::runtime_error
    );
}

TEST_F(EstimatorDiagnosticsTest, PerfectEstimateProducesZeroErrorMetrics)
{
    Integrator integrator;
    Vehicle vehicle;

    const State sample = make_state_with_covariance(base_elements(), epoch);

    StateHistory referenceHistory;
    referenceHistory.fast_append(sample);

    StateHistory measurementHistory;
    measurementHistory.fast_append(sample);

    StateHistory estimatedHistory;
    estimatedHistory.fast_append(sample);

    const State initial = sample;

    auto covarianceExtractor = [](const Covariance& covariance) {
        return std::get<CartesianCovariance<frames::primary>>(covariance.extract()).force_to_element_matrix();
    };

    const auto summary = estimation::evaluate_estimator_output<Cartesian<frames::primary>>(
        initial, referenceHistory, measurementHistory, estimatedHistory, integrator, vehicle, covarianceExtractor
    );

    EXPECT_EQ(summary.sampleCount, 1U);
    EXPECT_TRUE(math::nearly_equal(summary.averageNis, 0.0 * one));
    EXPECT_TRUE(math::nearly_equal(summary.averageNees, 0.0 * one));
    EXPECT_TRUE(math::nearly_equal(summary.measuredPositionRmse, 0.0 * km));
    EXPECT_TRUE(math::nearly_equal(summary.estimatedPositionRmse, 0.0 * km));
    EXPECT_TRUE(math::nearly_equal(summary.measuredVelocityRmse, 0.0 * km / s));
    EXPECT_TRUE(math::nearly_equal(summary.estimatedVelocityRmse, 0.0 * km / s));
}
