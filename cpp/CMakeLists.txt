# ─── Core Library ─────────────────────────────────────────────────────────────
add_library(toolbox INTERFACE)

target_include_directories(toolbox INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_compile_features(toolbox INTERFACE cxx_std_23)

if(TOOLBOX_ENABLE_PARALLELISM)
    toolbox_link_parallelism(toolbox)
endif()

# ─── Demo Application ──────────────────────────────────────────────────────────
if(TOOLBOX_BUILD_APPS)
    toolbox_add_executable(toolbox_app cpp main.cpp toolbox)
endif()