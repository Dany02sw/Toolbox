cmake_minimum_required(VERSION 3.25)
project(Toolbox CXX)

# ─── Options ─────────────────────────────────────────────────────────────────
option(TOOLBOX_BUILD_TESTING "Build Toolbox C++ test suite" ${PROJECT_IS_TOP_LEVEL})

# ─── CMake Modules Export ─────────────────────────────────────────────────────
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

# These only define functions/macros (Parallelism also declares USE_MPI/USE_OPENMP,
# off by default) and are needed unconditionally: toolbox_add_interface_library
# (Core Library section) and, if TOOLBOX_BUILD_TESTING is ever forced on a
# fetched-as-dependency build, toolbox_enable_tests -> toolbox_add_catch2_test
# -> toolbox_target_common_flags / toolbox_link_parallelism, are all reachable
# regardless of PROJECT_IS_TOP_LEVEL.
include(Utilities)
include(CompilerFlags)
include(Parallelism)
include(SubdirectoriesUtilities)
include(ExecutablesUtilities)

if(NOT PROJECT_IS_TOP_LEVEL)
    set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH}" PARENT_SCOPE)
else()
    include(CommonSettings)
    toolbox_setup_project()
endif()

# ─── CPM bootstrap ──────────────────────────────────────────────────────────
if(NOT DEFINED CPM_SOURCE_CACHE)
    set(
        CPM_SOURCE_CACHE "${CMAKE_SOURCE_DIR}/lib" CACHE PATH
        "Directory where CPM caches fetched dependency sources"
    )
endif()

include(cmake/CPM.cmake)


# ─── Core Library ─────────────────────────────────────────────────────────────
toolbox_add_interface_library(toolbox ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(toolbox INTERFACE cxx_std_23)


# ─── Testing ───────────────────────────────────────────────────────────────────
if(TOOLBOX_BUILD_TESTING)
    include(${CMAKE_CURRENT_SOURCE_DIR}/cmake-tbx/Dependencies.cmake)
    include(${CMAKE_CURRENT_SOURCE_DIR}/cmake-tbx/TbxUtilities.cmake)
    toolbox_enable_tests(test TOOLBOX_BUILD_TESTING)
endif()