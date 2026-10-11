if (!(Test-Path "cmake/CPM.cmake")) {
    if (!(Test-Path "cmake")) {
        New-Item -ItemType Directory -Force -Path "cmake" | OutNull
    }
    Invoke-WebRequest -Uri "https://github.com/cpm-cmake/CPM.cmake/releases/latest/download/get_cpm.cmake" -OutFile "cmake/CPM.cmake"
}