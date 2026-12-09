# Must run before cmake/CPM.cmake, hence before Toolbox (or any CPM
# dependency) is available to provide it.
if(NOT DEFINED CPM_SOURCE_CACHE)
    set(CPM_SOURCE_CACHE "${CMAKE_SOURCE_DIR}/lib" CACHE PATH
        "Directory where CPM caches fetched dependency sources")
endif()