param(
    [string]$BuildDir = "",
    [string]$InstallDir = "$env:LOCALAPPDATA\Programs\Ldrago",
    [switch]$SkipModels
)

$ErrorActionPreference = "Stop"

$repoRoot = Split-Path -Parent $PSScriptRoot
if ([string]::IsNullOrWhiteSpace($BuildDir)) {
    $BuildDir = Join-Path $repoRoot "build\Release"
}

$buildPath = Resolve-Path -LiteralPath $BuildDir
$installPath = [System.IO.Path]::GetFullPath($InstallDir)
New-Item -ItemType Directory -Force -Path $installPath | Out-Null

$required = @(
    "LdragoGUI.exe",
    "my_agent.exe",
    "ggml.dll",
    "ggml-base.dll",
    "ggml-cpu.dll",
    "llama.dll"
)

foreach ($name in $required) {
    $src = Join-Path $buildPath $name
    if (!(Test-Path -LiteralPath $src)) {
        throw "Missing $name in $buildPath. Build Release first: cmake --build build --config Release"
    }
    Copy-Item -LiteralPath $src -Destination (Join-Path $installPath $name) -Force
}

$oldGuiName = Join-Path $installPath "Ldrago.exe"
if (Test-Path -LiteralPath $oldGuiName) {
    Remove-Item -LiteralPath $oldGuiName -Force
}

if (!$SkipModels) {
    $modelsSrc = Join-Path $repoRoot "models"
    $modelsDst = Join-Path $installPath "models"
    if (Test-Path -LiteralPath $modelsSrc) {
        New-Item -ItemType Directory -Force -Path $modelsDst | Out-Null
        Get-ChildItem -LiteralPath $modelsSrc -Force | ForEach-Object {
            Copy-Item -LiteralPath $_.FullName -Destination $modelsDst -Recurse -Force
        }
    }
}

$cmdPath = Join-Path $installPath "Ldrago.cmd"
@"
@echo off
pushd "%~dp0" >nul
set "_ldrago_model="
if exist "%~dp0models\phi31.gguf" set "_ldrago_model=%~dp0models\phi31.gguf"
if not defined _ldrago_model if exist "%~dp0models\phi3.gguf" set "_ldrago_model=%~dp0models\phi3.gguf"
for %%F in ("%~dp0models\*.gguf") do (
    if not defined _ldrago_model set "_ldrago_model=%%~fF"
)
if defined _ldrago_model (
    "%~dp0my_agent.exe" --model "%_ldrago_model%" %*
) else (
    echo [Error] No .gguf model found in "%~dp0models".
    echo Copy a .gguf model there, or reinstall without -SkipModels.
    echo You can also run: my_agent.exe --model "D:\path\to\model.gguf"
)
popd >nul
"@ | Set-Content -LiteralPath $cmdPath -Encoding ASCII

$guiCmdPath = Join-Path $installPath "LdragoGUI.cmd"
@"
@echo off
start "" "%~dp0LdragoGUI.exe" %*
"@ | Set-Content -LiteralPath $guiCmdPath -Encoding ASCII

$desktop = [Environment]::GetFolderPath("DesktopDirectory")
if (![string]::IsNullOrWhiteSpace($desktop)) {
    $shortcutPath = Join-Path $desktop "Ldrago.lnk"
    $shell = New-Object -ComObject WScript.Shell
    $shortcut = $shell.CreateShortcut($shortcutPath)
    $shortcut.TargetPath = Join-Path $installPath "LdragoGUI.exe"
    $shortcut.WorkingDirectory = $installPath
    $shortcut.IconLocation = Join-Path $installPath "LdragoGUI.exe"
    $shortcut.Description = "Ldrago"
    $shortcut.Save()
}

$userPath = [Environment]::GetEnvironmentVariable("Path", "User")
$parts = @()
if (![string]::IsNullOrWhiteSpace($userPath)) {
    $parts = $userPath -split ";" | Where-Object { ![string]::IsNullOrWhiteSpace($_) }
}

$alreadyInPath = $false
foreach ($part in $parts) {
    if ([string]::Equals(
        [System.IO.Path]::GetFullPath($part.Trim()),
        $installPath,
        [System.StringComparison]::OrdinalIgnoreCase)) {
        $alreadyInPath = $true
        break
    }
}

if (!$alreadyInPath) {
    $newPath = if ([string]::IsNullOrWhiteSpace($userPath)) { $installPath } else { "$userPath;$installPath" }
    [Environment]::SetEnvironmentVariable("Path", $newPath, "User")
}

$env:Path = "$env:Path;$installPath"

Write-Host "Installed Ldrago to: $installPath"
Write-Host "Terminal command installed: Ldrago"
Write-Host "GUI command installed: LdragoGUI"
Write-Host "Desktop shortcut installed: Ldrago"
Write-Host "Open a new terminal and run: Ldrago"
if ($SkipModels) {
    Write-Host "Models were not copied. Use the GUI Local Model Settings to select or download a model."
}
