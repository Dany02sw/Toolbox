function(tbx_add_catch2_test name src_rel)
    toolbox_add_catch2_test(${name} test ${src_rel} toolbox)
endfunction()

function(tbx_add_plain_test name src_rel)
    toolbox_add_plain_test(${name} test ${src_rel} toolbox)
endfunction()

function(tbx_add_compile_toggles target_name)
    toolbox_add_compile_toggles(${target_name} TBX_ ${ARGN})
endfunction()

function(tbx_add_app target_name src_rel)
    toolbox_add_app(${target_name} ${src_rel} toolbox ${ARGN})
endfunction()
