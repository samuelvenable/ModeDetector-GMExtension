@echo off
setlocal enabledelayedexpansion
cd "%~dp0"
for /f "usebackq tokens=*" %%i in (`vswhere -latest -products * -requires Microsoft.Component.MSBuild -find MSBuild\**\Bin\MSBuild.exe`) do (
    set "msbuild=%%i"
    goto :found
)
:found
%msbulid% libmode.sln /p:Configuration=Release
