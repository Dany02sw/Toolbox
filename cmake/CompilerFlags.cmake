include_guard(GLOBAL)

include(detail/TargetScope)

## Apply the shared warning/optimization flags to `target`.
function(toolbox_target_common_flags target)
    _toolbox_target_scope(${target} PRIVATE scope)

    target_compile_options(${target} ${scope} -Wall -Wextra)

    if(CMAKE_BUILD_TYPE STREQUAL "Release")
        target_compile_options(${target} ${scope} -O3 -march=native -ffast-math)
    elseif(CMAKE_BUILD_TYPE STREQUAL "ReleaseSoft")
        target_compile_options(${target} ${scope} -O3 -march=native -ffast-math -fno-finite-math-only)
    elseif(CMAKE_BUILD_TYPE STREQUAL "Debug")
        target_compile_options(${target} ${scope} -g -O0)
    endif()
endfunction()