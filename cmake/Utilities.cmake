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


# ------------------------------------------------------------------------
# Shared implementation behind toolbox_add_executable and toolbox_add_app:
# adds an executable from an explicit source path, wires up the optional
# local include dir, forwards extra args as link libraries, and applies
# the common flags/parallelism setup. Not meant to be called directly.
# ------------------------------------------------------------------------
function(_toolbox_add_target target_name src_path include_dir exclude_from_all)
    if(exclude_from_all)
        add_executable(${target_name} EXCLUDE_FROM_ALL ${src_path})
    else()
        add_executable(${target_name} ${src_path})
    endif()

    if(EXISTS ${include_dir})
        target_include_directories(${target_name} PRIVATE ${include_dir})
    endif()

    if(ARGN)
        target_link_libraries(${target_name} PRIVATE ${ARGN})
    endif()

    toolbox_target_common_flags(${target_name})
    toolbox_link_parallelism(${target_name})
endfunction()


# ─── Target generator ─────────────────────────────────────────────────────────
function(toolbox_add_executable target_name prefix_folder src_rel)
    _toolbox_add_target(${target_name}
        ${CMAKE_SOURCE_DIR}/${prefix_folder}/src/${src_rel}
        ${CMAKE_SOURCE_DIR}/${prefix_folder}/include
        FALSE
        ${ARGN}
    )
endfunction()


# ------------------------------------------------------------------------
# App executable: single source file under apps/<src_rel>, resolved
# relative to the CMakeLists.txt calling this function (assumes a single
# per-project CMakeLists.txt reached via add_subdirectory). Excluded from
# the default build — apps run on demand, not as part of the regular
# build/test loop.
# ------------------------------------------------------------------------
function(toolbox_add_app target_name src_rel)
    _toolbox_add_target(${target_name}
        ${CMAKE_CURRENT_SOURCE_DIR}/apps/${src_rel}
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        TRUE
        ${ARGN}
    )
endfunction()



# ------------------------------------------------------------------------
# Catch2 test target: builds + registers via catch_discover_tests.
# Requires Catch2 to already be fetched by the consumer.
# ------------------------------------------------------------------------
function(toolbox_add_test target_name prefix_folder src_rel)
    toolbox_add_executable(${target_name} ${prefix_folder} ${src_rel} ${ARGN})
    target_link_libraries(${target_name} PRIVATE Catch2::Catch2WithMain)
    catch_discover_tests(${target_name})
endfunction()


# ------------------------------------------------------------------------
# Google Benchmark target: BENCHMARK(...) macros, links benchmark_main.
# Requires Google Benchmark to already be fetched by the consumer.
# ------------------------------------------------------------------------
function(toolbox_add_google_benchmark target_name prefix_folder src_rel)
    toolbox_add_executable(${target_name} ${prefix_folder} ${src_rel} ${ARGN})
    target_link_libraries(${target_name} PRIVATE benchmark::benchmark_main)
endfunction()



# ------------------------------------------------------------------------
# Cached compile-time toggles: for each (NAME default) pair, declares a
# per-target cached BOOL option and forwards it as a 0/1 compile definition
# "<prefix><NAME>", so a .cpp can gate a block with #if <prefix><NAME>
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