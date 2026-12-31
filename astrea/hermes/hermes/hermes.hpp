/**
 * @file hermes.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Umbrella header for the hermes module: impulsive planning, Q-Law, Sims-Flanagan and the shared trajectory
 * format
 * @date 2026-04-24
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

#include <hermes/analytic-heuristic/edelbaum/EdelbaumSolver.hpp>
#include <hermes/analytic-heuristic/edelbaum/EdelbaumTransfer.hpp>
#include <hermes/analytic-heuristic/edelbaum/analytic.hpp>
#include <hermes/analytic-heuristic/edelbaum/solver.hpp>
#include <hermes/analytic-heuristic/impulsive/ImpulsiveSolver.hpp>
#include <hermes/analytic-heuristic/impulsive/planning.hpp>
#include <hermes/analytic-heuristic/repeat-ground-track/RepeatGroundTrackPlan.hpp>
#include <hermes/analytic-heuristic/repeat-ground-track/RepeatGroundTrackTransfer.hpp>
#include <hermes/analytic-heuristic/repeat-ground-track/RepeatGroundTrackSolver.hpp>
#include <hermes/analytic-heuristic/repeat-ground-track/RepeatGroundTrackModel.hpp>
#include <hermes/analytic-heuristic/repeat-ground-track/RepeatGroundTrackPlanner.hpp>
#include <hermes/analytic-heuristic/repeat-ground-track/WaypointTargeting.hpp>
#include <hermes/analytic-heuristic/repeat-ground-track/scheduling.hpp>
#include <hermes/analytic-heuristic/qlaw/QLawSolver.hpp>
#include <hermes/analytic-heuristic/qlaw/QLawTransfer.hpp>
#include <hermes/analytic-heuristic/qlaw/element_models.hpp>
#include <hermes/analytic-heuristic/qlaw/solver.hpp>
#include <hermes/analytic-heuristic/thrust-arcs/ThrustArcSolver.hpp>
#include <hermes/analytic-heuristic/thrust-arcs/ThrustArcTransfer.hpp>
#include <hermes/analytic-heuristic/thrust-arcs/solver.hpp>
#include <hermes/parameterized-direct/mean-elements/ChannelDynamics.hpp>
#include <hermes/parameterized-direct/mean-elements/MeanElementPlanner.hpp>
#include <hermes/parameterized-direct/mean-elements/MeanElementSolver.hpp>
#include <hermes/parameterized-direct/mean-elements/MeanElementTransfer.hpp>
#include <hermes/parameterized-direct/mean-elements/scheduling.hpp>
#include <hermes/parameterized-direct/mean-elements/seeding.hpp>
#include <hermes/parameterized-direct/mean-elements/MeanElementTarget.hpp>
#include <hermes/parameterized-direct/mean-elements/channels.hpp>
#include <hermes/parameterized-direct/mean-elements/least_squares.hpp>
#include <hermes/parameterized-direct/sims-flanagan/SimsFlanaganProblem.hpp>
#include <hermes/parameterized-direct/sims-flanagan/SimsFlanaganSolver.hpp>
#include <hermes/parameterized-direct/sims-flanagan/calculations.hpp>
#include <hermes/parameterized-direct/sims-flanagan/model.hpp>
#include <hermes/parameterized-direct/sims-flanagan/settings.hpp>
#include <hermes/parameterized-direct/sims-flanagan/transforms.hpp>
#include <hermes/secular/CalibratedSecularDrift.hpp>
#include <hermes/secular/SecularDrift.hpp>
#include <hermes/secular/node_crossings.hpp>
#include <hermes/trajectory/SteeringHistory.hpp>
#include <hermes/trajectory/Trajectory.hpp>
#include <hermes/trajectory/propagation.hpp>
#include <hermes/transfer/TransferProblem.hpp>
#include <hermes/transfer/TransferSolution.hpp>
#include <hermes/transfer/TransferSolver.hpp>
