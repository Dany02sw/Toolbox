# --- Catch2 (testing framework) ------------------------------------------------
if(TOOLBOX_CPP_BUILD_TESTING)
    CPMAddPackage(
        NAME Catch2
        GITHUB_REPOSITORY catchorg/Catch2
        GIT_TAG v3.7.1
    )
endif()