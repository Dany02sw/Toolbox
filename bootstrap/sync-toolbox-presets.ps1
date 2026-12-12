param(
    [string]$Tag = "latest",
    [string]$ToolboxRepo = "https://github.com/Dany02sw/Toolbox.git",
    [string]$SourcePath  = "cmake/presets/shared.json",
    [string]$DestPath    = "cmake/presets/toolbox-shared.json"
)

if ($Tag -eq "latest") {
    $refs = git ls-remote --tags --refs $ToolboxRepo
    if ($LASTEXITCODE -ne 0 -or -not $refs) {
        throw "Could not list tags from $ToolboxRepo"
    }

    $Tag = $refs |
        ForEach-Object { ($_ -split "refs/tags/")[1] } |
        Where-Object { $_ -match '^v?\d+\.\d+\.\d+$' } |
        Sort-Object { [version]($_ -replace '^v', '') } |
        Select-Object -Last 1

    if (-not $Tag) {
        throw "No semver-like tags found on $ToolboxRepo"
    }

    Write-Host "Resolved 'latest' to tag $Tag"
}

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