# ─── Core Library ─────────────────────────────────────────────────────────────
add_library(toolbox INTERFACE)

target_include_directories(toolbox INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_compile_features(toolbox INTERFACE cxx_std_23)

if(TOOLBOX_ENABLE_PARALLELISM)
    toolbox_link_parallelism(toolbox)
endif()

# ─── Testing ───────────────────────────────────────────────────────────────────
if(TOOLBOX_CPP_BUILD_TESTING)
    enable_testing()
    list(APPEND CMAKE_MODULE_PATH ${Catch2_SOURCE_DIR}/extras)
    include(Catch)
    add_subdirectory(test)
endif()