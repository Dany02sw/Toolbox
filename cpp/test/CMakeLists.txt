function(toolbox_cpp_add_test name src_rel)
    toolbox_add_test(${name} cpp/test ${src_rel} toolbox)
endfunction()

function(toolbox_cpp_add_compile_toggles target_name)
    toolbox_add_compile_toggles(${target_name} TBX_ ${ARGN})
endfunction()

toolbox_cpp_add_test(bool_macros     bool_macros.cpp)
toolbox_cpp_add_compile_toggles(bool_macros TEST_VARIABLE ON)

toolbox_cpp_add_test(not_implemented exceptions/not_implemented.cpp)
toolbox_cpp_add_test(sum             linalg/sum.cpp)
toolbox_cpp_add_test(vtk_writer      io/output/vtk_writer.cpp)
toolbox_cpp_add_test(pvd_writer      io/output/pvd_writer.cpp)