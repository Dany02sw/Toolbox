function(tbx_add_test name src_rel)
    toolbox_add_catch2_test(${name} test ${src_rel} toolbox)
endfunction()

function(tbx_add_compile_toggles target_name)
    toolbox_add_compile_toggles(${target_name} TBX_ ${ARGN})
endfunction()