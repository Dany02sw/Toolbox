include_guard(GLOBAL)

## Adds `folder` (relative to CMAKE_SOURCE_DIR) as a subdirectory, if its
## CMakeLists.txt exists.
## Not meant to be called directly.
function(_toolbox_add_if_has_cmake folder)
    if(EXISTS ${CMAKE_SOURCE_DIR}/${folder}/CMakeLists.txt)
        add_subdirectory(${CMAKE_SOURCE_DIR}/${folder})
    endif()
endfunction()