include(detail/TargetScope)

# ─── Options ─────────────────────────────────────────────────────────────────
option(USE_MPI    "Enable distributed parallelism via OpenMPI"  OFF)
option(USE_OPENMP "Enable shared-memory parallelism via OpenMP" OFF)

# ─── Dependencies ─────────────────────────────────────────────────────────────
if(USE_MPI)
    find_package(MPI REQUIRED COMPONENTS CXX)
    message(STATUS "MPI enabled — ${MPI_CXX_COMPILER}")
endif()

if(USE_OPENMP)
    find_package(OpenMP REQUIRED COMPONENTS CXX)
    message(STATUS "OpenMP enabled — version ${OpenMP_CXX_VERSION}")
endif()

# ─── Link function ────────────────────────────────────────────────────────────
## Link MPI/OpenMP into `target` and define the matching USE_* macros.
function(toolbox_link_parallelism target)
    _toolbox_target_scope(${target} PRIVATE scope)

    if(USE_MPI)
        target_link_libraries(${target} ${scope} MPI::MPI_CXX)
        target_compile_definitions(${target} ${scope} USE_MPI)
    endif()

    if(USE_OPENMP)
        target_link_libraries(${target} ${scope} OpenMP::OpenMP_CXX)
        target_compile_definitions(${target} ${scope} USE_OPENMP)
    endif()
endfunction()