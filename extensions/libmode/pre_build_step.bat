@echo off
setlocal enabledelayedexpansion
cd "%~dp0"
powershell -NoProfile -Command "Invoke-WebRequest -Uri 'https://github.com/microsoft/vswhere/releases/download/3.1.7/vswhere.exe' -OutFile '%~dp0vswhere.exe'"
for /f "usebackq tokens=*" %%i in (`vswhere -latest -products * -requires Microsoft.Component.MSBuild -find MSBuild\**\Bin\MSBuild.exe`) do (
    set "msbuild=%%i"
    goto :found
)
:found
%msbulid% libmode.sln /p:Configuration=Release
