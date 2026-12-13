include_guard(GLOBAL)
include(detail/TargetScope)
include(detail/RequirePairs)
include(detail/AddCompileTogglesCore)

# ─── Summary printer ─────────────────────────────────────────────────────────
## Prints a STATUS block summarizing the project's build configuration.
## Extra (LABEL VALUE) pairs from the downstream project are appended as
## additional rows.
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

    if(DEFINED BUILD_TESTING)
        message(STATUS "Tests      : ${BUILD_TESTING}")
    endif()

    if(DEFINED BUILD_BENCHMARKS)
        message(STATUS "Benchmarks : ${BUILD_BENCHMARKS}")
    endif()

    message(STATUS "Binaries   : ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")

    set(extra_args ${ARGN})
    list(LENGTH extra_args n_args)
    if(n_args GREATER 0)
        _toolbox_require_pairs("toolbox_print_summary" "${n_args}" last_idx)
        foreach(i RANGE 0 ${last_idx} 2)
            list(GET extra_args ${i} label)
            math(EXPR j "${i} + 1")
            list(GET extra_args ${j} value)
            message(STATUS "${label} : ${value}")
        endforeach()
    endif()

    message(STATUS "───────────────────────────────")
endfunction()


# ─── Interface library builder ────────────────────────────────────────────────
## Declares `target_name` as an INTERFACE library exposing `include_dir`.
function(toolbox_add_interface_library target_name include_dir)
    add_library(${target_name} INTERFACE)
    target_include_directories(${target_name} INTERFACE $<BUILD_INTERFACE:${include_dir}>)
endfunction()


## Link one or more libraries into `target_name` at INTERFACE scope.
function(toolbox_link_interface target_name)
    if(ARGN)
        target_link_libraries(${target_name} INTERFACE ${ARGN})
    endif()
endfunction()


## Convenience for downstream projects: declares the project's own header-only
## library and links it against Toolbox in one call, as well as against any
## other extra library provided.
function(toolbox_add_project_library name include_dir)
    toolbox_add_interface_library(${name} ${include_dir})
    toolbox_link_interface(${name} toolbox ${ARGN})
endfunction()


# ─── Compile toggles ──────────────────────────────────────────────────────────
## Cached compile-time toggles: for each (NAME default) pair, declares a
## per-target cached BOOL option and forwards it as a 0/1 compile definition
## "<prefix><n>", so a .cpp can gate a block with #if <prefix><n>
## without touching the source to switch it on or off.
## Usage: toolbox_add_compile_toggles(<target_name> <definition_prefix> NAME1 default1 [NAME2 default2 ...])
function(toolbox_add_compile_toggles target_name definition_prefix)
    _toolbox_add_compile_toggles_core(
        "toolbox_add_compile_toggles(${target_name})"
        "${target_name}" "${definition_prefix}" "${target_name}_" PRIVATE
        ${ARGN}
    )
endfunction()


## Project-wide compile toggles: for each (NAME default) pair, declares a
## cached BOOL option named exactly <definition_prefix><NAME> (no target
## prefix, unlike toolbox_add_compile_toggles — these are meant to be a
## single, stable, documented project-wide switch forwarded from one shared
## target to every consumer) and defines it as a 0/1 compile definition.
## Scope (INTERFACE vs PUBLIC) is inferred from the target's own type.
## Usage: toolbox_add_global_compile_toggles(<target_name> <definition_prefix> NAME1 default1 [...])
function(toolbox_add_global_compile_toggles target_name definition_prefix)
    _toolbox_target_scope(${target_name} PUBLIC scope)
    _toolbox_add_compile_toggles_core(
        "toolbox_add_global_compile_toggles(${target_name})"
        "${target_name}" "${definition_prefix}" "${definition_prefix}" "${scope}"
        ${ARGN}
    )
endfunction()