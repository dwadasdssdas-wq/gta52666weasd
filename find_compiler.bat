@echo off
chcp 65001
title Finding C++ Compiler

echo ========================================
echo    Searching for C++ Compiler
echo ========================================

echo Searching for cl.exe...

set FOUND=0

:: Поиск в стандартных путях
for /f "tokens=*" %%i in ('dir /s /b "C:\Program Files\Microsoft Visual Studio\2022\*\VC\Tools\MSVC\*\bin\Hostx64\x64\cl.exe" 2^>nul') do (
    echo Found: %%i
    set "COMPILER_PATH=%%i"
    set FOUND=1
    goto :FOUND
)

:: Поиск в других возможных местах
for /f "tokens=*" %%i in ('dir /s /b "C:\Program Files (x86)\Microsoft Visual Studio\*\*\VC\Tools\MSVC\*\bin\Hostx64\x64\cl.exe" 2^>nul') do (
    echo Found: %%i
    set "COMPILER_PATH=%%i"
    set FOUND=1
    goto :FOUND
)

:: Поиск старых версий
for /f "tokens=*" %%i in ('dir /s /b "C:\Program Files (x86)\Microsoft Visual Studio\2019\*\VC\Tools\MSVC\*\bin\Hostx64\x64\cl.exe" 2^>nul') do (
    echo Found: %%i
    set "COMPILER_PATH=%%i"
    set FOUND=1
    goto :FOUND
)

:FOUND
if %FOUND% equ 0 (
    echo No C++ compiler found!
    echo.
    echo Please run install_cpp_components.bat first
    pause
    exit /b 1
)

echo.
echo Setting up environment...
set "VC_PATH=%~dp0vcvars.bat"

:: Создание временного vcvars файла
echo @echo off > "%VC_PATH%"
echo set "PATH=%~dpi%~pi;%PATH%" >> "%VC_PATH%"
echo set "VCToolsInstallDir=%~dpi%~pi..\..\" >> "%VC_PATH%"
echo set "INCLUDE=%VCToolsInstallDir%include;%INCLUDE%" >> "%VC_PATH%"
echo set "LIB=%VCToolsInstallDir%lib\x64;%LIB%" >> "%VC_PATH%"

echo Compiler setup complete!
echo Path: %COMPILER_PATH%
echo.
echo Now you can run build.bat
pause