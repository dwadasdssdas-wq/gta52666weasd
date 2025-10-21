@echo off
chcp 65001
title Building Full RAGE MP System

echo ========================================
echo    Building Complete RAGE MP System
echo ========================================

:: Проверка компилятора
gcc --version >nul 2>&1
if %errorlevel% neq 0 (
    echo ERROR: MinGW not found!
    pause
    exit /b 1
)

echo Creating full source structure...
call create_full_structure.bat

echo.
echo Compiling full system...

:: Компиляция всех файлов
g++ -std=c++17 -O2 -static -I"./include" ^
    -o "bin/rage-mp-full.exe" ^
    src/main.cpp ^
    src/core.cpp ^
    src/esp.cpp ^
    src/config.cpp ^
    -lstdc++ -lgdi32 -luser32

if %errorlevel% neq 0 (
    echo.
    echo Full compilation failed, building minimal version...
    g++ -o "bin/rage-mp-minimal.exe" src/main.cpp
    if %errorlevel% equ 0 (
        echo Minimal build successful!
        set EXE_NAME=rage-mp-minimal.exe
    ) else (
        echo All builds failed!
        pause
        exit /b 1
    )
) else (
    echo Full compilation successful!
    set EXE_NAME=rage-mp-full.exe
)

echo.
echo ========================================
echo    LAUNCHING SYSTEM
echo ========================================
echo.

cd bin
%EXE_NAME%
cd ..

echo.
echo If you see the menu above, the system works!
echo Now you can add more advanced features.
pause