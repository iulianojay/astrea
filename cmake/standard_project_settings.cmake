# Copyright (c) 2025 Jay Iuliano
# 
# This file is part of Astrea.
# Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
# as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
# Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
# of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
# have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.

# We always build math, units, and utilities
option(BUILD_ASTRO "Build the Astrodynamics library" ON)
option(BUILD_HELIOS "Build the Helios library" ON)
option(BUILD_TRACE "Build the Trace library" ON)
option(BUILD_SNAPSHOT "Build the Snapshot library" ON)
option(BUILD_STATIC "Build static libraries" OFF)
option(BUILD_TESTS "Build tests" OFF)
option(BUILD_EXAMPLES "Build examples" OFF)

if (BUILD_HELIOS OR BUILD_TRACE)
    set(BUILD_SNAPSHOT ON)
endif()
if (BUILD_HELIOS OR BUILD_TRACE OR BUILD_SNAPSHOT)
    set(BUILD_ASTRO ON)
endif()

# Compiler flags - Platform specific
if(MSVC)
    # MSVC (Visual Studio) flags
    set(COMMON_FLAGS "/DWL=64 /bigobj /Zc:preprocessor /Zc:lambda")
    set(DEBUG_FLAGS "${COMMON_FLAGS} /Od /Zi")
    set(RELEASE_FLAGS "${COMMON_FLAGS} /O2 /fp:fast")
    set(RELWITHHDEBINFO_FLAGS "${RELEASE_FLAGS} /Zi")

    set(C_FLAGS "/W3")
    set(CXX_FLAGS "/W3 /EHsc /std:c++latest /permissive- /Zc:__cplusplus")

    # Disable specific MSVC warnings if needed
    # add_compile_options(/wd4996) # Disable deprecation warnings
elseif(MINGW)
    # MinGW (Windows GCC) flags
    set(COMMON_C_FLAGS "-DWL=64 -m64 -fPIC -fdiagnostics-color=always")
    set(COMMON_CXX_FLAGS "${COMMON_C_FLAGS}")
    set(C_DEBUG_FLAGS "${COMMON_C_FLAGS} -g -fno-inline -fno-inline-small-functions -fno-default-inline -O0")
    set(C_RELEASE_FLAGS "${COMMON_C_FLAGS} -O3 -ffinite-loops")
    set(C_RELWITHDEBINFO_FLAGS "${C_RELEASE_FLAGS} -g")
    set(CXX_DEBUG_FLAGS "${COMMON_CXX_FLAGS} -g -fno-inline -fno-inline-small-functions -fno-default-inline -O0")
    set(CXX_RELEASE_FLAGS "${COMMON_CXX_FLAGS} -O3 -ffinite-loops")
    set(CXX_RELWITHDEBINFO_FLAGS "${CXX_RELEASE_FLAGS} -g")

    set(C_FLAGS "-Wall -Wl,--kill-at")
    set(CXX_FLAGS "-Wall -Wl,--kill-at -fpermissive")
elseif(UNIX AND NOT APPLE)
    # Linux GCC flags
    set(COMMON_C_FLAGS "-DWL=64 -m64 -fPIC -mfpmath=sse -DLINUX -fdiagnostics-color=always")
    set(COMMON_CXX_FLAGS "${COMMON_C_FLAGS}") # -freport-bug
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        set(COMMON_CXX_FLAGS "${COMMON_CXX_FLAGS} -freflection")
    endif()
    set(C_DEBUG_FLAGS "${COMMON_C_FLAGS} -g -fno-inline -fno-inline-small-functions -fno-default-inline --coverage -fprofile-update=atomic -O0")
    set(C_RELEASE_FLAGS "${COMMON_C_FLAGS} -O3 -ffinite-loops")
    set(C_RELWITHDEBINFO_FLAGS "${C_RELEASE_FLAGS} -g")
    set(CXX_DEBUG_FLAGS "${COMMON_CXX_FLAGS} -g -fno-inline -fno-inline-small-functions -fno-default-inline --coverage -fprofile-update=atomic -O0")
    set(CXX_RELEASE_FLAGS "${COMMON_CXX_FLAGS} -O3 -ffinite-loops")
    set(CXX_RELWITHDEBINFO_FLAGS "${CXX_RELEASE_FLAGS} -g")

    set(C_FLAGS "-Wall")
    set(CXX_FLAGS "-Wall -fpermissive")
else()
    # Other platforms (macOS, etc.)
    set(COMMON_C_FLAGS "-DWL=64 -m64 -fPIC")
    set(COMMON_CXX_FLAGS "${COMMON_C_FLAGS}")
    set(C_DEBUG_FLAGS "${COMMON_C_FLAGS} -g -O0")
    set(C_RELEASE_FLAGS "${COMMON_C_FLAGS} -O3")
    set(C_RELWITHDEBINFO_FLAGS "${C_RELEASE_FLAGS} -g")
    set(CXX_DEBUG_FLAGS "${COMMON_CXX_FLAGS} -g -O0")
    set(CXX_RELEASE_FLAGS "${COMMON_CXX_FLAGS} -O3")
    set(CXX_RELWITHDEBINFO_FLAGS "${CXX_RELEASE_FLAGS} -g")

    set(C_FLAGS "-Wall")
    set(CXX_FLAGS "-Wall")
endif()

set(CMAKE_C_FLAGS_DEBUG            "${C_FLAGS} ${C_DEBUG_FLAGS}")
set(CMAKE_C_FLAGS_RELEASE          "${C_FLAGS} ${C_RELEASE_FLAGS}")
set(CMAKE_C_FLAGS_RELWITHDEBINFO   "${C_FLAGS} ${C_RELWITHDEBINFO_FLAGS}")
set(CMAKE_CXX_FLAGS_DEBUG          "${CXX_FLAGS} ${CXX_DEBUG_FLAGS}")
set(CMAKE_CXX_FLAGS_RELEASE        "${CXX_FLAGS} ${CXX_RELEASE_FLAGS}")
set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "${CXX_FLAGS} ${CXX_RELWITHDEBINFO_FLAGS}")