## Apply the shared warning/optimization flags to `target`.
function(toolbox_target_common_flags target)
    target_compile_options(${target} PRIVATE -Wall -Wextra)
    if(CMAKE_BUILD_TYPE STREQUAL "Release")
        target_compile_options(${target} PRIVATE -O3 -march=native -ffast-math)
    endif()
endfunction()