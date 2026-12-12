param(
    [string]$EngineRoot = "D:\Program Files\Epic Games\UE_5.7",
    [string]$ProjectPath = ""
)

$ErrorActionPreference = "Stop"

if ([string]::IsNullOrWhiteSpace($ProjectPath)) {
    $ProjectPath = (Resolve-Path (Join-Path $PSScriptRoot "..\SpaceSimCore.uproject")).Path
}

$EditorCmd = Join-Path $EngineRoot "Engine\Binaries\Win64\UnrealEditor-Cmd.exe"
$PythonScript = Join-Path $PSScriptRoot "CreateWorldPartitionMap.py"

if (-not (Test-Path $EditorCmd)) {
    throw "UnrealEditor-Cmd.exe not found at: $EditorCmd"
}

if (-not (Test-Path $PythonScript)) {
    throw "Python script not found at: $PythonScript"
}

if (-not (Test-Path $ProjectPath)) {
    throw "Project not found at: $ProjectPath"
}

Write-Host "Creating World Partition map..."
Write-Host "Project: $ProjectPath"
Write-Host "Engine:  $EngineRoot"
Write-Host ""
Write-Host "Make sure the Unreal Editor is closed before continuing."
Write-Host ""

& $EditorCmd `
    $ProjectPath `
    -run=pythonscript `
    -script="$PythonScript" `
    -EnablePlugins=PythonScriptPlugin `
    -unattended `
    -nop4 `
    -nosplash `
    -nullrhi `
    -NoLogTimes `
    -stdout `
    -FullStdOutLogOutput

$exitCode = $LASTEXITCODE
Write-Host ""
Write-Host "UnrealEditor-Cmd exit code: $exitCode"
exit $exitCode
