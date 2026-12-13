include_guard(GLOBAL)

macro(toolbox_fetch_catch2)
    CPMAddPackage(
        NAME Catch2
        GITHUB_REPOSITORY catchorg/Catch2
        GIT_TAG v3.7.1
    )
endmacro()