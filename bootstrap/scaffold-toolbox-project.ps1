param(
    [Parameter(Mandatory = $true)][string]$ProjectName,
    [switch]$WithToolbox = $true,
    [string]$ToolboxTag,
    [string]$LibName,
    [string]$ToolboxRepo = "https://github.com/Dany02sw/Toolbox.git"
)

if ($WithToolbox -and -not $ToolboxTag) {
    throw "-ToolboxTag is required when -WithToolbox is set."
}
if ($WithToolbox -and -not $LibName) {
    $LibName = "$($ProjectName.ToLower())_core"
}

if (!(Test-Path "cmake/CPM.cmake")) {
    if (!(Test-Path "cmake")) {
        New-Item -ItemType Directory -Force -Path "cmake" | Out-Null
    }
    Invoke-WebRequest -Uri "https://github.com/cpm-cmake/CPM.cmake/releases/latest/download/get_cpm.cmake" -OutFile "cmake/CPM.cmake"
}

if (Test-Path "CMakeLists.txt") {
    Write-Host "CMakeLists.txt already exists, leaving it untouched."
    return
}

$tmp = Join-Path $env:TEMP ([System.Guid]::NewGuid())
New-Item -ItemType Directory -Path $tmp | Out-Null
try {
    $cloneRef = if ($WithToolbox) { $ToolboxTag } else { "main" }
    git clone --quiet --depth 1 --branch $cloneRef $ToolboxRepo $tmp
    if ($LASTEXITCODE -ne 0) {
        throw "git clone failed (exit $LASTEXITCODE) - check that '$cloneRef' exists and $ToolboxRepo is reachable"
    }

    New-Item -ItemType Directory -Force -Path "cmake/bootstrap" | Out-Null
    Copy-Item (Join-Path $tmp "cmake/bootstrap/CpmSourceCache.cmake") "cmake/bootstrap/CpmSourceCache.cmake" -Force

    if ($WithToolbox) {
        $fetchToolbox = Get-Content (Join-Path $tmp "bootstrap/templates/FetchToolbox.template.cmake") -Raw
        $fetchToolbox = $fetchToolbox.Replace("__TOOLBOX_TAG__", $ToolboxTag)
        Set-Content -Path "cmake/bootstrap/FetchToolbox.cmake" -Value $fetchToolbox -NoNewline
    }

    $templateName = if ($WithToolbox) { "CMakeLists.toolbox.template.txt" } else { "CMakeLists.minimal.template.txt" }
    $cmakeLists = Get-Content (Join-Path $tmp "bootstrap/templates/$templateName") -Raw
    $cmakeLists = $cmakeLists.Replace("__PROJECT_NAME__", $ProjectName)
    if ($WithToolbox) {
        $cmakeLists = $cmakeLists.Replace("__LIB_NAME__", $LibName)
    }
    Set-Content -Path "CMakeLists.txt" -Value $cmakeLists -NoNewline

    if ($WithToolbox) {
        Copy-Item (Join-Path $tmp "bootstrap/templates/CMakePresets.template.json") "CMakePresets.json" -Force
    }

    Write-Host "Scaffolded '$ProjectName' (Toolbox: $(if ($WithToolbox) { "yes, @$ToolboxTag" } else { 'no' }))."
}
finally {
    Remove-Item -Recurse -Force $tmp -ErrorAction SilentlyContinue
}