cmake_minimum_required(VERSION 3.25)
project(Toolbox CXX)

# ─── Options ─────────────────────────────────────────────────────────────────
option(TOOLBOX_BUILD_APPS         "Build demo applications"      ${PROJECT_IS_TOP_LEVEL})
option(TOOLBOX_BUILD_CPP          "Build C++ toolbox library"    ON)
option(TOOLBOX_ENABLE_PARALLELISM "Enable MPI/OpenMP support"    OFF)
option(TOOLBOX_CPP_BUILD_TESTING  "Build Toolbox C++ test suite" ${PROJECT_IS_TOP_LEVEL})

# ─── CMake Modules Export ─────────────────────────────────────────────────────
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

if(NOT PROJECT_IS_TOP_LEVEL)
    set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH}" PARENT_SCOPE)
else()
    include(CommonSettings)
    include(CompilerFlags)
    include(Utilities)
    include(Parallelism)
    toolbox_setup_project()
endif()

# ─── Dependencies ──────────────────────────────────────────────────────────────
if(NOT DEFINED CPM_SOURCE_CACHE)
    set(
        CPM_SOURCE_CACHE "${CMAKE_SOURCE_DIR}/lib" CACHE PATH
        "Directory where CPM caches fetched dependency sources"
    )
endif()

include(cmake/CPM.cmake)
include(cmake/Dependencies.cmake)


# ─── Test ─────────────────────────────────────────────────────────────────────
if(TOOLBOX_CPP_BUILD_TESTING)
    enable_testing()
endif()


# ─── Subdirectories ───────────────────────────────────────────────────────────
if(TOOLBOX_BUILD_CPP)
    add_subdirectory(cpp)
endif()