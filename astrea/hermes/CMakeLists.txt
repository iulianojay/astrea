# Copyright (c) 2025 Jay Iuliano
#
# This file is part of Astrea.
# Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
# as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
# Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
# of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
# have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.

cmake_minimum_required(VERSION 3.28.3)

project(
    hermes
    VERSION ${ASTREA_VERSION}
    DESCRIPTION "Orbit-Transfer Optimization Library"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)

# Objects
set(HERMES_BASE ${CMAKE_CURRENT_LIST_DIR}/${PROJECT_NAME})
set(HERMES_SOURCES
    ${HERMES_BASE}/parameterized-direct/mean-elements/ChannelDynamics.cpp
    ${HERMES_BASE}/parameterized-direct/mean-elements/MeanElementPlanner.cpp
    ${HERMES_BASE}/parameterized-direct/mean-elements/MeanElementSolver.cpp
    ${HERMES_BASE}/parameterized-direct/mean-elements/MeanElementTransfer.cpp
    ${HERMES_BASE}/parameterized-direct/mean-elements/scheduling.cpp
    ${HERMES_BASE}/parameterized-direct/mean-elements/seeding.cpp
    ${HERMES_BASE}/parameterized-direct/mean-elements/MeanElementTarget.cpp
    ${HERMES_BASE}/parameterized-direct/mean-elements/channels.cpp
    ${HERMES_BASE}/parameterized-direct/mean-elements/least_squares.cpp
    ${HERMES_BASE}/parameterized-direct/sims-flanagan/model/DeltaV.cpp
    ${HERMES_BASE}/parameterized-direct/sims-flanagan/model/Node.cpp
    ${HERMES_BASE}/parameterized-direct/sims-flanagan/model/State.cpp
    ${HERMES_BASE}/parameterized-direct/sims-flanagan/model/Subsegment.cpp
    ${HERMES_BASE}/parameterized-direct/sims-flanagan/model/Segment.cpp
    ${HERMES_BASE}/parameterized-direct/sims-flanagan/model/Trajectory.cpp

    ${HERMES_BASE}/parameterized-direct/sims-flanagan/SimsFlanaganProblem.cpp
    ${HERMES_BASE}/parameterized-direct/sims-flanagan/SimsFlanaganSolver.cpp
    ${HERMES_BASE}/parameterized-direct/sims-flanagan/calculations.cpp
    ${HERMES_BASE}/parameterized-direct/sims-flanagan/transforms.cpp

    ${HERMES_BASE}/analytic-heuristic/thrust-arcs/ThrustArcTransfer.cpp
    ${HERMES_BASE}/analytic-heuristic/thrust-arcs/ThrustArcSolver.cpp
    ${HERMES_BASE}/transfer/TransferSolution.cpp
    ${HERMES_BASE}/transfer/TransferSolver.cpp
    ${HERMES_BASE}/analytic-heuristic/thrust-arcs/solver.cpp
    ${HERMES_BASE}/trajectory/Trajectory.cpp
    ${HERMES_BASE}/trajectory/SteeringHistory.cpp
    ${HERMES_BASE}/secular/CalibratedSecularDrift.cpp
    ${HERMES_BASE}/secular/SecularDrift.cpp
    ${HERMES_BASE}/secular/node_crossings.cpp
    ${HERMES_BASE}/trajectory/propagation.cpp
    ${HERMES_BASE}/trajectory/plotting.cpp

    ${HERMES_BASE}/analytic-heuristic/edelbaum/analytic.cpp
    ${HERMES_BASE}/analytic-heuristic/edelbaum/EdelbaumTransfer.cpp
    ${HERMES_BASE}/analytic-heuristic/edelbaum/EdelbaumSolver.cpp
    ${HERMES_BASE}/analytic-heuristic/edelbaum/solver.cpp
    ${HERMES_BASE}/analytic-heuristic/impulsive/Conic.cpp
    ${HERMES_BASE}/analytic-heuristic/impulsive/ImpulsiveTransfer.cpp
    ${HERMES_BASE}/analytic-heuristic/impulsive/ImpulsiveSolver.cpp
    ${HERMES_BASE}/analytic-heuristic/impulsive/planning.cpp
    ${HERMES_BASE}/analytic-heuristic/repeat-ground-track/RepeatGroundTrackPlan.cpp
    ${HERMES_BASE}/analytic-heuristic/repeat-ground-track/RepeatGroundTrackTransfer.cpp
    ${HERMES_BASE}/analytic-heuristic/repeat-ground-track/RepeatGroundTrackSolver.cpp
    ${HERMES_BASE}/analytic-heuristic/repeat-ground-track/RepeatGroundTrackModel.cpp
    ${HERMES_BASE}/analytic-heuristic/repeat-ground-track/RepeatGroundTrackPlanner.cpp
    ${HERMES_BASE}/analytic-heuristic/repeat-ground-track/WaypointTargeting.cpp
    ${HERMES_BASE}/analytic-heuristic/repeat-ground-track/scheduling.cpp
    ${HERMES_BASE}/analytic-heuristic/qlaw/element_models.cpp
    ${HERMES_BASE}/analytic-heuristic/qlaw/QLawTransfer.cpp
    ${HERMES_BASE}/analytic-heuristic/qlaw/QLawSolver.cpp
    ${HERMES_BASE}/analytic-heuristic/qlaw/solver.cpp
)

# Headers
set(HERMES_HEADERS
    ${HERMES_BASE}/hermes.hpp
    ${HERMES_BASE}/hermes.fwd.hpp
    ${HERMES_BASE}/hermes.macros.hpp

    ${HERMES_BASE}/parameterized-direct/mean-elements/ChannelDynamics.hpp
    ${HERMES_BASE}/parameterized-direct/mean-elements/MeanElementPlanner.hpp
    ${HERMES_BASE}/parameterized-direct/mean-elements/MeanElementSolver.hpp
    ${HERMES_BASE}/parameterized-direct/mean-elements/MeanElementTransfer.hpp
    ${HERMES_BASE}/parameterized-direct/mean-elements/scheduling.hpp
    ${HERMES_BASE}/parameterized-direct/mean-elements/seeding.hpp
    ${HERMES_BASE}/parameterized-direct/mean-elements/MeanElementTarget.hpp
    ${HERMES_BASE}/parameterized-direct/mean-elements/channels.hpp
    ${HERMES_BASE}/parameterized-direct/mean-elements/least_squares.hpp
    ${HERMES_BASE}/parameterized-direct/sims-flanagan/model/DeltaV.hpp
    ${HERMES_BASE}/parameterized-direct/sims-flanagan/model/Node.hpp
    ${HERMES_BASE}/parameterized-direct/sims-flanagan/model/State.hpp
    ${HERMES_BASE}/parameterized-direct/sims-flanagan/model/Subsegment.hpp
    ${HERMES_BASE}/parameterized-direct/sims-flanagan/model/Segment.hpp
    ${HERMES_BASE}/parameterized-direct/sims-flanagan/model/Trajectory.hpp

    ${HERMES_BASE}/parameterized-direct/sims-flanagan/calculations.hpp
    ${HERMES_BASE}/parameterized-direct/sims-flanagan/model.hpp
    ${HERMES_BASE}/parameterized-direct/sims-flanagan/settings.hpp
    ${HERMES_BASE}/parameterized-direct/sims-flanagan/SimsFlanaganProblem.hpp
    ${HERMES_BASE}/parameterized-direct/sims-flanagan/SimsFlanaganSolver.hpp
    ${HERMES_BASE}/parameterized-direct/sims-flanagan/transforms.hpp

    ${HERMES_BASE}/analytic-heuristic/thrust-arcs/ThrustArcTransfer.hpp
    ${HERMES_BASE}/analytic-heuristic/thrust-arcs/ThrustArcSolver.hpp
    ${HERMES_BASE}/transfer/TransferProblem.hpp
    ${HERMES_BASE}/transfer/TransferSolution.hpp
    ${HERMES_BASE}/transfer/TransferSolver.hpp
    ${HERMES_BASE}/analytic-heuristic/thrust-arcs/solver.hpp
    ${HERMES_BASE}/trajectory/Trajectory.hpp
    ${HERMES_BASE}/trajectory/SteeringHistory.hpp
    ${HERMES_BASE}/secular/CalibratedSecularDrift.hpp
    ${HERMES_BASE}/secular/SecularDrift.hpp
    ${HERMES_BASE}/secular/node_crossings.hpp
    ${HERMES_BASE}/trajectory/propagation.hpp
    ${HERMES_BASE}/trajectory/plotting.hpp

    ${HERMES_BASE}/analytic-heuristic/edelbaum/analytic.hpp
    ${HERMES_BASE}/analytic-heuristic/edelbaum/EdelbaumTransfer.hpp
    ${HERMES_BASE}/analytic-heuristic/edelbaum/EdelbaumSolver.hpp
    ${HERMES_BASE}/analytic-heuristic/edelbaum/solver.hpp
    ${HERMES_BASE}/analytic-heuristic/impulsive/Conic.hpp
    ${HERMES_BASE}/analytic-heuristic/impulsive/ImpulsiveTransfer.hpp
    ${HERMES_BASE}/analytic-heuristic/impulsive/ImpulsiveSolver.hpp
    ${HERMES_BASE}/analytic-heuristic/impulsive/planning.hpp
    ${HERMES_BASE}/analytic-heuristic/repeat-ground-track/RepeatGroundTrackPlan.hpp
    ${HERMES_BASE}/analytic-heuristic/repeat-ground-track/RepeatGroundTrackTransfer.hpp
    ${HERMES_BASE}/analytic-heuristic/repeat-ground-track/RepeatGroundTrackSolver.hpp
    ${HERMES_BASE}/analytic-heuristic/repeat-ground-track/RepeatGroundTrackModel.hpp
    ${HERMES_BASE}/analytic-heuristic/repeat-ground-track/RepeatGroundTrackPlanner.hpp
    ${HERMES_BASE}/analytic-heuristic/repeat-ground-track/WaypointTargeting.hpp
    ${HERMES_BASE}/analytic-heuristic/repeat-ground-track/scheduling.hpp
    ${HERMES_BASE}/analytic-heuristic/qlaw/element_models.hpp
    ${HERMES_BASE}/analytic-heuristic/qlaw/QLawTransfer.hpp
    ${HERMES_BASE}/analytic-heuristic/qlaw/QLawSolver.hpp
    ${HERMES_BASE}/analytic-heuristic/qlaw/solver.hpp

    ${HERMES_BASE}/types/typedefs.hpp
)

# Includes
set(HERMES_DIRS
    ${CMAKE_CURRENT_LIST_DIR}
    ${CMAKE_CURRENT_LIST_DIR}/../math
    ${CMAKE_CURRENT_LIST_DIR}/../astro
    ${CMAKE_CURRENT_LIST_DIR}/../units
    ${CMAKE_CURRENT_LIST_DIR}/../utilities
)
include_directories(${HERMES_DIRS})

# Find library
set(HERMES_LIBS
    mp-units::mp-units
    pagmo::pagmo
)

# Shared library
add_library(${PROJECT_NAME}_shared SHARED ${HERMES_SOURCES} ${HERMES_HEADERS})
add_library(astrea::hermes ALIAS ${PROJECT_NAME}_shared)

if(${BUILD_EPHEMERIDES})
    add_dependencies(${PROJECT_NAME}_shared generated_ephemerides)
endif()

set_target_properties(${PROJECT_NAME}_shared PROPERTIES VERSION ${PROJECT_VERSION} OUTPUT_NAME ${PROJECT_NAME} CLEAN_DIRECT_OUTPUT 1)
target_link_libraries(${PROJECT_NAME}_shared PUBLIC astro_shared math_shared utilities_shared ${HERMES_LIBS})
target_include_directories(${PROJECT_NAME}_shared PUBLIC ${HERMES_DIRS} ${CMAKE_CURRENT_BINARY_DIR}/include)
if(WIN32)
    target_compile_definitions (${PROJECT_NAME}_shared PUBLIC ${EPHEMERIS_COMPILE_DEFINES} "_HERMES_ROOT_=\"${CMAKE_CURRENT_LIST_DIR}\"" WIN32_LEAN_AND_MEAN NOMINMAX)
else()
    target_compile_definitions (${PROJECT_NAME}_shared PUBLIC ${EPHEMERIS_COMPILE_DEFINES} "_HERMES_ROOT_=\"${CMAKE_CURRENT_LIST_DIR}\"")
endif()

# Install shared library (DLL)
install(TARGETS ${PROJECT_NAME}_shared
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)

# Static library
if(${BUILD_STATIC})
    add_library(${PROJECT_NAME}_static STATIC ${HERMES_SOURCES} ${HERMES_HEADERS})
    add_library(astrea::hermes_static ALIAS ${PROJECT_NAME}_static)

    if(${BUILD_EPHEMERIDES})
        add_dependencies(${PROJECT_NAME}_static generated_ephemerides)
    endif()

    set_target_properties(${PROJECT_NAME}_static PROPERTIES VERSION ${PROJECT_VERSION} OUTPUT_NAME ${PROJECT_NAME} CLEAN_DIRECT_OUTPUT 1 SUFFIX .a.${PROJECT_VERSION})
    target_link_libraries(${PROJECT_NAME}_static PUBLIC astro_static math_static utilities_static ${HERMES_LIBS})
    target_include_directories(${PROJECT_NAME}_static PUBLIC ${HERMES_DIRS} ${CMAKE_CURRENT_BINARY_DIR}/include)
    if(WIN32)
        target_compile_definitions (${PROJECT_NAME}_static PUBLIC ${EPHEMERIS_COMPILE_DEFINES} "_HERMES_ROOT_=\"${CMAKE_CURRENT_LIST_DIR}\"" WIN32_LEAN_AND_MEAN NOMINMAX)
    else()
        target_compile_definitions (${PROJECT_NAME}_static PUBLIC ${EPHEMERIS_COMPILE_DEFINES} "_HERMES_ROOT_=\"${CMAKE_CURRENT_LIST_DIR}\"")
    endif()

    # Install static library (A)
    install(TARGETS ${PROJECT_NAME}_static
        RUNTIME DESTINATION bin
        LIBRARY DESTINATION lib
        ARCHIVE DESTINATION lib
    )
endif()

file(MAKE_DIRECTORY ${CMAKE_INSTALL_PREFIX}/include)

# Install headers
install(
    DIRECTORY ${HERMES_BASE}
    DESTINATION include
    FILES_MATCHING
    PATTERN *.hpp
    PATTERN *.ipp
    PATTERN *.h
)

# Executable
add_executable(${PROJECT_NAME}_exe ${HERMES_BASE}/drivers/main.cpp)
set_target_properties(${PROJECT_NAME}_exe PROPERTIES VERSION ${PROJECT_VERSION} OUTPUT_NAME ${PROJECT_NAME} CLEAN_DIRECT_OUTPUT 1 RUNTIME_OUTPUT_DIRECTORY ${CMAKE_INSTALL_PREFIX}/bin/hermes)
target_include_directories(${PROJECT_NAME}_exe PUBLIC ${HERMES_DIRS})
target_link_libraries(${PROJECT_NAME}_exe PUBLIC ${PROJECT_NAME}_shared)
target_compile_options(${PROJECT_NAME}_exe PUBLIC -Wno-unused-local-typedefs -Wno-uninitialized -Wno-maybe-uninitialized)

# Plotting example
add_executable(${PROJECT_NAME}_plot_example ${HERMES_BASE}/drivers/plot_example.cpp)
set_target_properties(${PROJECT_NAME}_plot_example PROPERTIES OUTPUT_NAME ${PROJECT_NAME}_plot_example RUNTIME_OUTPUT_DIRECTORY ${CMAKE_INSTALL_PREFIX}/bin/hermes)
target_include_directories(${PROJECT_NAME}_plot_example PUBLIC ${HERMES_DIRS})
target_link_libraries(${PROJECT_NAME}_plot_example PUBLIC ${PROJECT_NAME}_shared)

# Solver examples: every solver on a shared scenario, plotted through the shared trajectory
add_executable(${PROJECT_NAME}_solver_examples ${HERMES_BASE}/drivers/solver_examples.cpp)
set_target_properties(${PROJECT_NAME}_solver_examples PROPERTIES OUTPUT_NAME ${PROJECT_NAME}_solver_examples RUNTIME_OUTPUT_DIRECTORY ${CMAKE_INSTALL_PREFIX}/bin/hermes)
target_include_directories(${PROJECT_NAME}_solver_examples PUBLIC ${HERMES_DIRS})
target_link_libraries(${PROJECT_NAME}_solver_examples PUBLIC ${PROJECT_NAME}_shared)

# Transfer solver examples: the same transfers through the common TransferSolver structures
add_executable(${PROJECT_NAME}_transfer_solver_examples ${HERMES_BASE}/drivers/transfer_solver_examples.cpp)
set_target_properties(${PROJECT_NAME}_transfer_solver_examples PROPERTIES OUTPUT_NAME ${PROJECT_NAME}_transfer_solver_examples RUNTIME_OUTPUT_DIRECTORY ${CMAKE_INSTALL_PREFIX}/bin/hermes)
target_include_directories(${PROJECT_NAME}_transfer_solver_examples PUBLIC ${HERMES_DIRS})
target_link_libraries(${PROJECT_NAME}_transfer_solver_examples PUBLIC ${PROJECT_NAME}_shared)

# Install headers
install(
    DIRECTORY ${HERMES_BASE}
    DESTINATION include
    FILES_MATCHING
    PATTERN *.hpp
    PATTERN *.ipp
    PATTERN *.h
)

# if(${BUILD_EXAMPLES})
# add_subdirectory(examples)
# endif()
if(${BUILD_TESTS})
    add_subdirectory(tests)
endif()