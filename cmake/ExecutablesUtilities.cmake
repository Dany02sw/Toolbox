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


# ------------------------------------------------------------------------
# Src executable: single source file under <prefix_folder>/src/<src_rel>,
# resolved from CMAKE_SOURCE_DIR.
# ------------------------------------------------------------------------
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
# relative to the CMakeLists.txt calling this function. Excluded from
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
# Catch2 test target: links Catch2WithMain, registers via catch_discover_tests.
# Requires Catch2 to already be fetched by the consumer.
# ------------------------------------------------------------------------
function(toolbox_add_catch2_test target_name prefix_folder src_rel)
    toolbox_add_executable(${target_name} ${prefix_folder} ${src_rel} ${ARGN})
    target_link_libraries(${target_name} PRIVATE Catch2::Catch2WithMain)
    catch_discover_tests(${target_name})
endfunction()


# ------------------------------------------------------------------------
# Plain executable, for checks that need visual/manual inspection of their
# own output rather than a pass/fail assertion (e.g. a logging format
# check): no testing framework, no assertions, own main(). Not registered
# with ctest — pass/fail there wouldn't mean anything for this use case.
# ------------------------------------------------------------------------
function(toolbox_add_plain_test target_name prefix_folder src_rel)
    toolbox_add_executable(${target_name} ${prefix_folder} ${src_rel} ${ARGN})
endfunction()


# ------------------------------------------------------------------------
# Google Benchmark target: BENCHMARK(...) macros, links benchmark_main.
# Requires Google Benchmark to already be fetched by the consumer.
# ------------------------------------------------------------------------
function(toolbox_add_google_benchmark target_name prefix_folder src_rel)
    toolbox_add_executable(${target_name} ${prefix_folder} ${src_rel} ${ARGN})
    target_link_libraries(${target_name} PRIVATE benchmark::benchmark_main)
endfunction()