CPMAddPackage(
    NAME Toolbox
    GIT_REPOSITORY https://github.com/Dany02sw/Toolbox.git
    GIT_TAG __TOOLBOX_TAG__
)
list(APPEND CMAKE_MODULE_PATH "${Toolbox_SOURCE_DIR}/cmake")