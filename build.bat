@echo off
setlocal

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
set "VS_PATH="

where cl >nul 2>nul
if %errorlevel% neq 0 goto :find_vs
goto :compile

:find_vs
if not exist "%VSWHERE%" (
    echo Error: vswhere.exe not found at "%VSWHERE%".
    exit /b 1
)

for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do (
    set "VS_PATH=%%i"
)

if not defined VS_PATH (
    echo Error: Visual Studio C++ x64 Build Tools not found.
    exit /b 1
)

call "%VS_PATH%\VC\Auxiliary\Build\vcvars64.bat" >nul

:compile
cl /nologo /std:c++20 /O2 /EHsc /MT main.cpp helpers.cpp /Fe:wallpaper.exe user32.lib shell32.lib ole32.lib

if %errorlevel% equ 0 (
    del /q main.obj helpers.obj 2>nul
    echo Build succeeded: wallpaper.exe
) else (
    echo Build failed.
    exit /b %errorlevel%
)