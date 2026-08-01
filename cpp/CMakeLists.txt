add_library(toolbox INTERFACE)
target_include_directories(toolbox INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)
target_compile_features(toolbox INTERFACE cxx_std_20)