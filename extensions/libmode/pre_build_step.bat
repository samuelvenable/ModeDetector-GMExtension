@echo off
setlocal enabledelayedexpansion
cd "%~dp0"
set "VSWHERE=%~dp0vswhere.exe"
for /f "tokens=1 delims=;" %%i in ('
    "%VSWHERE%" -nologo -latest -requires Microsoft.Component.MSBuild -find MSBuild\**\Bin\MSBuild.exe
') do (
    set "MSBUILDPATH=%%i"
)
if not defined MSBUILDPATH (
    echo Error: MSBuild not found.
    exit /b 1
)
echo Found MSBuild at: "%MSBUILDPATH%"
"%MSBUILDPATH%" libmode.slnx /p:Configuration=Release

