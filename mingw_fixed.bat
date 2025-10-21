@echo off
chcp 65001
title RAGE MP - MinGW Builder

echo ========================================
echo    RAGE MP System Builder
echo ========================================

:: Проверка MinGW
echo Step 1: Checking MinGW compiler...
where gcc >nul 2>&1
if errorlevel 1 (
    echo ERROR: gcc not found in PATH!
    echo.
    echo Please make sure:
    echo 1. TDM-GCC is installed to: C:\Users\Шамиль\Desktop\RAGE-MP-Cheat\tdm-gcc\
    echo 2. Or add MinGW to system PATH
    echo.
    echo Current PATH: %PATH%
    echo.
    pause
    exit /b 1
)

echo Found MinGW compiler
gcc --version

:: Создание структуры
echo.
echo Step 2: Creating project structure...
if not exist "src" mkdir src
if not exist "bin" mkdir bin
if not exist "include" mkdir include

:: Создание простого main.cpp
echo.
echo Step 3: Creating source code...
echo #include <windows.h> > src\main.cpp
echo #include <iostream> >> src\main.cpp
echo #include <string> >> src\main.cpp
echo. >> src\main.cpp
echo int main() { >> src\main.cpp
echo     std::cout << "========================================" << std::endl; >> src\main.cpp
echo     std::cout << "   RAGE MP System - MinGW Edition" << std::endl; >> src\main.cpp
echo     std::cout << "========================================" << std::endl; >> src\main.cpp
echo     std::cout << std::endl; >> src\main.cpp
echo. >> src\main.cpp
echo     // System checks >> src\main.cpp
echo     std::cout << "[1] Checking privileges... "; >> src\main.cpp
echo     if(IsUserAnAdmin()) { >> src\main.cpp
echo         std::cout << "ADMIN OK" << std::endl; >> src\main.cpp
echo     } else { >> src\main.cpp
echo         std::cout << "NOT ADMIN" << std::endl; >> src\main.cpp
echo     } >> src\main.cpp
echo. >> src\main.cpp
echo     std::cout << "[2] Checking GTA V... "; >> src\main.cpp
echo     HWND game_window = FindWindowA(NULL, "Grand Theft Auto V"); >> src\main.cpp
echo     if(game_window) { >> src\main.cpp
echo         std::cout << "RUNNING" << std::endl; >> src\main.cpp
echo     } else { >> src\main.cpp
echo         std::cout << "NOT FOUND" << std::endl; >> src\main.cpp
echo     } >> src\main.cpp
echo. >> src\main.cpp
echo     std::cout << "[3] System status: READY" << std::endl; >> src\main.cpp
echo     std::cout << std::endl; >> src\main.cpp
echo     std::cout << "Press Enter to exit..." << std::endl; >> src\main.cpp
echo     std::cin.get(); >> src\main.cpp
echo     return 0; >> src\main.cpp
echo } >> src\main.cpp

:: Компиляция
echo.
echo Step 4: Compiling with MinGW...
g++ -std=c++17 -O2 -static -mwindows -o bin\rage-mp.exe src\main.cpp -lstdc++ -lgdi32 -luser32

if errorlevel 1 (
    echo.
    echo COMPILATION FAILED! Trying alternative method...
    g++ -o bin\rage-mp-simple.exe src\main.cpp
    if errorlevel 1 (
        echo.
        echo ERROR: Compilation failed completely!
        echo.
        echo Troubleshooting:
        echo 1. Check MinGW installation
        echo 2. Run as Administrator
        echo 3. Check antivirus blocking
        pause
        exit /b 1
    )
    echo Alternative compilation successful!
    set EXE_NAME=rage-mp-simple.exe
) else (
    echo Compilation successful!
    set EXE_NAME=rage-mp.exe
)

:: Запуск
echo.
echo Step 5: Launching...
echo Executable: bin\%EXE_NAME%
echo.
bin\%EXE_NAME%

echo.
echo ========================================
echo    BUILD COMPLETE!
echo ========================================
echo.
pause