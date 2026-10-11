param(
    [Parameter(Mandatory = $true)][string]$Tag,
    [string]$ToolboxRepo = "https://github.com/Dany02sw/Toolbox.git",
    [string]$SourcePath  = "cmake/presets/shared.json",
    [string]$DestPath    = "cmake/presets/toolbox-shared.json"
)

$tmp = Join-Path $env:TEMP ([System.Guid]::NewGuid())
New-Item -ItemType Directory -Path $tmp | Out-Null
try {
    git clone --quiet --depth 1 --branch $Tag $ToolboxRepo $tmp
    if ($LASTEXITCODE -ne 0) {
        throw "git clone failed (exit $LASTEXITCODE) - check that tag '$Tag' exists and $ToolboxRepo is reachable"
    }

    New-Item -ItemType Directory -Force -Path (Split-Path $DestPath) | Out-Null
    Copy-Item (Join-Path $tmp $SourcePath) $DestPath -Force
    Write-Host "Synced $DestPath from Toolbox@$Tag"
}
finally {
    Remove-Item -Recurse -Force $tmp -ErrorAction SilentlyContinue
}