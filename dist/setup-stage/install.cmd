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

echo.
echo Ldrago installed successfully.
echo Open a new terminal and run: Ldrago
echo To open the GUI, run: LdragoGUI
echo.
pause
endlocal
