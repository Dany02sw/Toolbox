include_guard(GLOBAL)

macro(toolbox_fetch_eigen)
    CPMAddPackage(
        NAME eigen
        GITLAB_REPOSITORY libeigen/eigen
        GIT_TAG 3.4.0
        DOWNLOAD_ONLY YES
    )
    if(NOT TARGET toolbox_eigen)
        add_library(toolbox_eigen INTERFACE)
        target_include_directories(toolbox_eigen SYSTEM INTERFACE ${eigen_SOURCE_DIR})
    endif()
endmacro()