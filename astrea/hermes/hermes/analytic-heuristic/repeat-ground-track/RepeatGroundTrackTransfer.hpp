/**
 * @file RepeatGroundTrackTransfer.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief The flown result of a repeat-ground-track transfer
 * @date 2026-12-30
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

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/analytic-heuristic/repeat-ground-track/RepeatGroundTrackPlan.hpp>
#include <hermes/secular/node_crossings.hpp>
#include <hermes/trajectory/SteeringHistory.hpp>

namespace astrea {
namespace hermes {
namespace repeat_ground_track {

/**
 * @brief Ground-track information about one flown step
 */
struct RepeatGroundTrackStepDetails {
    std::optional<std::size_t> segment; //!< The plan segment a thrust arc served (unset for coasts)
};

using RepeatGroundTrackControlStep = SteeringStep<RepeatGroundTrackStepDetails>; //!< A flown step of a repeat-ground-track transfer

/**
 * @brief How a flown repeat-ground-track transfer compares with its plan, measured at the first ascending node after the plan ends
 */
struct RepeatGroundTrackOutcome {
    secular::NodeCrossing startCrossing; //!< The ascending node the plan started at
    secular::NodeCrossing finalCrossing; //!< The first ascending node after the plan ended
    Distance targetSemimajorAxis;        //!< The stable semimajor axis the plan ended at
    Distance predictedGroundTrackError;  //!< The plan's terminal ground-track error (a whole number of repeat slots)
    Distance flownGroundTrackError; //!< The flown ground-track error at the final node, wrapped to +/- half the circumference
    Distance slotResidual;          //!< The flown ground-track error's distance from the nearest repeat slot
    Distance finalSemimajorAxis; //!< The flown semimajor axis, from the nodal period measured after the final node
    Distance semimajorAxisError; //!< The flown semimajor axis less the target
};

/**
 * @brief A flown repeat-ground-track transfer: coast to an ascending node, then duty-cycled in-track thrust arcs
 */
class RepeatGroundTrackTransfer : public SteeringHistory<RepeatGroundTrackStepDetails> {
  public:
    /**
     * @brief Construct a new RepeatGroundTrackTransfer
     *
     * @param name A description of the solve
     * @param initialState The departure state
     * @param finalState The state at the first ascending node after the plan
     * @param thrustAcceleration The thrust acceleration while an arc is on
     * @param steps The flown coast and thrust steps, in time order
     * @param plan The repeat-ground-track plan that was flown
     * @param outcome How the flown transfer compares with the plan
     * @param converged Whether the flown semimajor axis and slot residual are within the target's tolerances
     */
    RepeatGroundTrackTransfer(
        std::string name,
        const astro::State& initialState,
        const astro::State& finalState,
        const Acceleration& thrustAcceleration,
        std::vector<RepeatGroundTrackControlStep> steps,
        RepeatGroundTrackPlan plan,
        RepeatGroundTrackOutcome outcome,
        bool converged
    );

    /**
     * @brief Get the repeat-ground-track plan that was flown
     *
     * @return const RepeatGroundTrackPlan& The plan
     */
    const RepeatGroundTrackPlan& get_plan() const { return _plan; }

    /**
     * @brief Get how the flown transfer compares with its plan
     *
     * @return const RepeatGroundTrackOutcome& The outcome
     */
    const RepeatGroundTrackOutcome& get_outcome() const { return _outcome; }

    /**
     * @brief Check whether the flown transfer reached the target
     *
     * @return true If the flown semimajor axis and slot residual are within the target's tolerances
     */
    bool is_converged() const { return _converged; }

  private:
    RepeatGroundTrackPlan _plan;       //!< The plan that was flown
    RepeatGroundTrackOutcome _outcome; //!< How the flown transfer compares with the plan
    bool _converged;                   //!< Whether the flown result is within tolerance
};

} // namespace repeat_ground_track
} // namespace hermes
} // namespace astrea
