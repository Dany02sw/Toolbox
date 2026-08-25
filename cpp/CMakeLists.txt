add_library(toolbox INTERFACE)
target_include_directories(toolbox INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)
target_compile_features(toolbox INTERFACE cxx_std_23)

if(TOOLBOX_ENABLE_PARALLELISM)
    toolbox_link_parallelism(toolbox)
endif()

if(TOOLBOX_BUILD_APPS)
    add_executable(toolbox_app src/main.cpp)
    target_link_libraries(toolbox_app PRIVATE toolbox)
    if(COMMAND toolbox_target_common_flags)
        toolbox_target_common_flags(toolbox_app)
    endif()
endif()