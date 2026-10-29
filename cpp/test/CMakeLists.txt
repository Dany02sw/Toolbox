function(toolbox_cpp_add_test name src_rel)
    toolbox_add_test(${name} cpp/test ${src_rel} toolbox)
endfunction()

toolbox_cpp_add_test(not_implemented exceptions/not_implemented.cpp)
toolbox_cpp_add_test(sum             linalg/sum.cpp)