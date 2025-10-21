@echo off
chcp 65001
title Installing C++ Build Tools

echo ========================================
echo    Installing C++ Components for Visual Studio
echo ========================================

echo Starting Visual Studio Installer...

:: Запуск установщика Visual Studio
if exist "C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\IDE\vs_installer.exe" (
    echo Starting Visual Studio Installer...
    "C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\IDE\vs_installer.exe"
) else if exist "C:\Program Files (x86)\Microsoft Visual Studio\Installer\vs_installer.exe" (
    echo Starting Visual Studio Installer...
    "C:\Program Files (x86)\Microsoft Visual Studio\Installer\vs_installer.exe"
) else (
    echo Visual Studio Installer not found!
    echo Downloading Visual Studio Installer...
    powershell -Command "Invoke-WebRequest -Uri 'https://aka.ms/vs/17/release/vs_community.exe' -OutFile 'vs_community.exe'"
    echo Running installer...
    start vs_community.exe
)

echo.
echo ========================================
echo    IMPORTANT INSTRUCTIONS
echo ========================================
echo.
echo In Visual Studio Installer:
echo 1. Click "Modify" on Visual Studio 2022
echo 2. Select "Desktop development with C++" workload
echo 3. Make sure these components are selected:
echo    - MSVC v143 - VS 2022 C++ x64/x86 build tools
echo    - Windows 11 SDK
echo    - C++ CMake tools for Windows
echo 4. Click "Modify" to install
echo.
echo After installation completes, run this script again.
echo.
pause