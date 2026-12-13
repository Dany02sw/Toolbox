include_guard(GLOBAL)

include(detail/RequirePairs)

## Shared implementation behind toolbox_add_compile_toggles and
## toolbox_add_global_compile_toggles: for each (NAME default) pair in ARGN,
## declares a cached BOOL option named `cache_var_prefix`NAME and forwards
## it as a 0/1 compile definition "`definition_prefix`NAME" on `target_name`,
## at the given `scope`. The two public functions differ only in the cache
## variable prefix and the scope, which they compute and pass in.
## Not meant to be called directly.
function(_toolbox_add_compile_toggles_core context_label target_name definition_prefix cache_var_prefix scope)
    set(toggle_args ${ARGN})
    list(LENGTH toggle_args n_args)
    if(n_args EQUAL 0)
        return()
    endif()
    _toolbox_require_pairs("${context_label}" "${n_args}" last_idx)

    foreach(i RANGE 0 ${last_idx} 2)
        list(GET toggle_args ${i} toggle_name)
        math(EXPR j "${i} + 1")
        list(GET toggle_args ${j} toggle_default)

        set(cache_var ${cache_var_prefix}${toggle_name})
        option(${cache_var} "Toggle ${toggle_name} for ${target_name}" ${toggle_default})

        target_compile_definitions(${target_name} ${scope}
            ${definition_prefix}${toggle_name}=$<BOOL:${${cache_var}}>
        )
    endforeach()
endfunction()