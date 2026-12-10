# Copyright (c) 2025-2026 Jay Iuliano
#
# This file is part of Astrea.
# Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
# as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
# Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
# of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
# have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.

cmake_minimum_required(VERSION 3.28.3)

project(
    trace
    VERSION ${ASTREA_VERSION}
    DESCRIPTION "Library for Trace-Based Simulation and Analysis"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 26)

# Objects
set(TRACE_BASE ${CMAKE_CURRENT_LIST_DIR}/${PROJECT_NAME})
set(TRACE_SOURCES
    ${TRACE_BASE}/analysis/AccessAnalyzer.cpp
    ${TRACE_BASE}/analysis/PositionCache.cpp
    ${TRACE_BASE}/analysis/SpatialIndex.cpp
    ${TRACE_BASE}/analysis/MonteCarlo.cpp
    ${TRACE_BASE}/analysis/analysis.cpp

    ${TRACE_BASE}/analysis/plots/Plotter.cpp

    ${TRACE_BASE}/analysis/stats/RiseSetStats.cpp
    ${TRACE_BASE}/analysis/stats/AccessStats.cpp
    ${TRACE_BASE}/analysis/stats/FoldsOfCoverage.cpp

    ${TRACE_BASE}/platforms/ground/GeoRegion.cpp
    ${TRACE_BASE}/platforms/sensors/Antenna.cpp
    ${TRACE_BASE}/platforms/sensors/Sensor.cpp

    ${TRACE_BASE}/platforms/sensors/fov/CircularFieldOfView.cpp
    ${TRACE_BASE}/platforms/sensors/fov/PolygonalFieldOfView.cpp
    ${TRACE_BASE}/platforms/sensors/fov/RectangularFieldOfView.cpp

    ${TRACE_BASE}/risesets/AccessArray.cpp
    ${TRACE_BASE}/risesets/RiseSetArray.cpp
    ${TRACE_BASE}/risesets/riseset_utils.cpp
)

# Headers
set(TRACE_HEADERS
    ${TRACE_BASE}/trace.hpp
    ${TRACE_BASE}/trace.fwd.hpp
    ${TRACE_BASE}/trace.macros.hpp

    ${TRACE_BASE}/analysis/AccessAnalyzer.hpp
    ${TRACE_BASE}/analysis/PositionCache.hpp
    ${TRACE_BASE}/analysis/SpatialIndex.hpp
    ${TRACE_BASE}/analysis/MonteCarlo.hpp
    ${TRACE_BASE}/analysis/analysis.hpp
    ${TRACE_BASE}/analysis/TraceConfig.hpp

    ${TRACE_BASE}/analysis/plots/Plotter.hpp

    ${TRACE_BASE}/analysis/stats/RiseSetStats.hpp
    ${TRACE_BASE}/analysis/stats/AccessStats.hpp
    ${TRACE_BASE}/analysis/stats/FoldsOfCoverage.hpp
    ${TRACE_BASE}/analysis/stats/Stats.hpp
    ${TRACE_BASE}/analysis/stats/HyperStats.hpp

    ${TRACE_BASE}/platforms/sensors/Antenna.hpp
    ${TRACE_BASE}/platforms/sensors/Sensor.hpp
    ${TRACE_BASE}/platforms/sensors/fov/FieldOfView.hpp
    ${TRACE_BASE}/platforms/sensors/fov/CircularFieldOfView.hpp
    ${TRACE_BASE}/platforms/sensors/fov/PolygonalFieldOfView.hpp
    ${TRACE_BASE}/platforms/sensors/fov/RectangularFieldOfView.hpp

    ${TRACE_BASE}/platforms/ground/GeoRegion.hpp
    ${TRACE_BASE}/platforms/ground/Grid.hpp
    ${TRACE_BASE}/platforms/ground/GroundArchitecture.hpp
    ${TRACE_BASE}/platforms/ground/GroundPoint.hpp
    ${TRACE_BASE}/platforms/ground/GroundStation.hpp

    ${TRACE_BASE}/platforms/vehicles/Viewer.hpp

    ${TRACE_BASE}/risesets/AccessArray.hpp
    ${TRACE_BASE}/risesets/margin_rise_sets.hpp
    ${TRACE_BASE}/risesets/RiseSetArray.hpp
    ${TRACE_BASE}/risesets/riseset_utils.hpp

    ${TRACE_BASE}/types/enums.hpp
    ${TRACE_BASE}/types/IdPair.hpp
    ${TRACE_BASE}/types/typedefs.hpp
)

# Includes
set(TRACE_DIRS
    ${CMAKE_CURRENT_LIST_DIR}
    ${CMAKE_CURRENT_LIST_DIR}/../math
    ${CMAKE_CURRENT_LIST_DIR}/../astro
    ${CMAKE_CURRENT_LIST_DIR}/../snapshot
    ${CMAKE_CURRENT_LIST_DIR}/../units
    ${CMAKE_CURRENT_LIST_DIR}/../utilities
)

# Find library
set(TRACE_LIBS
    mp-units::mp-units
    matplot
    nlohmann_json::nlohmann_json
    sqlite_orm::sqlite_orm
)

# Shared library
add_library(${PROJECT_NAME}_shared SHARED ${TRACE_SOURCES} ${TRACE_HEADERS})
set_target_properties(${PROJECT_NAME}_shared PROPERTIES VERSION ${PROJECT_VERSION} OUTPUT_NAME ${PROJECT_NAME} CLEAN_DIRECT_OUTPUT 1 INSTALL_RPATH "$ORIGIN")
target_link_libraries(${PROJECT_NAME}_shared PUBLIC math_shared astro_shared ${TRACE_LIBS})
target_include_directories(${PROJECT_NAME}_shared PUBLIC ${TRACE_DIRS})

if(WIN32)
    target_compile_definitions(${PROJECT_NAME}_shared PUBLIC "_TRACE_ROOT_=\"${CMAKE_CURRENT_LIST_DIR}\"" WIN32_LEAN_AND_MEAN NOMINMAX)
else()
    target_compile_definitions(${PROJECT_NAME}_shared PUBLIC "_TRACE_ROOT_=\"${CMAKE_CURRENT_LIST_DIR}\"")
endif()

# Install shared library (DLL)
install(TARGETS ${PROJECT_NAME}_shared
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)

# Static library
if(${BUILD_STATIC})
    add_library(${PROJECT_NAME}_static STATIC ${TRACE_SOURCES} ${TRACE_HEADERS})
    set_target_properties(${PROJECT_NAME}_static PROPERTIES VERSION ${PROJECT_VERSION} OUTPUT_NAME ${PROJECT_NAME} CLEAN_DIRECT_OUTPUT 1 SUFFIX .a.${PROJECT_VERSION})
    target_link_libraries(${PROJECT_NAME}_static PUBLIC math_static astro_static ${TRACE_LIBS})
    target_include_directories(${PROJECT_NAME}_static PUBLIC ${TRACE_DIRS})
    target_compile_definitions(${PROJECT_NAME}_static PUBLIC "_TRACE_ROOT_=\"${CMAKE_CURRENT_LIST_DIR}\"")

    # Install static library (A)
    install(TARGETS ${PROJECT_NAME}_static
        RUNTIME DESTINATION bin
        LIBRARY DESTINATION lib
        ARCHIVE DESTINATION lib
    )
endif()

# Executable
add_executable(${PROJECT_NAME}_exe ${TRACE_BASE}/drivers/main.cpp)
# Installed in bin/trace/, so the libraries are two levels up in lib/
set_target_properties(${PROJECT_NAME}_exe PROPERTIES VERSION ${PROJECT_VERSION} OUTPUT_NAME ${PROJECT_NAME} CLEAN_DIRECT_OUTPUT 1 INSTALL_RPATH "\$ORIGIN/../../lib")
target_include_directories(${PROJECT_NAME}_exe PUBLIC ${TRACE_DIRS})
target_link_libraries(${PROJECT_NAME}_exe PUBLIC ${PROJECT_NAME}_shared snapshot_shared)
target_compile_options(${PROJECT_NAME}_exe PUBLIC -Wno-unused-local-typedefs -Wno-uninitialized -Wno-maybe-uninitialized)

# Studies: standalone drivers that are not built by default or run with the tests. Each is run by its own script.
add_executable(access_resolution_study EXCLUDE_FROM_ALL ${CMAKE_CURRENT_LIST_DIR}/studies/access_resolution/main.cpp)
target_include_directories(access_resolution_study PRIVATE ${TRACE_DIRS})
target_link_libraries(access_resolution_study PRIVATE ${PROJECT_NAME}_shared)

# add_custom_target          (${PROJECT_NAME}_exe_symlink ALL COMMAND ${CMAKE_COMMAND} -E create_symlink ${PROJECT_NAME}_exe ${PROJECT_NAME})

# Install executable
install(TARGETS ${PROJECT_NAME}_exe
    RUNTIME DESTINATION bin/${PROJECT_NAME}
)

file(MAKE_DIRECTORY ${CMAKE_INSTALL_PREFIX}/include)

# Install headers
install(
    DIRECTORY ${TRACE_BASE}
    DESTINATION include
    FILES_MATCHING
    PATTERN *.hpp
    PATTERN *.ipp
    PATTERN *.h
)

# add_subdirectory(examples EXCLUDE_FROM_ALL)
if(${BUILD_TESTS})
    add_subdirectory(tests)
endif()