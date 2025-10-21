@echo off
chcp 65001
title Installing Build Tools

echo ========================================
echo    Installing Required Components
echo ========================================

echo Checking Visual Studio...
if exist "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC\" (
    echo Visual Studio 2022 Community found
    set VS_PATH=C:\Program Files\Microsoft Visual Studio\2022\Community
) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Professional\VC\Tools\MSVC\" (
    echo Visual Studio 2022 Professional found  
    set VS_PATH=C:\Program Files\Microsoft Visual Studio\2022\Professional
) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Tools\MSVC\" (
    echo Visual Studio 2022 Enterprise found
    set VS_PATH=C:\Program Files\Microsoft Visual Studio\2022\Enterprise
) else (
    echo Visual Studio not found!
    echo.
    echo Please install Visual Studio 2022 with C++ support:
    echo https://visualstudio.microsoft.com/downloads/
    echo.
    echo Or install Build Tools only:
    echo https://aka.ms/vs/17/release/vs_BuildTools.exe
    pause
    exit /b 1
)

echo Checking compiler...
if exist "%VS_PATH%\VC\Tools\MSVC\bin\Hostx64\x64\cl.exe" (
    echo Compiler found: %VS_PATH%\VC\Tools\MSVC\bin\Hostx64\x64\cl.exe
) else (
    echo Compiler not found!
    echo Please install C++ build tools in Visual Studio Installer
    pause
    exit /b 1
)

echo Setting up environment...
set "VCToolsInstallDir=%VS_PATH%\VC\Tools\MSVC\"
for /f "tokens=*" %%i in ('dir "%VCToolsInstallDir%" /b /ad /on') do set "VCToolsVersion=%%i"
set "VCToolsInstallDir=%VCToolsInstallDir%%VCToolsVersion%"

set "PATH=%VCToolsInstallDir%\bin\Hostx64\x64;%PATH%"
set "INCLUDE=%VCToolsInstallDir%\include;%INCLUDE%"
set "LIB=%VCToolsInstallDir%\lib\x64;%LIB%"

echo Testing compiler...
cl /? >nul 2>&1
if %errorlevel% equ 0 (
    echo Compiler setup successful!
) else (
    echo Compiler setup failed!
    pause
    exit /b 1
)

echo.
echo ========================================
echo    Installation Complete!
echo ========================================
echo Now you can run build.bat
pause