include_guard(GLOBAL)

macro(toolbox_setup_project)
    set(CMAKE_CXX_STANDARD 23)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_CXX_EXTENSIONS OFF)
    set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

    if(CMAKE_EXPORT_COMPILE_COMMANDS)
        set(_cc_src "${CMAKE_BINARY_DIR}/compile_commands.json")
        set(_cc_dst "${CMAKE_SOURCE_DIR}/compile_commands.json")

        file(REMOVE "${_cc_dst}")
        file(CREATE_LINK "${_cc_src}" "${_cc_dst}" SYMBOLIC RESULT _cc_link_result)

        if(NOT _cc_link_result EQUAL 0)
            message(STATUS "compile_commands.json symlink not available (${_cc_link_result}); falling back to build-time copy")
            add_custom_target(sync_compile_commands ALL
                COMMAND ${CMAKE_COMMAND} -E copy_if_different "${_cc_src}" "${_cc_dst}"
                COMMENT "Syncing compile_commands.json to source root"
            )
        endif()

        unset(_cc_link_result)
        unset(_cc_src)
        unset(_cc_dst)
    endif()
endmacro()