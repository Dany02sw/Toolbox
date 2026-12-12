include_guard(GLOBAL)

## Shared implementation behind toolbox_add_executable and toolbox_add_app:
## adds an executable from an explicit source path, wires up the optional
## local include dir, forwards extra args as link libraries, and applies
## the common flags/parallelism setup.
## Not meant to be called directly.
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