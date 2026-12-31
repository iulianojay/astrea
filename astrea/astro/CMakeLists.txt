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
    astro
    VERSION ${ASTREA_VERSION}
    DESCRIPTION "Core Physics and Astrodynamics Library"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 26)

# Objects
set(ASTRO_BASE ${CMAKE_CURRENT_LIST_DIR}/${PROJECT_NAME})
set(ASTRO_SOURCES
    ${ASTRO_BASE}/platforms/vehicles/NullVehicle.cpp
    ${ASTRO_BASE}/platforms/vehicles/Spacecraft.cpp
    ${ASTRO_BASE}/platforms/vehicles/ThrustProfile.cpp
    ${ASTRO_BASE}/platforms/vehicles/ArcThrustVehicle.cpp
    ${ASTRO_BASE}/platforms/vehicles/ProfiledThrustVehicle.cpp
    ${ASTRO_BASE}/platforms/Vehicle.cpp
    ${ASTRO_BASE}/platforms/thrusters/Thruster.cpp

    ${ASTRO_BASE}/propagation/numerical/MeanElementIntegrator.cpp
    ${ASTRO_BASE}/state/mean_elements/mean_element_averaging.cpp
    ${ASTRO_BASE}/propagation/equations_of_motion/NumericallyAveragedEquationsOfMotion.cpp
    ${ASTRO_BASE}/state/MeanElementHistory.cpp
    ${ASTRO_BASE}/state/MeanElementSet.cpp
    ${ASTRO_BASE}/propagation/numerical/Integrator.cpp

    ${ASTRO_BASE}/propagation/analytic/LambertSolver.cpp

    ${ASTRO_BASE}/propagation/event_detection/Event.cpp
    ${ASTRO_BASE}/propagation/event_detection/EventDetector.cpp
    ${ASTRO_BASE}/propagation/event_detection/Schedule.cpp

    ${ASTRO_BASE}/propagation/event_detection/events/ImpulsiveBurn.cpp
    ${ASTRO_BASE}/propagation/event_detection/events/Deorbit.cpp
    ${ASTRO_BASE}/propagation/event_detection/events/TurnThrustersOn.cpp
    ${ASTRO_BASE}/propagation/event_detection/events/TurnThrustersOff.cpp

    ${ASTRO_BASE}/propagation/force_models/ForceModel.cpp
    ${ASTRO_BASE}/propagation/force_models/SolarRadiationPressure.cpp
    
    ${ASTRO_BASE}/propagation/force_models/space_weather/atmosphere/HarrisPriester.cpp
    ${ASTRO_BASE}/propagation/force_models/space_weather/atmosphere/JacchiaRoberts.cpp
    ${ASTRO_BASE}/propagation/force_models/space_weather/atmosphere/Nrlmsise00.cpp
    ${ASTRO_BASE}/propagation/force_models/space_weather/file_reader.cpp
    ${ASTRO_BASE}/propagation/force_models/space_weather/SpaceWeatherData.cpp

    ${ASTRO_BASE}/propagation/equations_of_motion/KeplerianVop.cpp
    ${ASTRO_BASE}/propagation/equations_of_motion/CowellsMethod.cpp
    ${ASTRO_BASE}/propagation/equations_of_motion/EquationsOfMotion.cpp
    ${ASTRO_BASE}/propagation/equations_of_motion/EquinoctialVop.cpp
    ${ASTRO_BASE}/propagation/equations_of_motion/J2MeanVop.cpp
    ${ASTRO_BASE}/propagation/equations_of_motion/TwoBody.cpp

    ${ASTRO_BASE}/state/dynamics/Covariance.cpp
    ${ASTRO_BASE}/state/dynamics/CovarianceRate.cpp
    ${ASTRO_BASE}/state/dynamics/Jacobian.cpp
    ${ASTRO_BASE}/state/dynamics/StateTransitionMatrix.cpp
    ${ASTRO_BASE}/state/dynamics/StateTransitionMatrixRate.cpp

    ${ASTRO_BASE}/state/State.cpp
    ${ASTRO_BASE}/state/StateHistory.cpp

    ${ASTRO_BASE}/state/attitude/Attitude.cpp

    ${ASTRO_BASE}/state/orbital_elements/OrbitalElements.cpp

    ${ASTRO_BASE}/state/orbital_data_formats/TwoLineElements.cpp
    ${ASTRO_BASE}/state/orbital_data_formats/GeneralPerturbations.cpp

    ${ASTRO_BASE}/systems/celestial_bodies/JplEphemerisTable.cpp

    ${ASTRO_BASE}/time/Date.cpp
    ${ASTRO_BASE}/time/clocks/UT1Clock.cpp

    ${ASTRO_BASE}/utilities/conversions.cpp
    ${ASTRO_BASE}/utilities/plotting.cpp
)

# Headers
set(ASTRO_HEADERS
    ${ASTRO_BASE}/astro.hpp
    ${ASTRO_BASE}/astro.fwd.hpp

    ${ASTRO_BASE}/frames/definitions/axes.hpp
    ${ASTRO_BASE}/frames/definitions/body_centered_inertial_frames.hpp
    ${ASTRO_BASE}/frames/definitions/body_fixed_frames.hpp
    ${ASTRO_BASE}/frames/definitions/defined_rotations.hpp
    ${ASTRO_BASE}/frames/definitions/defined_rotations_earth.hpp
    ${ASTRO_BASE}/frames/definitions/frame_registry.hpp
    ${ASTRO_BASE}/frames/definitions/primary_frame.hpp
    ${ASTRO_BASE}/frames/definitions/synodic_frames.hpp
    ${ASTRO_BASE}/frames/definitions/transformations.hpp
    ${ASTRO_BASE}/frames/definitions/dynamic_frames/EastNorthUp.hpp
    ${ASTRO_BASE}/frames/definitions/dynamic_frames/LocalHorizontalLocalVertical.hpp
    ${ASTRO_BASE}/frames/definitions/dynamic_frames/Perifocal.hpp
    ${ASTRO_BASE}/frames/definitions/dynamic_frames/RadialInTrackCrossTrack.hpp
    ${ASTRO_BASE}/frames/definitions/dynamic_frames/VelocityNormalBinormal.hpp
    ${ASTRO_BASE}/frames/definitions/dynamic_frames/tags.hpp
    ${ASTRO_BASE}/frames/definitions/dynamic_frames.hpp

    ${ASTRO_BASE}/frames/framework/Axis.hpp
    ${ASTRO_BASE}/frames/framework/BodyFixedFrame.hpp
    ${ASTRO_BASE}/frames/framework/CartesianVector.hpp
    ${ASTRO_BASE}/frames/framework/DirectionCosineMatrix.hpp
    ${ASTRO_BASE}/frames/framework/DynamicFrame.hpp
    ${ASTRO_BASE}/frames/framework/FixedOffsetFrame.hpp
    ${ASTRO_BASE}/frames/framework/Frame.hpp
    ${ASTRO_BASE}/frames/framework/Origin.hpp
    ${ASTRO_BASE}/frames/framework/frame_concepts.hpp
    ${ASTRO_BASE}/frames/framework/frame_utilities.hpp

    ${ASTRO_BASE}/frames/framework.hpp
    ${ASTRO_BASE}/frames/definitions.hpp

    ${ASTRO_BASE}/platforms/space/Constellation.hpp
    ${ASTRO_BASE}/platforms/space/Constellation.ipp
    ${ASTRO_BASE}/platforms/space/Plane.hpp
    ${ASTRO_BASE}/platforms/space/Plane.ipp
    ${ASTRO_BASE}/platforms/space/Shell.hpp
    ${ASTRO_BASE}/platforms/space/Shell.ipp

    ${ASTRO_BASE}/platforms/vehicles/Spacecraft.hpp
    ${ASTRO_BASE}/platforms/vehicles/ThrustProfile.hpp
    ${ASTRO_BASE}/platforms/vehicles/ArcThrustVehicle.hpp
    ${ASTRO_BASE}/platforms/vehicles/ProfiledThrustVehicle.hpp
    ${ASTRO_BASE}/platforms/Vehicle.hpp

    ${ASTRO_BASE}/propagation/equations_of_motion/AveragedEquationsOfMotion.hpp
    ${ASTRO_BASE}/propagation/numerical/MeanElementIntegrator.hpp
    ${ASTRO_BASE}/state/mean_elements/mean_element_averaging.hpp
    ${ASTRO_BASE}/propagation/equations_of_motion/NumericallyAveragedEquationsOfMotion.hpp
    ${ASTRO_BASE}/state/MeanElementHistory.hpp
    ${ASTRO_BASE}/state/MeanElementSet.hpp
    ${ASTRO_BASE}/propagation/numerical/Integrator.hpp
    ${ASTRO_BASE}/propagation/numerical/RungeKuttaIntegrator.hpp
    ${ASTRO_BASE}/propagation/numerical/StepWatcher.hpp
    ${ASTRO_BASE}/propagation/numerical/butcher_tableau.hpp

    ${ASTRO_BASE}/propagation/analytic/LambertSolver.hpp

    ${ASTRO_BASE}/propagation/event_detection/Event.hpp
    ${ASTRO_BASE}/propagation/event_detection/EventDetector.hpp
    ${ASTRO_BASE}/propagation/event_detection/Schedule.hpp

    ${ASTRO_BASE}/propagation/event_detection/events/NullEvent.hpp
    ${ASTRO_BASE}/propagation/event_detection/events/ImpulsiveBurn.hpp
    ${ASTRO_BASE}/propagation/event_detection/events/Deorbit.hpp
    ${ASTRO_BASE}/propagation/event_detection/events/TurnThrustersOn.hpp
    ${ASTRO_BASE}/propagation/event_detection/events/TurnThrustersOff.hpp

    ${ASTRO_BASE}/propagation/force_models/AtmosphericForce.hpp
    ${ASTRO_BASE}/propagation/force_models/PerturbingForce.hpp
    ${ASTRO_BASE}/propagation/force_models/ForceModel.hpp
    ${ASTRO_BASE}/propagation/force_models/LegendreCache.hpp
    ${ASTRO_BASE}/propagation/force_models/LegendreCache.ipp
    ${ASTRO_BASE}/propagation/force_models/NBodyForce.hpp
    ${ASTRO_BASE}/propagation/force_models/OblatenessForce.hpp
    ${ASTRO_BASE}/propagation/force_models/OblatenessForce.ipp
    ${ASTRO_BASE}/propagation/force_models/SolarRadiationPressure.hpp

    ${ASTRO_BASE}/propagation/force_models/space_weather/atmosphere/JacchiaRoberts.hpp
    ${ASTRO_BASE}/propagation/force_models/space_weather/atmosphere/HarrisPriester.hpp
    ${ASTRO_BASE}/propagation/force_models/space_weather/atmosphere/Nrlmsise00.hpp
    ${ASTRO_BASE}/propagation/force_models/space_weather/SpaceWeatherData.hpp
    ${ASTRO_BASE}/propagation/force_models/space_weather/SpaceWeatherProvider.hpp
    ${ASTRO_BASE}/propagation/force_models/space_weather/file_reader.hpp

    ${ASTRO_BASE}/propagation/equations_of_motion/KeplerianVop.hpp
    ${ASTRO_BASE}/propagation/equations_of_motion/CowellsMethod.hpp
    ${ASTRO_BASE}/propagation/equations_of_motion/EquationsOfMotion.hpp
    ${ASTRO_BASE}/propagation/equations_of_motion/J2MeanVop.hpp
    ${ASTRO_BASE}/propagation/equations_of_motion/EquinoctialVop.hpp
    ${ASTRO_BASE}/propagation/equations_of_motion/TwoBody.hpp

    ${ASTRO_BASE}/state/dynamics/Covariance.hpp
    ${ASTRO_BASE}/state/dynamics/Jacobian.hpp
    ${ASTRO_BASE}/state/dynamics/StateTransitionMatrix.hpp
    ${ASTRO_BASE}/state/dynamics/StateTransitionMatrixRate.hpp

    ${ASTRO_BASE}/state/State.hpp
    ${ASTRO_BASE}/state/StateHistory.hpp
    ${ASTRO_BASE}/state/UserDefinedState.hpp
    ${ASTRO_BASE}/state/UserDefinedStatePartial.hpp

    ${ASTRO_BASE}/state/framework/AngularElementsInterface.hpp
    ${ASTRO_BASE}/state/framework/CovarianceBase.hpp
    ${ASTRO_BASE}/state/framework/ElementMatrix.hpp
    ${ASTRO_BASE}/state/framework/JacobianBase.hpp
    ${ASTRO_BASE}/state/framework/MeanElementsInterface.hpp
    ${ASTRO_BASE}/state/framework/OrbitalElementsInterface.hpp
    ${ASTRO_BASE}/state/framework/StmBase.hpp

    ${ASTRO_BASE}/state/attitude/Attitude.hpp
    ${ASTRO_BASE}/state/attitude/Quaternion.hpp
    ${ASTRO_BASE}/state/attitude/AngularVelocities.hpp
    ${ASTRO_BASE}/state/attitude/EulerAngles.hpp

    ${ASTRO_BASE}/state/angular_elements/Cylindrical.hpp
    ${ASTRO_BASE}/state/angular_elements/Geocentric.hpp
    ${ASTRO_BASE}/state/angular_elements/Geodetic.hpp
    ${ASTRO_BASE}/state/angular_elements/Spherical.hpp

    ${ASTRO_BASE}/state/mean_elements/MeanDelaunay.hpp
    ${ASTRO_BASE}/state/mean_elements/MeanDsstEquinoctial.hpp
    ${ASTRO_BASE}/state/mean_elements/MeanEquinoctial.hpp
    ${ASTRO_BASE}/state/mean_elements/MeanKeplerian.hpp
    ${ASTRO_BASE}/state/mean_elements/MeanMotionKeplerian.hpp
    ${ASTRO_BASE}/state/mean_elements/MeanNonsingular.hpp
    ${ASTRO_BASE}/state/mean_elements/MeanPoincare.hpp
    ${ASTRO_BASE}/state/mean_elements/mean_element_conversions.hpp
    ${ASTRO_BASE}/state/mean_elements/mean_element_utilities.hpp

    ${ASTRO_BASE}/state/orbital_elements/Cartesian.hpp
    ${ASTRO_BASE}/state/orbital_elements/Equinoctial.hpp
    ${ASTRO_BASE}/state/orbital_elements/Keplerian.hpp
    ${ASTRO_BASE}/state/orbital_elements/OrbitalElements.hpp
    ${ASTRO_BASE}/state/orbital_elements/OsculatingDsstCoordinates.hpp
    
    ${ASTRO_BASE}/state/orbital_elements/partials/CartesianPartial.hpp
    ${ASTRO_BASE}/state/orbital_elements/partials/KeplerianPartial.hpp

    ${ASTRO_BASE}/state/orbital_data_formats/TwoLineElements.hpp
    ${ASTRO_BASE}/state/orbital_data_formats/GeneralPerturbations.hpp

    ${ASTRO_BASE}/state/attitude/Quaternion.hpp

    ${ASTRO_BASE}/systems/system_utilities.hpp
    ${ASTRO_BASE}/systems/eop_interpolation.hpp
    ${ASTRO_BASE}/systems/CelestialBody.hpp
    ${ASTRO_BASE}/systems/CelestialBodyParameters.hpp
    ${ASTRO_BASE}/systems/celestial_bodies.hpp
    ${ASTRO_BASE}/systems/celestial_bodies/JplEphemerisTable.hpp
    ${ASTRO_BASE}/systems/celestial_bodies/Earth/Earth.hpp
    ${ASTRO_BASE}/systems/celestial_bodies/Earth/Moon.hpp
    ${ASTRO_BASE}/systems/celestial_bodies/Mars/Deimos.hpp
    ${ASTRO_BASE}/systems/celestial_bodies/Mars/Mars.hpp
    ${ASTRO_BASE}/systems/celestial_bodies/Mars/Phobos.hpp
    ${ASTRO_BASE}/systems/celestial_bodies/Mercury/Mercury.hpp
    ${ASTRO_BASE}/systems/celestial_bodies/Neptune/Neptune.hpp
    ${ASTRO_BASE}/systems/celestial_bodies/Neptune/Triton.hpp
    ${ASTRO_BASE}/systems/celestial_bodies/Saturn/Iapetus.hpp
    ${ASTRO_BASE}/systems/celestial_bodies/Saturn/Rhea.hpp
    ${ASTRO_BASE}/systems/celestial_bodies/Saturn/Saturn.hpp
    ${ASTRO_BASE}/systems/celestial_bodies/Saturn/Titan.hpp
    ${ASTRO_BASE}/systems/celestial_bodies/Sun/Sun.hpp
    ${ASTRO_BASE}/systems/celestial_bodies/Uranus/Uranus.hpp
    ${ASTRO_BASE}/systems/celestial_bodies/Uranus/Titania.hpp
    ${ASTRO_BASE}/systems/celestial_bodies/Uranus/Oberon.hpp
    ${ASTRO_BASE}/systems/celestial_bodies/Venus/Venus.hpp

    ${ASTRO_BASE}/time/Date.hpp
    ${ASTRO_BASE}/time/Interval.hpp
    ${ASTRO_BASE}/time/clocks/JulianDateClock.hpp
    ${ASTRO_BASE}/time/clocks/GeocentricCoordinateTimeClock.hpp
    ${ASTRO_BASE}/time/clocks/TerrestrialTimeClock.hpp
    ${ASTRO_BASE}/time/clocks/UT1Clock.hpp
    ${ASTRO_BASE}/time/clocks/BarycentricDynamicalTimeClock.hpp
    ${ASTRO_BASE}/time/clocks/BarycentricCoordinateTimeClock.hpp

    ${ASTRO_BASE}/types/typedefs.hpp
    ${ASTRO_BASE}/types/tuple_hash.hpp
    ${ASTRO_BASE}/types/variant_util.hpp

    ${ASTRO_BASE}/utilities/conversions.hpp
)

# Build ephemeris files
option(BUILD_SUN "Build Sun Ephemeris" ON)
option(BUILD_MERCURY "Build Mercury Ephemeris" OFF)
option(BUILD_EARTH "Build Earth Ephemeris" ON)
option(BUILD_MARS "Build Mars Ephemeris" OFF)
option(BUILD_VENUS "Build Venus Ephemeris" OFF)
option(BUILD_JUPITER "Build Jupiter Ephemeris" OFF)
option(BUILD_SATURN "Build Saturn Ephemeris" OFF)
option(BUILD_URANUS "Build Uranus Ephemeris" OFF)
option(BUILD_NEPTUNE "Build Neptune Ephemeris" OFF)
set(BUILD_EPHEMERIDES(BUILD_SUN OR BUILD_MERCURY OR BUILD_EARTH OR BUILD_MARS OR BUILD_VENUS OR BUILD_JUPITER OR BUILD_SATURN OR BUILD_URANUS OR BUILD_NEPTUNE))

set(EPHEMERIS_COMPILE_DEFINES "")
generate_ephemeris_files(${CMAKE_CURRENT_LIST_DIR})

# Build EoP files
option(BUILD_EOP "Build Earth Orientation Parameters" ON)
set(EOP_START_YEAR "1990" CACHE STRING "Discard Earth Orientation Parameters before this year (empty keeps all). Earlier dates use the first retained row.")
generate_eop_files(${CMAKE_CURRENT_LIST_DIR})

# Speed up inertial <-> Earth-fixed rotations by interpolating the nutation series on an hourly grid (~2e-5 arcsec error)
option(INTERPOLATE_NUTATION "Interpolate nutation angles hourly instead of evaluating the full series every call" ON)
if(${INTERPOLATE_NUTATION})
    list(APPEND EPHEMERIS_COMPILE_DEFINES ASTREA_INTERPOLATE_NUTATION)
endif()

# Includes
set(ASTRO_DIRS
    ${CMAKE_CURRENT_LIST_DIR}
    ${CMAKE_CURRENT_LIST_DIR}/../math
    ${CMAKE_CURRENT_LIST_DIR}/../snapshot
    ${CMAKE_CURRENT_LIST_DIR}/../units
    ${CMAKE_CURRENT_LIST_DIR}/../utilities
)
include_directories(${ASTRO_DIRS})

# Find library
set(ASTRO_LIBS
    mp-units::mp-units
    matplot
    nlohmann_json::nlohmann_json
    gtl
    nrlmsise00::nrlmsise00
)

# Shared library
add_library(${PROJECT_NAME}_shared SHARED ${ASTRO_SOURCES} ${ASTRO_HEADERS})
add_library(astrea::astro ALIAS ${PROJECT_NAME}_shared)

if(${BUILD_EPHEMERIDES})
    add_dependencies(${PROJECT_NAME}_shared generated_ephemerides)
endif()
if(${BUILD_EOP})
    add_dependencies(${PROJECT_NAME}_shared generated_eop_files)
endif()

set_target_properties      (${PROJECT_NAME}_shared PROPERTIES VERSION ${PROJECT_VERSION} OUTPUT_NAME ${PROJECT_NAME} CLEAN_DIRECT_OUTPUT 1 INSTALL_RPATH "$ORIGIN")
target_link_libraries      (${PROJECT_NAME}_shared PUBLIC math_shared utilities_shared ${ASTRO_LIBS})
target_include_directories (${PROJECT_NAME}_shared PUBLIC ${ASTRO_DIRS} ${CMAKE_CURRENT_BINARY_DIR}/include)

if(WIN32)
    target_compile_definitions (${PROJECT_NAME}_shared PUBLIC ${EPHEMERIS_COMPILE_DEFINES} "_ASTRO_ROOT_=\"${CMAKE_CURRENT_LIST_DIR}\"" WIN32_LEAN_AND_MEAN NOMINMAX)
else()
    target_compile_definitions (${PROJECT_NAME}_shared PUBLIC ${EPHEMERIS_COMPILE_DEFINES} "_ASTRO_ROOT_=\"${CMAKE_CURRENT_LIST_DIR}\"")
endif()

# Install shared library (DLL)
install(TARGETS ${PROJECT_NAME}_shared
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)

# Install matplot shared library so dependents (benchmarks, tests) can find it at runtime
install(TARGETS matplot
    LIBRARY DESTINATION lib
)

# Static library
if(${BUILD_STATIC})
    add_library(${PROJECT_NAME}_static STATIC ${ASTRO_SOURCES} ${ASTRO_HEADERS})
    add_library(astrea::astro_static ALIAS ${PROJECT_NAME}_static)

    if(${BUILD_EPHEMERIDES})
        add_dependencies(${PROJECT_NAME}_static generated_ephemerides)
    endif()
    if(${BUILD_EOP})
        add_dependencies(${PROJECT_NAME}_static generated_eop_files)
    endif()

    set_target_properties      (${PROJECT_NAME}_static PROPERTIES VERSION ${PROJECT_VERSION} OUTPUT_NAME ${PROJECT_NAME} CLEAN_DIRECT_OUTPUT 1 SUFFIX .a.${PROJECT_VERSION})
    target_link_libraries      (${PROJECT_NAME}_static PUBLIC math_static utilities_static ${ASTRO_LIBS})
    target_include_directories (${PROJECT_NAME}_static PUBLIC ${ASTRO_DIRS} ${CMAKE_CURRENT_BINARY_DIR}/include)
    target_compile_definitions (${PROJECT_NAME}_static PUBLIC ${EPHEMERIS_COMPILE_DEFINES} "_ASTRO_ROOT_=\"${CMAKE_CURRENT_LIST_DIR}\"")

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
    DIRECTORY ${ASTRO_BASE}
    DESTINATION include
    FILES_MATCHING
    PATTERN *.hpp
    PATTERN *.ipp
    PATTERN *.h
)

# Install generated ephemeris headers (directory may not exist if no ephemerides are built)
if(${BUILD_EPHEMERIDES})
    install(
        DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/include/astro/ephemerides
        DESTINATION include/astro
        FILES_MATCHING PATTERN *.hpp
    )
endif()
if(${BUILD_EOP})
    install(
        DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/include/astro/eop
        DESTINATION include/astro
        FILES_MATCHING PATTERN *.hpp
    )
endif()

# Install data files (gravity models, JPL ephemeris data, etc.)
install(
    DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/data
    DESTINATION share/astrea/astro
)

if(${BUILD_EXAMPLES})
    add_subdirectory(examples)
endif()

if(${BUILD_TESTS})
    add_subdirectory(tests)
endif()

if (${BUILD_BENCHMARKS})
    add_subdirectory(benchmarks)
endif()