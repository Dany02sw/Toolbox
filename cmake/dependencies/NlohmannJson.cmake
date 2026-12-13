include_guard(GLOBAL)

macro(toolbox_fetch_nlohmann_json)
    CPMAddPackage(
        NAME nlohmann_json
        GITHUB_REPOSITORY nlohmann/json
        GIT_TAG v3.12.0
        OPTIONS "JSON_BuildTests OFF"
    )
endmacro()