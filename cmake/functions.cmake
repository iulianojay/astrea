# Copyright (c) 2025 Jay Iuliano
#
# This file is part of Astrea.
# Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
# as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
# Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
# of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
# have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.

cmake_minimum_required(VERSION 3.28.3)

# Test build function
function(build_tests CURRENT_PROJECT TEST_TYPE TEST_FILES USE_HELPER_HDRS HELPER_SRCS)

    if(NOT TEST_FILES)
        return()
    endif()
    string(TOLOWER ${TEST_TYPE} TEST_TYPE_LOWER)
    set(TEST_INCLUDE_DIRS ${CMAKE_INSTALL_PREFIX}/include ${CMAKE_INSTALL_PREFIX}/lib ${CMAKE_INSTALL_PREFIX}/bin)
    set(TEST_COMPILE_OPTIONS "")
    if (NOT MSVC)
        set(TEST_COMPILE_OPTIONS -Wno-parentheses -Wno-unused-but-set-variable -Wno-unused-variable -Wno-unused-local-typedefs)
    endif()

    # Helper sources are compiled once and shared by every test, rather than once per test
    set(HELPER_TARGET "")
    if(HELPER_SRCS)
        set(HELPER_TARGET ${CURRENT_PROJECT}_${TEST_TYPE_LOWER}_test_helpers)
        add_library(${HELPER_TARGET} OBJECT ${HELPER_SRCS})
        target_compile_options(${HELPER_TARGET} PRIVATE ${TEST_COMPILE_OPTIONS})
        target_include_directories(${HELPER_TARGET} PRIVATE ${TEST_INCLUDE_DIRS})
        target_link_libraries(${HELPER_TARGET} PRIVATE ${CURRENT_PROJECT}_shared GTest::gtest)
    endif()

    # gtest and the units headers are included by nearly every test, so they are precompiled once by the first test and
    # reused by the rest (which therefore share the same compile options). Library umbrella headers are deliberately left
    # out: GCC still instantiates and emits everything a precompiled header pulls in for every file, so precompiling a
    # whole library made each test pay for all of it.
    set(PRECOMPILED_HEADERS <gtest/gtest.h>)
    get_target_property(LIBRARY_INCLUDE_DIRS ${CURRENT_PROJECT}_shared INCLUDE_DIRECTORIES)
    list(FILTER LIBRARY_INCLUDE_DIRS INCLUDE REGEX "/units/?$")
    if(LIBRARY_INCLUDE_DIRS)
        list(APPEND PRECOMPILED_HEADERS <units/units.hpp>)
    endif()
    set(PRECOMPILED_HEADER_TARGET "")

    foreach(TEST_FILE ${TEST_FILES})

        message(" -- Building Test: ${TEST_FILE}")

        # Get executable name and build target
        if (${TEST_TYPE} STREQUAL "UNIT")
            get_filename_component(TEST_EXE ${TEST_FILE} NAME_WE)
        else()
            cmake_path(GET TEST_FILE PARENT_PATH full_parent_path)
            get_filename_component(TEST_EXE ${full_parent_path} NAME)
        endif()
        set(TEST_EXE ${TEST_EXE}.test)
        add_executable(${TEST_EXE} ${TEST_FILE})

        # Set properties
        target_compile_options(${TEST_EXE} PUBLIC ${TEST_COMPILE_OPTIONS})
        set_target_properties(${TEST_EXE} PROPERTIES
            OUTPUT_NAME ${TEST_EXE}
            INSTALL_RPATH "\$ORIGIN/../../lib"
        )
        set(GTEST_CREATE_SHARED_LIBRARY 1)
        set(BUILD_GMOCK OFF)

        # Helper files
        target_sources(${TEST_EXE} PRIVATE ${HELPER_HDRS})
        if(HELPER_TARGET)
            target_sources(${TEST_EXE} PRIVATE $<TARGET_OBJECTS:${HELPER_TARGET}>)
        endif()

        # Precompiled headers
        if(ASTREA_TEST_PCH)
            if(PRECOMPILED_HEADER_TARGET)
                target_precompile_headers(${TEST_EXE} REUSE_FROM ${PRECOMPILED_HEADER_TARGET})
            else()
                target_precompile_headers(${TEST_EXE} PRIVATE ${PRECOMPILED_HEADERS})
                set(PRECOMPILED_HEADER_TARGET ${TEST_EXE})
            endif()
        endif()

        # Includes
        target_include_directories(${TEST_EXE} PRIVATE ${TEST_INCLUDE_DIRS})

        # Dependencies
        target_link_libraries(${TEST_EXE} PRIVATE ${CURRENT_PROJECT}_shared GTest::gtest_main)

        # Install
        if (${TEST_TYPE} STREQUAL "UNIT")
            install(TARGETS ${TEST_EXE} RUNTIME DESTINATION bin/unit)
        else()
            install(TARGETS ${TEST_EXE} RUNTIME DESTINATION bin/regression)
        endif()

        # Send to gtest
        gtest_discover_tests(${TEST_EXE} DISCOVERY_MODE PRE_TEST)

        add_dependencies(${CURRENT_PROJECT}_tests ${TEST_EXE})

    endforeach(TEST_FILE ${TEST_FILES})

endfunction()

# Benchmark build function
function(build_benchmarks CURRENT_PROJECT BENCHMARK_FILES HELPER_HDRS HELPER_SRCS)

    foreach(BENCHMARK_FILE ${BENCHMARK_FILES})

        message(" -- Building Benchmark: ${BENCHMARK_FILE}")

        # Get executable name and build target
        cmake_path(GET BENCHMARK_FILE PARENT_PATH full_parent_path)
        get_filename_component(BENCHMARK_EXE ${full_parent_path} NAME)
        set(BENCHMARK_EXE ${BENCHMARK_EXE}.benchmark)
        add_executable(${BENCHMARK_EXE} ${BENCHMARK_FILE})

        # Set properties
        if (NOT MSVC)
            target_compile_options(${BENCHMARK_EXE} PUBLIC -Wno-parentheses -Wno-unused-but-set-variable -Wno-unused-variable -Wno-unused-local-typedefs)
        endif()
        set_target_properties(${BENCHMARK_EXE} PROPERTIES OUTPUT_NAME ${BENCHMARK_EXE})

        # Helper files
        target_sources(${BENCHMARK_EXE} PRIVATE ${HELPER_HDRS} ${HELPER_SRCS})

        # Includes
        target_include_directories(${BENCHMARK_EXE} PRIVATE ${CMAKE_INSTALL_PREFIX}/include ${CMAKE_INSTALL_PREFIX}/lib ${CMAKE_INSTALL_PREFIX}/bin)

        # Dependencies
        target_link_libraries(${BENCHMARK_EXE} PRIVATE ${CURRENT_PROJECT}_shared benchmark::benchmark)

        # Install
        install(TARGETS ${BENCHMARK_EXE} RUNTIME DESTINATION bin/benchmarks)

        # Send to gtest
        add_dependencies(${CURRENT_PROJECT}_benchmarks ${BENCHMARK_EXE})

    endforeach(BENCHMARK_FILE ${BENCHMARK_FILES})

endfunction()

# Example build function
function(build_examples EXAMPLE_FILES)

    foreach(EXAMPLE_FILE ${EXAMPLE_FILES})

        cmake_path(GET EXAMPLE_FILE PARENT_PATH EXAMPLE_DIRECTORY)
        get_filename_component(EXAMPLE_NAME ${EXAMPLE_DIRECTORY} NAME)

        message(" -- Building Example: ${EXAMPLE_NAME}")

        add_executable         (${EXAMPLE_NAME} ${EXAMPLE_FILE})
        set_target_properties  (${EXAMPLE_NAME} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${EXAMPLE_DIRECTORY}/bin)
        if (NOT MSVC)
            target_compile_options (${EXAMPLE_NAME} PUBLIC -Wno-parentheses -Wno-unused-but-set-variable -Wno-unused-variable -Wno-unused-local-typedefs)
        endif()
        target_link_libraries  (${EXAMPLE_NAME} PUBLIC astrea::astrea)

    endforeach(EXAMPLE_FILE ${EXAMPLE_FILES})

endfunction()

function(generate_ephemeris_files PROJECT_SOURCE_DIRECTORY)

    set(PLANETARY_BASE ${ASTRO_BASE}/systems/planetary_bodies)
    set(BODY_HEADERS "")
    set(BODY_SOURCES "")

    message(" -- Ephemeris Generation Options:")
    message(" ---- BUILD_SUN: ${BUILD_SUN}")
    message(" ---- BUILD_MERCURY: ${BUILD_MERCURY}")
    message(" ---- BUILD_EARTH: ${BUILD_EARTH}")
    message(" ---- BUILD_MARS: ${BUILD_MARS}")
    message(" ---- BUILD_VENUS: ${BUILD_VENUS}")
    message(" ---- BUILD_JUPITER: ${BUILD_JUPITER}")
    message(" ---- BUILD_SATURN: ${BUILD_SATURN}")
    message(" ---- BUILD_URANUS: ${BUILD_URANUS}")
    message(" ---- BUILD_NEPTUNE: ${BUILD_NEPTUNE}")

    if (NOT ${BUILD_EPHEMERIDES})
        return()
    endif()

    set(SYSTEM_BODIES "")
    set(BODY_EPHEMERIS_HEADERS "")
    set(BODY_EPHEMERIS_SOURCES "")
    set(ALL_DEFINES "")

    if (${BUILD_SUN})
        build_system_ephemeris(Sun Sun)
        set(ALL_DEFINES ${ALL_DEFINES} ASTREA_BUILD_SUN_EPHEMERIS)
    endif()

    if (${BUILD_MERCURY})
        build_system_ephemeris(Mercury Mercury)
        set(ALL_DEFINES ${ALL_DEFINES} ASTREA_BUILD_MERCURY_EPHEMERIS)
    endif()

    if (${BUILD_VENUS})
        build_system_ephemeris(Venus Venus)
        set(ALL_DEFINES ${ALL_DEFINES} ASTREA_BUILD_VENUS_EPHEMERIS)
    endif()

    if (${BUILD_EARTH})
        set(SYSTEM_BODIES Earth Moon)
        build_system_ephemeris(Earth "${SYSTEM_BODIES}")
        set(ALL_DEFINES ${ALL_DEFINES} ASTREA_BUILD_EARTH_EPHEMERIS)
    endif()

    if (${BUILD_MARS})
        set(SYSTEM_BODIES Mars) # Phobos Deimos)
        build_system_ephemeris(Mars "${SYSTEM_BODIES}")
        set(ALL_DEFINES ${ALL_DEFINES} ASTREA_BUILD_MARS_EPHEMERIS)
    endif()

    if (${BUILD_JUPITER})
        set(SYSTEM_BODIES Jupiter) # Io Europa Ganymede Callisto)
        build_system_ephemeris(Jupiter "${SYSTEM_BODIES}")
        set(ALL_DEFINES ${ALL_DEFINES} ASTREA_BUILD_JUPITER_EPHEMERIS)
    endif()

    if (${BUILD_SATURN})
        set(SYSTEM_BODIES Saturn) # Titan Rhea Iapetus)
        build_system_ephemeris(Saturn "${SYSTEM_BODIES}")
        set(ALL_DEFINES ${ALL_DEFINES} ASTREA_BUILD_SATURN_EPHEMERIS)
    endif()

    if (${BUILD_URANUS})
        set(SYSTEM_BODIES Uranus) # Titania Oberon)
        build_system_ephemeris(Uranus "${SYSTEM_BODIES}")
        set(ALL_DEFINES ${ALL_DEFINES} ASTREA_BUILD_URANUS_EPHEMERIS)
    endif()

    if (${BUILD_NEPTUNE})
        set(SYSTEM_BODIES Neptune) # Triton)
        build_system_ephemeris(Neptune "${SYSTEM_BODIES}")
        set(ALL_DEFINES ${ALL_DEFINES} ASTREA_BUILD_NEPTUNE_EPHEMERIS)
    endif()
    set(EPHEMERIS_COMPILE_DEFINES ${ALL_DEFINES} PARENT_SCOPE)

    string(REPLACE ";"  ", " PRINTABLE_BODIES "${ALL_BODIES}")
    message(" -- Bodies to Compile Ephemerides for: " ${PRINTABLE_BODIES})
    string(REPLACE ";"  "\n\t" PRINTABLE_HEADERS "${BODY_EPHEMERIS_HEADERS}")
    string(REPLACE ";"  "\n\t" PRINTABLE_SOURCES "${BODY_EPHEMERIS_SOURCES}")
    message(" -- Compiled Ephemeride HEADERS: \n\t" ${PRINTABLE_HEADERS})
    message(" -- Compiled Ephemeride SOURCES: \n\t" ${PRINTABLE_SOURCES})

    string(REPLACE ";"  " " PYTHONIC_BODIES "${ALL_BODIES}")
    find_package(Python3 COMPONENTS Interpreter)
    if(NOT Python3_FOUND)
        message(FATAL_ERROR "Python 3 is required for ephemeris generation but was not found")
    endif()
    message("Python3 Found. Using executable at ${Python3_EXECUTABLE}")

    add_custom_command(
        OUTPUT
            ${BODY_EPHEMERIS_HEADERS}
            ${BODY_EPHEMERIS_SOURCES}
        COMMAND ${Python3_EXECUTABLE} ${PROJECT_SOURCE_DIRECTORY}/pyastro/jpl_ephemeris_parser.py -o ${CMAKE_CURRENT_BINARY_DIR}/include/astro/ephemerides --bodies ${PYTHONIC_BODIES}
        DEPENDS
            ${PROJECT_SOURCE_DIRECTORY}/pyastro/jpl_ephemeris_parser.py
        WORKING_DIRECTORY ${PROJECT_SOURCE_DIRECTORY}
        COMMENT " -- Generating Ephemerides for: ${PRINTABLE_BODIES}"
    )
    add_custom_target(generated_ephemerides
        DEPENDS ${BODY_EPHEMERIS_HEADERS} ${BODY_EPHEMERIS_SOURCES}
    )

    set(ASTRO_HEADERS ${ASTRO_HEADERS} ${BODY_EPHEMERIS_HEADERS} PARENT_SCOPE)
    set(ASTRO_SOURCES ${ASTRO_SOURCES} ${BODY_EPHEMERIS_SOURCES} PARENT_SCOPE)

endfunction()

function(build_system_ephemeris BODY_SYSTEM SYSTEM_BODIES)

    set(ALL_BODIES ${ALL_BODIES} ${SYSTEM_BODIES} PARENT_SCOPE)
    set(PLANETARY_BASE ${CMAKE_CURRENT_BINARY_DIR}/include/astro/ephemerides)

    set(ALL_EPHEMERIS_HEADERS "")
    set(ALL_EPHEMERIS_SOURCES "")
    foreach(BODY ${SYSTEM_BODIES})

        if (BODY STREQUAL "Earth")
            set(ALL_EPHEMERIS_HEADERS ${ALL_EPHEMERIS_HEADERS} "${PLANETARY_BASE}/${BODY_SYSTEM}/EarthFromEmbEphemerisTable.hpp")
            set(ALL_EPHEMERIS_SOURCES ${ALL_EPHEMERIS_SOURCES} "${PLANETARY_BASE}/${BODY_SYSTEM}/EarthFromEmbEphemerisTable.cpp")
            set(ALL_EPHEMERIS_HEADERS ${ALL_EPHEMERIS_HEADERS} "${PLANETARY_BASE}/${BODY_SYSTEM}/EmbEphemerisTable.hpp")
            set(ALL_EPHEMERIS_SOURCES ${ALL_EPHEMERIS_SOURCES} "${PLANETARY_BASE}/${BODY_SYSTEM}/EmbEphemerisTable.cpp")
        else()
            set(ALL_EPHEMERIS_HEADERS ${ALL_EPHEMERIS_HEADERS} "${PLANETARY_BASE}/${BODY_SYSTEM}/${BODY}EphemerisTable.hpp")
            set(ALL_EPHEMERIS_SOURCES ${ALL_EPHEMERIS_SOURCES} "${PLANETARY_BASE}/${BODY_SYSTEM}/${BODY}EphemerisTable.cpp")
        endif()

    endforeach()

    set(BODY_EPHEMERIS_HEADERS ${BODY_EPHEMERIS_HEADERS} ${ALL_EPHEMERIS_HEADERS} PARENT_SCOPE)
    set(BODY_EPHEMERIS_SOURCES ${BODY_EPHEMERIS_SOURCES} ${ALL_EPHEMERIS_SOURCES} PARENT_SCOPE)

endfunction()


function(generate_eop_files PROJECT_SOURCE_DIRECTORY)

    message(" -- Earth Orientation Parameters Generation Options:")
    message(" ---- BUILD_EOP: ${BUILD_EOP}")
    message(" ---- EOP_FILE: ${EOP_FILE}")
    message(" ---- REBUILD_EOP: ${REBUILD_EOP}")
    message(" ---- EOP_START_YEAR: ${EOP_START_YEAR}")

    if (NOT ${BUILD_EOP})
        return()
    elseif (NOT EXISTS ${EOP_FILE})
        message(FATAL_ERROR "EOP file, ${EOP_FILE}, not found. Please provide a valid EOP file.")
    endif()

    set(EOP_START_YEAR_ARGS "")
    if (EOP_START_YEAR)
        set(EOP_START_YEAR_ARGS --start-year ${EOP_START_YEAR})
    endif()

    set(EOP_BASE ${CMAKE_CURRENT_BINARY_DIR}/include/astro/eop)
    set(EOP_HEADERS "${EOP_BASE}/EarthOrientationParameters.hpp")
    set(EOP_SOURCES "${EOP_BASE}/EarthOrientationParameters.cpp")

    # The generated file is only a data table; optimizing it costs minutes and gigabytes of memory for no benefit.
    set_source_files_properties(${EOP_SOURCES} PROPERTIES
        GENERATED TRUE
        COMPILE_OPTIONS "$<IF:$<CXX_COMPILER_ID:MSVC>,/Od,-O0>"
    )
    find_package(Python3 COMPONENTS Interpreter)
    if(NOT Python3_FOUND)
        message(FATAL_ERROR "Python 3 is required for eop file generation but was not found")
    endif()
    message("Python3 Found. Using executable at ${Python3_EXECUTABLE}")
    
    add_custom_command(
        OUTPUT
            ${EOP_HEADERS}
            ${EOP_SOURCES}
        COMMAND ${Python3_EXECUTABLE} ${PROJECT_SOURCE_DIRECTORY}/pyastro/eop_parser.py -o ${CMAKE_CURRENT_BINARY_DIR}/include/astro/eop --infile ${EOP_FILE} --rebuild ${REBUILD_EOP} ${EOP_START_YEAR_ARGS}
        DEPENDS
            ${PROJECT_SOURCE_DIRECTORY}/pyastro/eop_parser.py
            ${EOP_FILE}
        WORKING_DIRECTORY ${PROJECT_SOURCE_DIRECTORY}
        COMMENT " -- Generating Earth Orientation Parameters from: ${EOP_FILE}"
    )
    add_custom_target(generated_eop_files
        DEPENDS ${EOP_HEADERS} ${EOP_SOURCES}
    )

    set(ASTRO_HEADERS ${ASTRO_HEADERS} ${EOP_HEADERS} PARENT_SCOPE)
    set(ASTRO_SOURCES ${ASTRO_SOURCES} ${EOP_SOURCES} PARENT_SCOPE)

endfunction()

function(get_version_from_git)
    find_package(Git QUIET)
    if(NOT Git_FOUND)
        message(WARNING "Git not found")
        # Try to use environment variable as fallback
        if(DEFINED ENV{ASTREA_VERSION})
            message(STATUS "Using fallback version from environment: $ENV{ASTREA_VERSION}")
            set(ASTREA_VERSION $ENV{ASTREA_VERSION} PARENT_SCOPE)
            return()
        endif()
        message(WARNING "No version information available")
        set(ASTREA_VERSION "0.0.0" PARENT_SCOPE)
        return()
    endif()

    execute_process(
        COMMAND ${GIT_EXECUTABLE} describe --tags --always
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        OUTPUT_VARIABLE GIT_TAG
        OUTPUT_STRIP_TRAILING_WHITESPACE
        RESULT_VARIABLE GIT_RESULT
    )

    if(NOT GIT_RESULT EQUAL 0)
        message(WARNING "Failed to get git tag")
        # Try to use environment variable as fallback
        if(DEFINED ENV{ASTREA_VERSION})
            message(STATUS "Using fallback version from environment: $ENV{ASTREA_VERSION}")
            set(ASTREA_VERSION $ENV{ASTREA_VERSION} PARENT_SCOPE)
            return()
        endif()
        message(WARNING "No version information available")
        set(ASTREA_VERSION "0.0.0" PARENT_SCOPE)
        return()
    endif()

    execute_process(
        COMMAND ${GIT_EXECUTABLE} rev-parse --short=7 HEAD
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        OUTPUT_VARIABLE GIT_COMMIT_SHORT_HASH
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )

    string(REGEX REPLACE "^v" "" CLEAN_TAG "${GIT_TAG}")
    if(CLEAN_TAG MATCHES "^([0-9]+)\\.([0-9]+)\\.([0-9]+)(-.*)?$")

        set(ASTREA_VERSION_MAJOR ${CMAKE_MATCH_1})
        set(ASTREA_VERSION_MAJOR ${CMAKE_MATCH_1} PARENT_SCOPE)
        set(ASTREA_VERSION_MINOR ${CMAKE_MATCH_2})
        set(ASTREA_VERSION_MINOR ${CMAKE_MATCH_2} PARENT_SCOPE)
        set(ASTREA_VERSION_PATCH ${CMAKE_MATCH_3})
        set(ASTREA_VERSION_PATCH ${CMAKE_MATCH_3} PARENT_SCOPE)

        set(ASTREA_FULL_VERSION "${CMAKE_MATCH_1}.${CMAKE_MATCH_2}.${CMAKE_MATCH_3}+${GIT_COMMIT_SHORT_HASH}")
        set(ASTREA_FULL_VERSION "${CMAKE_MATCH_1}.${CMAKE_MATCH_2}.${CMAKE_MATCH_3}+${GIT_COMMIT_SHORT_HASH}" PARENT_SCOPE)
        set(ASTREA_VERSION "${CMAKE_MATCH_1}.${CMAKE_MATCH_2}.${CMAKE_MATCH_3}")
        set(ASTREA_VERSION "${CMAKE_MATCH_1}.${CMAKE_MATCH_2}.${CMAKE_MATCH_3}" PARENT_SCOPE)
    else()
        message(WARNING "Tag '${CLEAN_TAG}' does not match semver format")
        if(DEFINED ENV{ASTREA_VERSION})
            message(STATUS "Using fallback version from environment: $ENV{ASTREA_VERSION}")
            set(ASTREA_VERSION $ENV{ASTREA_VERSION} PARENT_SCOPE)
            return()
        endif()
        message(WARNING "No version information available")
        set(ASTREA_VERSION "0.0.0" PARENT_SCOPE)
    endif()
endfunction()
