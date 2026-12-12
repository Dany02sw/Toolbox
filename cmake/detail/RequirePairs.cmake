include_guard(GLOBAL)

## Validates that an ARGN of length `n_args` can be read as (KEY VALUE)
## pairs, aborting the caller with `context_label` in the message if not.
## Writes the last valid foreach index into `last_idx_out_var`, for a
## `foreach(i RANGE 0 ${last_idx} 2)` loop in the caller.
## Not meant to be called directly.
function(_toolbox_require_pairs context_label n_args last_idx_out_var)
    math(EXPR remainder "${n_args} % 2")
    if(NOT remainder EQUAL 0)
        message(FATAL_ERROR "${context_label}: expected (KEY VALUE) pairs, got an odd number of arguments")
    endif()
    math(EXPR last_idx "${n_args} - 1")
    set(${last_idx_out_var} ${last_idx} PARENT_SCOPE)
endfunction()