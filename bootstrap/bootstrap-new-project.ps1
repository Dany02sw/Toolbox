param(
    [Parameter(Mandatory = $true)][string]$ProjectName,
    [switch]$WithToolbox = $true,
    [string]$ToolboxTag,
    [string]$LibName
)

$here = $PSScriptRoot

& "$here/setup-cpm-cmake.ps1"

$scaffoldArgs = @{ ProjectName = $ProjectName; WithToolbox = $WithToolbox }
if ($WithToolbox) {
    $scaffoldArgs.ToolboxTag = $ToolboxTag
    if ($LibName) { $scaffoldArgs.LibName = $LibName }
}
& "$here/scaffold-toolbox-project.ps1" @scaffoldArgs

if ($WithToolbox) {
    & "$here/sync-toolbox-presets.ps1" -Tag $ToolboxTag
}