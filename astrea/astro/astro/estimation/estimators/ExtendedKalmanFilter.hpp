/**
 * @file ExtendedKalmanFilter.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Header file for an extended Kalman filter estimator.
 * @date 2027-01-01
 *
 * @copyright Copyright (c) 2027 Jay Iuliano
 *
 * The GNU Lesser General Public License (LGPL)
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 */
#pragma once

#include <astro/astro.fwd.hpp>
#include <astro/estimation/estimators/detail/ObservationJacobian.hpp>
#include <astro/platforms/Vehicle.hpp>
#include <astro/propagation/numerical/Integrator.hpp>
#include <astro/state/StateHistory.hpp>
#include <astro/state/framework/JacobianBase.hpp>

#include <stdexcept>
#include <type_traits>
#include <utility>
#include <variant>

namespace astrea {
namespace astro {

class ExtendedKalmanFilter {
  public:
    ExtendedKalmanFilter() = default;

    StateHistory estimate(const State& initialState, const StateHistory& measurements, Integrator& integrator, Vehicle vehicle) const
    {
        if (measurements.empty()) {
            throw std::runtime_error("Measurement history is empty. Cannot refine state history.");
        }

        StateHistory refined;
        refined.set_object_id(measurements.get_object_id());

        State posterior = initialState;
        for (const State& measurementState : measurements) {
            State predicted = posterior;

            const Date& measurementEpoch = measurementState.get_epoch();
            if (measurementEpoch < posterior.get_epoch()) {
                throw std::runtime_error("Measurement epochs must be non-decreasing for recursive extended Kalman filtering.");
            }
            if (measurementEpoch != posterior.get_epoch()) {
                predicted = integrator.propagate_no_storage(posterior, measurementEpoch, vehicle);
            }

            posterior = update_state(predicted, measurementState);
            refined.fast_append(posterior);
        }

        return refined;
    }

  private:
    template <typename ElementsT>
    static ElementsT measurement_model(const ElementsT& predictedElements)
    {
        // Identity observation by default; override this method in future variants if a
        // different measurement function h(x) is required.
        return predictedElements;
    }

    State update_state(const State& predictedState, const State& measuredState) const
    {
        if (!predictedState.has_covariance()) {
            throw std::runtime_error("Predicted state must carry covariance for EKF update.");
        }
        if (!measuredState.has_covariance()) {
            throw std::runtime_error("Measurement state must carry covariance for EKF update.");
        }

        const Covariance& predictedCovariance   = predictedState.get_covariance().value();
        const Covariance& measurementCovariance = measuredState.get_covariance().value();

        const auto [updatedElements, updatedCovariance] = std::visit(
            [&](const auto& predictedElements, const auto& measuredElements, const auto& predCov, const auto& measCov)
                -> std::pair<OrbitalElements, Covariance> {
                using PredElemT = std::remove_cvref_t<decltype(predictedElements)>;
                using MeasElemT = std::remove_cvref_t<decltype(measuredElements)>;
                using PredCovT  = std::remove_cvref_t<decltype(predCov)>;
                using MeasCovT  = std::remove_cvref_t<decltype(measCov)>;

                if constexpr (!std::is_same_v<PredElemT, MeasElemT>) {
                    throw std::runtime_error("Predicted and measured orbital element sets must match for EKF update.");
                }
                else if constexpr (!std::is_same_v<PredCovT, MeasCovT>) {
                    throw std::runtime_error("Predicted and measurement covariance types must match for EKF update.");
                }
                else if constexpr (!std::is_same_v<typename PredCovT::StateType, PredElemT>) {
                    throw std::runtime_error("Covariance state type must match orbital element type for EKF update.");
                }
                else {
                    const auto hPred      = measurement_model(predictedElements);
                    const auto innovation = measuredElements - hPred;

                    const auto pMat          = predCov.force_to_element_matrix();
                    const auto rMat          = measCov.force_to_element_matrix();
                    const auto innovationVec = innovation.force_to_element_array();
                    const auto predictedVec  = predictedElements.force_to_element_array();

                    using ObservationJacobianT = JacobianBase<PredElemT, typename PredElemT::ArrayType>;
                    const auto hMat = estimation::detail::compute_numerical_observation_jacobian<PredElemT, ObservationJacobianT>(
                                          predictedElements, [](const PredElemT& x) { return measurement_model(x); }
                    ).force_to_element_matrix();

                    const auto sMat       = hMat * pMat * hMat.transpose() + rMat;
                    const auto kalmanGain = pMat * hMat.transpose() * sMat.inverse();

                    const auto updatedVec = predictedVec + kalmanGain * innovationVec;

                    const auto khMat = kalmanGain * hMat;
                    const auto eye   = decltype(khMat)::identity();
                    const auto updatedCovMat =
                        (eye - khMat) * pMat * (eye - khMat).transpose() + kalmanGain * rMat * kalmanGain.transpose();

                    return { OrbitalElements(PredElemT(updatedVec)), Covariance(PredCovT(updatedCovMat)) };
                }
            },
            predictedState.get_elements().extract(),
            measuredState.get_elements().extract(),
            predictedCovariance.extract(),
            measurementCovariance.extract()
        );

        State updatedState = predictedState;
        std::visit([&](const auto& elements) { updatedState.set_elements(elements); }, updatedElements.extract());
        updatedState.set_covariance(updatedCovariance);
        return updatedState;
    }
};

} // namespace astro
} // namespace astrea
