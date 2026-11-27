cmake_minimum_required(VERSION 3.25)
project(Toolbox CXX)

# ─── Options ─────────────────────────────────────────────────────────────────
option(TOOLBOX_ENABLE_PARALLELISM "Enable MPI/OpenMP support"    OFF)
option(TOOLBOX_BUILD_TESTING      "Build Toolbox C++ test suite" ${PROJECT_IS_TOP_LEVEL})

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


# ─── Core Library ─────────────────────────────────────────────────────────────
add_library(toolbox INTERFACE)

target_include_directories(toolbox INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_compile_features(toolbox INTERFACE cxx_std_23)

if(TOOLBOX_ENABLE_PARALLELISM)
    toolbox_link_parallelism(toolbox)
endif()


# ─── Testing ───────────────────────────────────────────────────────────────────
if(TOOLBOX_BUILD_TESTING)
    enable_testing()
    if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/test/CMakeLists.txt)
        include(${CMAKE_CURRENT_SOURCE_DIR}/cmake-tbx/TbxUtilities.cmake)
        list(APPEND CMAKE_MODULE_PATH ${Catch2_SOURCE_DIR}/extras)
        include(Catch)
        add_subdirectory(test)
    endif()
endif()
