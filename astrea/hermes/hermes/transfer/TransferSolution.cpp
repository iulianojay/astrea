/*
 * The GNU Lesser General Public License (LGPL)
 *
 * Copyright (c) 2026 Jay Iuliano
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 */

#include <hermes/transfer/TransferSolution.hpp>

namespace astrea {
namespace hermes {

TransferMetrics
    compute_transfer_metrics(const Trajectory& trajectory, astro::Integrator& integrator, const astro::Spacecraft& spacecraft, bool checkRoundTrip)
{
    TransferMetrics metrics{ .impulsiveDeltaV = trajectory.get_impulsive_delta_v(),
                             .thrustDeltaV    = trajectory.get_thrust_delta_v(),
                             .totalDeltaV     = trajectory.get_total_delta_v(),
                             .duration        = trajectory.get_duration(),
                             .roundTrip       = std::nullopt };
    if (checkRoundTrip) { metrics.roundTrip = check_round_trip(trajectory, integrator, spacecraft); }
    return metrics;
}

} // namespace hermes
} // namespace astrea
