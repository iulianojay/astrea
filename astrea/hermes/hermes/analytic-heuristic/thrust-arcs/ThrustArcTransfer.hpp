/**
 * @file ThrustArcTransfer.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief The native result of a rule-based thrust-arc transfer and its conversion to the shared trajectory format
 * @date 2026-12-29
 *
 * @copyright Copyright (c) 2026 Jay Iuliano
 *
 * The GNU Lesser General Public License (LGPL)
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 *
 */
#pragma once

#include <string>
#include <vector>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/trajectory/SteeringHistory.hpp>

namespace astrea {
namespace hermes {
namespace thrust_arcs {

/**
 * @brief Which rule-based arcs were active during a control step
 *
 * Several can be active at once when an apse lies near a node, in which case their directions are blended.
 */
struct ThrustArcStepDetails {
    bool changesApogee;  //!< Whether an arc centred on perigee was steering the apogee radius
    bool changesPerigee; //!< Whether an arc centred on apogee was steering the perigee radius
    bool changesPlane;   //!< Whether an arc centred on a node was turning the orbit plane
};

/**
 * @brief One control step: thrust inside the active arcs, or a coast to the next arc entry
 */
using ThrustArcControlStep = SteeringStep<ThrustArcStepDetails>;

/**
 * @brief The control a thrust-arc solve flew, from the initial state to the final state
 */
class ThrustArcTransfer : public SteeringHistory<ThrustArcStepDetails> {
  public:
    /**
     * @brief Construct a new ThrustArcTransfer
     *
     * @param name A description of the solve
     * @param initialState The state the solve started from
     * @param finalState The state the solve ended at
     * @param thrustAcceleration The thrust acceleration used whenever thrust was on
     * @param steps The control steps, in time order
     * @param converged Whether every targeted element reached its tolerance
     */
    ThrustArcTransfer(
        std::string name,
        const astro::State& initialState,
        const astro::State& finalState,
        const Acceleration& thrustAcceleration,
        std::vector<ThrustArcControlStep> steps,
        bool converged
    );

    /**
     * @brief Get whether the solve converged
     *
     * @return bool True if every targeted element reached its tolerance before the maximum duration
     */
    bool is_converged() const { return _converged; }

  private:
    bool _converged; //!< Whether every targeted element reached its tolerance
};

} // namespace thrust_arcs
} // namespace hermes
} // namespace astrea
