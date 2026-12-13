include_guard(GLOBAL)

## Resolves MPI/OpenMP, lazily: only the first time a target actually links
## parallelism (see toolbox_link_parallelism below), never merely because this
## file got included. The NOT TARGET checks make it safe to call more than once.
macro(_toolbox_resolve_parallelism)
    if(USE_MPI AND NOT TARGET MPI::MPI_CXX)
        find_package(MPI REQUIRED COMPONENTS CXX)
        message(STATUS "MPI enabled — ${MPI_CXX_COMPILER}")
    endif()

    if(USE_OPENMP AND NOT TARGET OpenMP::OpenMP_CXX)
        find_package(OpenMP REQUIRED COMPONENTS CXX)
        message(STATUS "OpenMP enabled — version ${OpenMP_CXX_VERSION}")
    endif()
endmacro()