include_guard(GLOBAL)

## Resolves the link/compile-definitions scope to use for `target_name`:
## INTERFACE for an INTERFACE_LIBRARY target, `default_scope` (PRIVATE or
## PUBLIC, chosen by the caller) otherwise. Writes the result into
## `out_var` in the caller's scope.
## Not meant to be called directly.
function(_toolbox_target_scope target_name default_scope out_var)
    get_target_property(target_type ${target_name} TYPE)
    if(target_type STREQUAL "INTERFACE_LIBRARY")
        set(${out_var} INTERFACE PARENT_SCOPE)
    else()
        set(${out_var} ${default_scope} PARENT_SCOPE)
    endif()
endfunction()