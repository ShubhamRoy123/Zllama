param(
    [string]$BuildDir = "",
    [string]$OutputDir = "",
    [string]$SetupName = "LdragoSetup.exe",
    [switch]$SkipModels,
    [switch]$AllModels
)

$ErrorActionPreference = "Stop"

$repoRoot = Split-Path -Parent $PSScriptRoot
if ([string]::IsNullOrWhiteSpace($BuildDir)) {
    $BuildDir = Join-Path $repoRoot "build\Release"
}
if ([string]::IsNullOrWhiteSpace($OutputDir)) {
    $OutputDir = Join-Path $repoRoot "dist"
}

$buildPath = Resolve-Path -LiteralPath $BuildDir
$distPath = [System.IO.Path]::GetFullPath($OutputDir)
$stagePath = Join-Path $distPath "setup-stage"
$setupPath = Join-Path $distPath $SetupName
$sedPath = Join-Path $distPath "LdragoSetup.sed"

if (Test-Path -LiteralPath $stagePath) {
    Remove-Item -LiteralPath $stagePath -Recurse -Force
}
New-Item -ItemType Directory -Force -Path $stagePath | Out-Null
New-Item -ItemType Directory -Force -Path $distPath | Out-Null

$runtimeFiles = @(
    "LdragoGUI.exe",
    "my_agent.exe",
    "ggml.dll",
    "ggml-base.dll",
    "ggml-cpu.dll",
    "llama.dll"
)

foreach ($name in $runtimeFiles) {
    $src = Join-Path $buildPath $name
    if (!(Test-Path -LiteralPath $src)) {
        throw "Missing $name in $buildPath. Build Release first: cmake --build build --config Release"
    }
    Copy-Item -LiteralPath $src -Destination (Join-Path $stagePath $name) -Force
}

$licenseText = @'
Ldrago Setup License Agreement

Please read this agreement before installing Ldrago.

1. This installer installs the Ldrago application, its local terminal agent,
   required runtime DLL files, command shortcuts, and optional local model files.

2. Ldrago is provided as-is. You are responsible for the prompts, files,
   models, API keys, and outputs you use with it.

3. Local AI models can be large and may require significant disk space,
   memory, and CPU resources. Installation can take time when bundled models
   are included.

4. The installer adds the install folder to your user PATH so you can run:

       Ldrago

   from a new terminal window. The GUI can be opened with:

       LdragoGUI

5. This setup package contains runtime files only. It does not install or
   expose the project source folder.

6. By continuing, you agree to install Ldrago for the current Windows user.

Click Yes/Agree to continue, or No/Cancel to stop installation.
'@
Set-Content -LiteralPath (Join-Path $stagePath "license.txt") -Value $licenseText -Encoding ASCII

if (!$SkipModels) {
    $modelsSrc = Join-Path $repoRoot "models"
    if (Test-Path -LiteralPath $modelsSrc) {
        if ($AllModels) {
            Get-ChildItem -LiteralPath $modelsSrc -Force -File | Where-Object { $_.Extension -ieq ".gguf" } | ForEach-Object {
                Copy-Item -LiteralPath $_.FullName -Destination (Join-Path $stagePath $_.Name) -Force
            }
        } else {
            $preferred = @("phi31.gguf", "phi3.gguf")
            $copied = $false
            foreach ($name in $preferred) {
                $src = Join-Path $modelsSrc $name
                if (Test-Path -LiteralPath $src) {
                    Copy-Item -LiteralPath $src -Destination (Join-Path $stagePath $name) -Force
                    $copied = $true
                    break
                }
            }
            if (!$copied) {
                $first = Get-ChildItem -LiteralPath $modelsSrc -Force -File |
                    Where-Object { $_.Extension -ieq ".gguf" } |
                    Select-Object -First 1
                if ($first) {
                    Copy-Item -LiteralPath $first.FullName -Destination (Join-Path $stagePath $first.Name) -Force
                }
            }
        }
    }
}

$installCmd = @'
@echo off
setlocal
title Ldrago Setup
echo.
echo Installing Ldrago...
echo.
set "INSTALL_DIR=%LOCALAPPDATA%\Programs\Ldrago"
if not exist "%INSTALL_DIR%" mkdir "%INSTALL_DIR%"
if not exist "%INSTALL_DIR%\models" mkdir "%INSTALL_DIR%\models"

echo Copying application files...
copy /Y "%~dp0LdragoGUI.exe" "%INSTALL_DIR%\LdragoGUI.exe" >nul
copy /Y "%~dp0my_agent.exe" "%INSTALL_DIR%\my_agent.exe" >nul
copy /Y "%~dp0ggml.dll" "%INSTALL_DIR%\ggml.dll" >nul
copy /Y "%~dp0ggml-base.dll" "%INSTALL_DIR%\ggml-base.dll" >nul
copy /Y "%~dp0ggml-cpu.dll" "%INSTALL_DIR%\ggml-cpu.dll" >nul
copy /Y "%~dp0llama.dll" "%INSTALL_DIR%\llama.dll" >nul

echo Copying bundled models...
for %%F in ("%~dp0*.gguf") do copy /Y "%%~fF" "%INSTALL_DIR%\models\%%~nxF" >nul

echo Creating terminal commands...
(
echo @echo off
echo pushd "%%~dp0" ^>nul
echo set "_ldrago_model="
echo if exist "%%~dp0models\phi31.gguf" set "_ldrago_model=%%~dp0models\phi31.gguf"
echo if not defined _ldrago_model if exist "%%~dp0models\phi3.gguf" set "_ldrago_model=%%~dp0models\phi3.gguf"
echo for %%%%F in ^("%%~dp0models\*.gguf"^) do ^(
echo     if not defined _ldrago_model set "_ldrago_model=%%%%~fF"
echo ^)
echo if defined _ldrago_model ^(
echo     "%%~dp0my_agent.exe" --model "%%_ldrago_model%%" %%*
echo ^) else ^(
echo     "%%~dp0my_agent.exe" %%*
echo ^)
echo popd ^>nul
) > "%INSTALL_DIR%\Ldrago.cmd"

(
echo @echo off
echo start "" "%%~dp0LdragoGUI.exe" %%*
) > "%INSTALL_DIR%\LdragoGUI.cmd"

echo Updating user PATH...
powershell -NoProfile -ExecutionPolicy Bypass -Command "$p=[Environment]::GetEnvironmentVariable('Path','User'); $d=$env:LOCALAPPDATA+'\Programs\Ldrago'; $parts=@(); if($p){$parts=$p -split ';' | ? { $_ }}; if(-not ($parts | ? { try { [IO.Path]::GetFullPath($_) -ieq [IO.Path]::GetFullPath($d) } catch { $_ -ieq $d } })){ [Environment]::SetEnvironmentVariable('Path', (($parts + $d) -join ';'), 'User') }"

echo Creating desktop shortcut...
powershell -NoProfile -ExecutionPolicy Bypass -Command "$d=$env:LOCALAPPDATA+'\Programs\Ldrago'; $desk=[Environment]::GetFolderPath('DesktopDirectory'); $s=New-Object -ComObject WScript.Shell; $l=$s.CreateShortcut((Join-Path $desk 'Ldrago.lnk')); $l.TargetPath=(Join-Path $d 'LdragoGUI.exe'); $l.WorkingDirectory=$d; $l.IconLocation=(Join-Path $d 'LdragoGUI.exe'); $l.Description='Ldrago'; $l.Save()"

echo.
echo Ldrago installed successfully.
echo Open a new terminal and run: Ldrago
echo To open the GUI, run: LdragoGUI
echo.
pause
endlocal
'@
Set-Content -LiteralPath (Join-Path $stagePath "install.cmd") -Value $installCmd -Encoding ASCII

$files = Get-ChildItem -LiteralPath $stagePath -File | Sort-Object Name
$sourceList = New-Object System.Text.StringBuilder
foreach ($file in $files) {
    [void]$sourceList.AppendLine("$($file.Name)=")
}

$sed = @"
[Version]
Class=IEXPRESS
SEDVersion=3

[Options]
PackagePurpose=InstallApp
ShowInstallProgramWindow=1
HideExtractAnimation=0
UseLongFileName=1
InsideCompressed=1
CAB_FixedSize=0
CAB_ResvCodeSigning=0
RebootMode=N
InstallPrompt=%InstallPrompt%
DisplayLicense=%DisplayLicense%
FinishMessage=%FinishMessage%
TargetName=%TargetName%
FriendlyName=%FriendlyName%
AppLaunched=%AppLaunched%
PostInstallCmd=<None>
AdminQuietInstCmd=install.cmd
UserQuietInstCmd=install.cmd
SourceFiles=SourceFiles

[SourceFiles]
SourceFiles0=%SourceFiles0%

[SourceFiles0]
$($sourceList.ToString())

[Strings]
FinishMessage=Ldrago installed successfully.
InstallPrompt=This setup will install Ldrago for the current Windows user.
DisplayLicense=license.txt
TargetName=$setupPath
FriendlyName=Ldrago Setup
AppLaunched=install.cmd
SourceFiles0=$stagePath
"@
Set-Content -LiteralPath $sedPath -Value $sed -Encoding ASCII

$iexpress = Join-Path $env:WINDIR "System32\iexpress.exe"
if (!(Test-Path -LiteralPath $iexpress)) {
    throw "iexpress.exe was not found on this Windows installation."
}

if (Test-Path -LiteralPath $setupPath) {
    Remove-Item -LiteralPath $setupPath -Force
}

& $iexpress /N /Q $sedPath

if (!(Test-Path -LiteralPath $setupPath)) {
    throw "Setup build failed: $setupPath was not created."
}

Write-Host "Created setup file: $setupPath"
Write-Host "This setup contains runtime files only. It does not include src/."
if ($SkipModels) {
    Write-Host "Models were skipped. Users can download/select models from the GUI."
} elseif ($AllModels) {
    Write-Host "All local GGUF models were bundled."
} else {
    Write-Host "Bundled one default GGUF model. Use -AllModels to bundle every model."
}
