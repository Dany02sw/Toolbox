# ─── Target generator ─────────────────────────────────────────────────────────
function(toolbox_add_executable target_name prefix_folder src_rel)
    add_executable(${target_name} ${CMAKE_SOURCE_DIR}/${prefix_folder}/src/${src_rel})

    set(local_include ${CMAKE_SOURCE_DIR}/${prefix_folder}/include)
    if(EXISTS ${local_include})
        target_include_directories(${target_name} PRIVATE ${local_include})
    endif()

    if(ARGC GREATER 3)
        target_link_libraries(${target_name} PRIVATE ${ARGN})
    endif()

    toolbox_target_common_flags(${target_name})
    toolbox_link_parallelism(${target_name})
endfunction()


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