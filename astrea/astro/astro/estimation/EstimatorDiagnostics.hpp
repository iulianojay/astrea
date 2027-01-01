/**
 * @file EstimatorDiagnostics.hpp
 * @brief Reusable diagnostics utilities for state estimator outputs.
 */
#pragma once

#include <cstddef>
#include <optional>
#include <stdexcept>

#include <astro/astro.fwd.hpp>
#include <astro/platforms/Vehicle.hpp>
#include <astro/propagation/numerical/Integrator.hpp>
#include <astro/state/State.hpp>
#include <astro/state/StateHistory.hpp>

namespace astrea {
namespace astro {
namespace estimation {

template <typename PositionRmseT, typename VelocityRmseT>
struct EstimatorDiagnosticsSummary {
    PositionRmseT measuredPositionRmse;
    PositionRmseT estimatedPositionRmse;
    VelocityRmseT measuredVelocityRmse;
    VelocityRmseT estimatedVelocityRmse;
    Unitless averageNis;
    Unitless averageNees;
    std::size_t sampleCount;
};

template <typename ElementsT, typename CovarianceMatrixExtractorFn>
auto evaluate_estimator_output(
    const State& initialState,
    const StateHistory& referenceHistory,
    const StateHistory& measurementHistory,
    const StateHistory& estimatedHistory,
    Integrator& integrator,
    Vehicle vehicle,
    CovarianceMatrixExtractorFn covarianceMatrixExtractor
)
{
    if (estimatedHistory.empty()) {
        throw std::runtime_error("Cannot evaluate estimator diagnostics with an empty estimated history.");
    }

    std::optional<decltype((std::declval<ElementsT>().get_position().norm()) * (std::declval<ElementsT>().get_position().norm()))> measuredPosSqErrSum;
    std::optional<decltype((std::declval<ElementsT>().get_velocity().norm()) * (std::declval<ElementsT>().get_velocity().norm()))> measuredVelSqErrSum;
    std::optional<decltype((std::declval<ElementsT>().get_position().norm()) * (std::declval<ElementsT>().get_position().norm()))> estimatedPosSqErrSum;
    std::optional<decltype((std::declval<ElementsT>().get_velocity().norm()) * (std::declval<ElementsT>().get_velocity().norm()))> estimatedVelSqErrSum;

    auto nisSum          = 0.0 * mp_units::one;
    auto neesSum         = 0.0 * mp_units::one;
    std::size_t nSamples = 0;

    State posteriorForDiag = initialState;

    for (const State& estimatedStateRaw : estimatedHistory) {
        const Date& date = estimatedStateRaw.get_epoch();

        const auto reference = referenceHistory.get_state_at(date).template in_element_set<ElementsT>();
        const auto measured  = measurementHistory.get_state_at(date).template in_element_set<ElementsT>();
        const auto estimated = estimatedStateRaw.template in_element_set<ElementsT>();

        const auto measuredPosErr  = (measured.get_position() - reference.get_position()).norm();
        const auto measuredVelErr  = (measured.get_velocity() - reference.get_velocity()).norm();
        const auto estimatedPosErr = (estimated.get_position() - reference.get_position()).norm();
        const auto estimatedVelErr = (estimated.get_velocity() - reference.get_velocity()).norm();

        const auto measuredPosSqErr  = measuredPosErr * measuredPosErr;
        const auto measuredVelSqErr  = measuredVelErr * measuredVelErr;
        const auto estimatedPosSqErr = estimatedPosErr * estimatedPosErr;
        const auto estimatedVelSqErr = estimatedVelErr * estimatedVelErr;

        if (!measuredPosSqErrSum.has_value()) {
            measuredPosSqErrSum  = measuredPosSqErr;
            measuredVelSqErrSum  = measuredVelSqErr;
            estimatedPosSqErrSum = estimatedPosSqErr;
            estimatedVelSqErrSum = estimatedVelSqErr;
        }
        else {
            *measuredPosSqErrSum += measuredPosSqErr;
            *measuredVelSqErrSum += measuredVelSqErr;
            *estimatedPosSqErrSum += estimatedPosSqErr;
            *estimatedVelSqErrSum += estimatedVelSqErr;
        }

        State predictedForDiag = posteriorForDiag;
        if (date != posteriorForDiag.get_epoch()) {
            predictedForDiag = integrator.propagate_no_storage(posteriorForDiag, date, vehicle);
        }

        const auto xPred = predictedForDiag.template in_element_set<ElementsT>();
        const auto yVec  = (measured - xPred).force_to_element_array();

        const auto pPrior = covarianceMatrixExtractor(predictedForDiag.get_covariance().value());
        const auto rMeas  = covarianceMatrixExtractor(measurementHistory.get_state_at(date).get_covariance().value());

        const auto sMat   = pPrior + rMeas;
        const auto nisMat = yVec.transpose() * sMat.inverse() * yVec;
        nisSum += nisMat.template get<0, 0>();

        const auto eVec  = (reference - estimated).force_to_element_array();
        const auto pPost = covarianceMatrixExtractor(estimatedStateRaw.get_covariance().value());

        const auto neesMat = eVec.transpose() * pPost.inverse() * eVec;
        neesSum += neesMat.template get<0, 0>();

        posteriorForDiag = estimatedStateRaw;
        ++nSamples;
    }

    const auto measuredPosRmse  = math::sqrt(*measuredPosSqErrSum / static_cast<double>(nSamples * 3));
    const auto measuredVelRmse  = math::sqrt(*measuredVelSqErrSum / static_cast<double>(nSamples * 3));
    const auto estimatedPosRmse = math::sqrt(*estimatedPosSqErrSum / static_cast<double>(nSamples * 3));
    const auto estimatedVelRmse = math::sqrt(*estimatedVelSqErrSum / static_cast<double>(nSamples * 3));

    return EstimatorDiagnosticsSummary<decltype(measuredPosRmse), decltype(measuredVelRmse)>{
        .measuredPositionRmse  = measuredPosRmse,
        .estimatedPositionRmse = estimatedPosRmse,
        .measuredVelocityRmse  = measuredVelRmse,
        .estimatedVelocityRmse = estimatedVelRmse,
        .averageNis            = nisSum / static_cast<double>(nSamples),
        .averageNees           = neesSum / static_cast<double>(nSamples),
        .sampleCount           = nSamples,
    };
}

} // namespace estimation
} // namespace astro
} // namespace astrea
