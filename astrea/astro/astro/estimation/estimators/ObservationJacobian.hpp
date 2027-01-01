/**
 * @file ObservationJacobian.hpp
 * @brief Shared numerical observation Jacobian builder for estimator implementations.
 */
#pragma once

#include <astro/state/framework/JacobianBase.hpp>

namespace astrea {
namespace astro {
namespace estimation {
namespace detail {

template <typename ElementsT, typename ObservationMatrixT, typename MeasureFn>
inline ObservationMatrixT compute_numerical_observation_jacobian(const ElementsT& elements0, MeasureFn&& measure)
{
    return astro::detail::compute_numerical_jacobian<ElementsT, ObservationMatrixT>(elements0, std::forward<MeasureFn>(measure));
}

} // namespace detail
} // namespace estimation
} // namespace astro
} // namespace astrea
