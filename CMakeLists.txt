cmake_minimum_required(VERSION 3.25)
project(Toolbox CXX)

# ─── Options ─────────────────────────────────────────────────────────────────
option(TOOLBOX_BUILD_APPS         "Build demo applications"   ${PROJECT_IS_TOP_LEVEL})
option(TOOLBOX_BUILD_CPP          "Build C++ toolbox library" ON)
option(TOOLBOX_ENABLE_PARALLELISM "Enable MPI/OpenMP support" OFF)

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

# ─── Subdirectories ───────────────────────────────────────────────────────────
if(TOOLBOX_BUILD_CPP)
    add_subdirectory(cpp)
endif()
