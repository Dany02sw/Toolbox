# ─── Summary printer ─────────────────────────────────────────────────────────
function(toolbox_print_summary)
    message(STATUS "──────── Build Summary ────────")
    message(STATUS "Project    : ${PROJECT_NAME}")
    message(STATUS "Build type : ${CMAKE_BUILD_TYPE}")
    message(STATUS "Compiler   : ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
    message(STATUS "C++ Std    : ${CMAKE_CXX_STANDARD}")

    if(DEFINED USE_MPI)
        message(STATUS "MPI        : ${USE_MPI}")
    endif()

    if(DEFINED USE_OPENMP)
        message(STATUS "OpenMP     : ${USE_OPENMP}")
    endif()

    message(STATUS "Binaries   : ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")
    message(STATUS "───────────────────────────────")
endfunction()


# ─── Interface library builder ────────────────────────────────────────────────
function(toolbox_add_interface_library target_name include_dir)
    add_library(${target_name} INTERFACE)
    target_include_directories(${target_name} INTERFACE $<BUILD_INTERFACE:${include_dir}>)
endfunction()


# Link one or more libraries into `target_name` at INTERFACE scope.
function(toolbox_link_interface target_name)
    if(ARGN)
        target_link_libraries(${target_name} INTERFACE ${ARGN})
    endif()
endfunction()


# Convenience for downstream projects: declares the project's own header-only
# library and links it against Toolbox in one call, as well as against any
# other extra library provided.
function(toolbox_add_project_library name include_dir)
    toolbox_add_interface_library(${name} ${include_dir})
    toolbox_link_interface(${name} toolbox ${ARGN})
endfunction()


# ------------------------------------------------------------------------
# Cached compile-time toggles: for each (NAME default) pair, declares a
# per-target cached BOOL option and forwards it as a 0/1 compile definition
# "<prefix><n>", so a .cpp can gate a block with #if <prefix><n>
# without touching the source to switch it on or off.
# Usage: toolbox_add_compile_toggles(<target_name> <definition_prefix> NAME1 default1 [NAME2 default2 ...])
# ------------------------------------------------------------------------
function(toolbox_add_compile_toggles target_name definition_prefix)
    set(toggle_args ${ARGN})
    list(LENGTH toggle_args n_args)
    if(n_args EQUAL 0)
        return()
    endif()

    math(EXPR remainder "${n_args} % 2")
    if(NOT remainder EQUAL 0)
        message(FATAL_ERROR "toolbox_add_compile_toggles(${target_name}): expected (NAME default) pairs, got an odd number of arguments")
    endif()

    math(EXPR last_idx "${n_args} - 1")
    foreach(i RANGE 0 ${last_idx} 2)
        list(GET toggle_args ${i} toggle_name)
        math(EXPR j "${i} + 1")
        list(GET toggle_args ${j} toggle_default)

        set(cache_var ${target_name}_${toggle_name})
        option(${cache_var} "Toggle ${toggle_name} for ${target_name}" ${toggle_default})

        target_compile_definitions(${target_name} PRIVATE
            ${definition_prefix}${toggle_name}=$<BOOL:${${cache_var}}>
        )
    endforeach()
endfunction()