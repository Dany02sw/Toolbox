cmake_minimum_required(VERSION 3.25)
project(Toolbox CXX)

# --- Options ---
option(TOOLBOX_BUILD_APPS         "Build demo applications"   ${PROJECT_IS_TOP_LEVEL}) # Identifies if you are building from the root of the toolbox project
option(TOOLBOX_ENABLE_PARALLELISM "Enable MPI/OpenMP support" OFF)                     # Needed to enable parallelism inside toolbox project

if(PROJECT_IS_TOP_LEVEL)
    include(cmake/CommonSettings.cmake)
    include(cmake/CompilerFlags.cmake)
endif()

if(TOOLBOX_ENABLE_PARALLELISM)
    include(cmake/Parallelism.cmake)
endif()

# --- cpp subdirectory ---
add_subdirectory(cpp)