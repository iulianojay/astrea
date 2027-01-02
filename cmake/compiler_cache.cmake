# Copyright (c) 2026 Jay Iuliano
#
# This file is part of Astrea.
# Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
# as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
# Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
# of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
# have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.

# Compile through ccache when it is installed, unless a compiler launcher is already configured (CI sets its own)
option(ASTREA_USE_CCACHE "Compile through ccache when it is installed" ON)

if(ASTREA_USE_CCACHE AND NOT CMAKE_CXX_COMPILER_LAUNCHER AND NOT CMAKE_C_COMPILER_LAUNCHER)
    find_program(CCACHE_PROGRAM ccache)
    if(CCACHE_PROGRAM)
        execute_process(COMMAND ${CCACHE_PROGRAM} --version OUTPUT_VARIABLE CCACHE_VERSION_OUTPUT ERROR_QUIET)
        string(REGEX MATCH "version ([0-9]+\\.[0-9]+)" _ "${CCACHE_VERSION_OUTPUT}")
        set(CCACHE_VERSION ${CMAKE_MATCH_1})

        # Precompiled headers are only cached with these sloppiness settings. ccache 4.8+ takes them as arguments;
        # older versions need them in the user's ccache configuration.
        set(CCACHE_LAUNCHER ${CCACHE_PROGRAM})
        if(CCACHE_VERSION VERSION_GREATER_EQUAL 4.8)
            list(APPEND CCACHE_LAUNCHER "sloppiness=pch_defines,time_macros,include_file_mtime,include_file_ctime")
        endif()

        set(CMAKE_C_COMPILER_LAUNCHER ${CCACHE_LAUNCHER})
        set(CMAKE_CXX_COMPILER_LAUNCHER ${CCACHE_LAUNCHER})
        message(STATUS "Compiling through ccache ${CCACHE_VERSION} (${CCACHE_PROGRAM})")
    endif()
endif()
