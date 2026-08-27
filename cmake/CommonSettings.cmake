macro(toolbox_setup_project)
    # ─── Language standard ────────────────────────────────────────────────────
    set(CMAKE_CXX_STANDARD 23)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_CXX_EXTENSIONS OFF)
    set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

    # ─── Output directories ───────────────────────────────────────────────────
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

    # ─── clangd ───────────────────────────────────────────────────────────────
    if(CMAKE_EXPORT_COMPILE_COMMANDS)
        if(NOT EXISTS "${CMAKE_BINARY_DIR}/compile_commands.json")
            file(WRITE "${CMAKE_BINARY_DIR}/compile_commands.json" "[]")
        endif()

        file(CREATE_LINK
            "${CMAKE_BINARY_DIR}/compile_commands.json"
            "${CMAKE_SOURCE_DIR}/compile_commands.json"
            SYMBOLIC
            COPY_ON_ERROR
        )
    endif()
endmacro()