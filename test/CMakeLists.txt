tbx_add_plain_test(bool_macros     bool_macros.cpp)
tbx_add_compile_toggles(bool_macros TEST_VARIABLE ON)

tbx_add_catch2_test(not_implemented exceptions/not_implemented.cpp)
tbx_add_catch2_test(sum             linalg/sum.cpp)

tbx_add_plain_test(vtk_writer io/output/vtk_writer.cpp)
tbx_add_plain_test(pvd_writer io/output/pvd_writer.cpp)
tbx_add_plain_test(profiler   perf/profiler.cpp)