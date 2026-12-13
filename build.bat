@echo off
setlocal

:: Load MSVC x64 environment automatically if not already in x64 Native Tools Command Prompt
where cl >nul 2>nul
if %errorlevel% neq 0 (
    for /f "usebackq tokens=*" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do (
        set "VS_PATH=%%i"
    )
    if defined VS_PATH (
        call "%VS_PATH%\VC\Auxiliary\Build\vcvars64.bat" >nul
    ) else (
        echo Error: Visual Studio C++ Build Tools not found.
        exit /b 1
    )
)

cl /nologo /std:c++20 /O2 /EHsc /MT main.cpp helpers.cpp /Fe:wallpaper.exe user32.lib shell32.lib ole32.lib

if %errorlevel% equ 0 (
    del /q main.obj helpers.obj 2>nul
    echo Build succeeded: wallpaper.exe
) else (
    echo Build failed.
    exit /b %errorlevel%
)