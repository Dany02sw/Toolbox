cmake_minimum_required(VERSION 3.25)
project(Toolbox CXX)

# ─── Options ─────────────────────────────────────────────────────────────────
option(TOOLBOX_IS_TOP_LEVEL "Build Toolbox C++ test suite" ${PROJECT_IS_TOP_LEVEL})

# ─── CMake Modules Export ─────────────────────────────────────────────────────
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

# Pure function/macro definitions, no global side effects: needed unconditionally,
# since toolbox_add_interface_library (Core Library section) is called regardless
# of PROJECT_IS_TOP_LEVEL, and so would toolbox_add_catch2_test (via ExecutablesUtilities)
# if TOOLBOX_IS_TOP_LEVEL were ever forced on a fetched-as-dependency build.
# Parallelism is deliberately NOT included here: it has real side effects
# (option()/find_package()). It belongs to whoever's scope actually lacks it,
# which for this repo is only Toolbox's own test block below — any other
# project calling toolbox_enable_tests for its own tests is expected to
# already have Parallelism included for its own non-test targets.
include(Utilities)
include(CompilerFlags)
include(SubdirectoriesUtilities)
include(ExecutablesUtilities)

if(NOT PROJECT_IS_TOP_LEVEL)
    set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH}" PARENT_SCOPE)
else()
    include(CommonSettings)
    toolbox_setup_project()
endif()

# ─── CPM bootstrap ──────────────────────────────────────────────────────────
include(cmake/bootstrap/CpmSourceCache.cmake)
include(cmake/CPM.cmake)


# ─── Core Library ─────────────────────────────────────────────────────────────
toolbox_add_interface_library(toolbox ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(toolbox INTERFACE cxx_std_23)


# ─── Testing ───────────────────────────────────────────────────────────────────
if(TOOLBOX_IS_TOP_LEVEL)
    include(Parallelism) # only test targets (via ExecutablesUtilities) need toolbox_link_parallelism here
    include(${CMAKE_CURRENT_SOURCE_DIR}/cmake-tbx/Dependencies.cmake)
    include(${CMAKE_CURRENT_SOURCE_DIR}/cmake-tbx/TbxUtilities.cmake)
    toolbox_enable_subdirectory(dev)
    toolbox_enable_tests(test BUILD_TESTING)
endif()