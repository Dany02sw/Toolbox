# ------------------------------------------------------------------------
# Adds `folder` (relative to CMAKE_SOURCE_DIR) as a subdirectory, if its
# CMakeLists.txt exists. Not meant to be called directly.
# ------------------------------------------------------------------------
function(_toolbox_add_if_has_cmake folder)
    if(EXISTS ${CMAKE_SOURCE_DIR}/${folder}/CMakeLists.txt)
        add_subdirectory(${CMAKE_SOURCE_DIR}/${folder})
    endif()
endfunction()


# ------------------------------------------------------------------------
# Adds `folder` unconditionally if its CMakeLists.txt exists, or, when
# flag_name is given, only if the variable it names is true.
# Usage: toolbox_enable_subdirectory(apps)
#        toolbox_enable_subdirectory(benchmark BUILD_BENCHMARKS)
# ------------------------------------------------------------------------
function(toolbox_enable_subdirectory folder)
    if(ARGC GREATER 1)
        set(flag_name ${ARGV1})
        if(NOT ${${flag_name}})
            return()
        endif()
    endif()
    _toolbox_add_if_has_cmake(${folder})
endfunction()


# ------------------------------------------------------------------------
# Adds the test subdirectory, gated behind flag_name, wiring up Catch2's
# ctest integration (enable_testing + the Catch CMake module) first.
# Requires Catch2 to already be fetched behind the same flag.
# ------------------------------------------------------------------------
function(toolbox_enable_tests folder flag_name)
    if(NOT ${${flag_name}})
        return()
    endif()
    enable_testing()
    list(APPEND CMAKE_MODULE_PATH ${Catch2_SOURCE_DIR}/extras)
    set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH}" PARENT_SCOPE)
    include(Catch)
    _toolbox_add_if_has_cmake(${folder})
endfunction()