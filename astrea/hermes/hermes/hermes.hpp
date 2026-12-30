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

#include <hermes/edelbaum/EdelbaumSolver.hpp>
#include <hermes/edelbaum/EdelbaumTransfer.hpp>
#include <hermes/edelbaum/analytic.hpp>
#include <hermes/edelbaum/solver.hpp>
#include <hermes/impulsive/ImpulsiveSolver.hpp>
#include <hermes/impulsive/planning.hpp>
#include <hermes/qlaw/QLawSolver.hpp>
#include <hermes/qlaw/QLawTransfer.hpp>
#include <hermes/qlaw/element_models.hpp>
#include <hermes/qlaw/solver.hpp>
#include <hermes/sims-flanagan/SimsFlanaganProblem.hpp>
#include <hermes/sims-flanagan/SimsFlanaganSolver.hpp>
#include <hermes/sims-flanagan/calculations.hpp>
#include <hermes/sims-flanagan/model.hpp>
#include <hermes/sims-flanagan/settings.hpp>
#include <hermes/sims-flanagan/transforms.hpp>
#include <hermes/solver/TransferProblem.hpp>
#include <hermes/solver/TransferSolution.hpp>
#include <hermes/solver/TransferSolver.hpp>
#include <hermes/thrust-arcs/ThrustArcSolver.hpp>
#include <hermes/thrust-arcs/ThrustArcTransfer.hpp>
#include <hermes/thrust-arcs/solver.hpp>
#include <hermes/trajectory/SteeringHistory.hpp>
#include <hermes/trajectory/Trajectory.hpp>
#include <hermes/trajectory/propagation.hpp>
