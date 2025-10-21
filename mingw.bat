@echo off
chcp 65001
title RAGE MP System - MinGW Build

echo ========================================
echo    RAGE MP System - MinGW Compilation
echo ========================================

:: Проверка компилятора
gcc --version >nul 2>&1
if %errorlevel% neq 0 (
    echo ERROR: MinGW compiler not found in PATH!
    echo Please make sure TDM-GCC is installed correctly.
    pause
    exit /b 1
)

echo MinGW Compiler detected:
gcc --version

:: Создание структуры папок
if not exist "src" mkdir src
if not exist "include" mkdir include
if not exist "lib" mkdir lib
if not exist "lib\imgui" mkdir lib\imgui
if not exist "bin" mkdir bin

echo.
echo Creating project structure...

:: Создание основных исходных файлов если их нет
if not exist "src\main.cpp" (
    echo Creating main.cpp...
    type nul > "src\main.cpp"
)

if not exist "include\includes.h" (
    echo Creating includes.h...
    type nul > "include\includes.h"
)

:: Создание минимального рабочего кода
echo Building minimal working version...

:: Создание простого main.cpp
echo #include <windows.h> > "src\main.cpp"
echo #include <iostream> >> "src\main.cpp"
echo #include <string> >> "src\main.cpp"
echo. >> "src\main.cpp"
echo // RAGE MP Test System >> "src\main.cpp"
echo int main() { >> "src\main.cpp"
echo     std::cout << "=========================================" << std::endl; >> "src\main.cpp"
echo     std::cout << "   RAGE MP System - MinGW Build" << std::endl; >> "src\main.cpp"
echo     std::cout << "=========================================" << std::endl; >> "src\main.cpp"
echo     std::cout << std::endl; >> "src\main.cpp"
echo. >> "src\main.cpp"
echo     // Проверка прав администратора >> "src\main.cpp"
echo     if(!IsUserAnAdmin()) { >> "src\main.cpp"
echo         std::cout << "[ERROR] Please run as Administrator!" << std::endl; >> "src\main.cpp"
echo     } else { >> "src\main.cpp"
echo         std::cout << "[OK] Administrator privileges" << std::endl; >> "src\main.cpp"
echo     } >> "src\main.cpp"
echo. >> "src\main.cpp"
echo     // Проверка GTA V >> "src\main.cpp"
echo     HWND hwnd = FindWindowA(NULL, "Grand Theft Auto V"); >> "src\main.cpp"
echo     if(hwnd) { >> "src\main.cpp"
echo         std::cout << "[OK] GTA V window found" << std::endl; >> "src\main.cpp"
echo     } else { >> "src\main.cpp"
echo         std::cout << "[WARNING] GTA V not running" << std::endl; >> "src\main.cpp"
echo     } >> "src\main.cpp"
echo. >> "src\main.cpp"
echo     std::cout << "[INFO] System ready for development" << std::endl; >> "src\main.cpp"
echo     std::cout << std::endl; >> "src\main.cpp"
echo     std::cout << "Press any key to exit..." << std::endl; >> "src\main.cpp"
echo     system("pause > nul"); >> "src\main.cpp"
echo     return 0; >> "src\main.cpp"
echo } >> "src\main.cpp"

:: Создание includes.h
echo #ifndef INCLUDES_H > "include\includes.h"
echo #define INCLUDES_H >> "include\includes.h"
echo. >> "include\includes.h"
echo #include <windows.h> >> "include\includes.h"
echo #include <iostream> >> "include\includes.h"
echo #include <string> >> "include\includes.h"
echo #include <vector> >> "include\includes.h"
echo #include <memory> >> "include\includes.h"
echo. >> "include\includes.h"
echo // Basic types >> "include\includes.h"
echo struct Vector3 { >> "include\includes.h"
echo     float x, y, z; >> "include\includes.h"
echo     Vector3() : x(0), y(0), z(0) {} >> "include\includes.h"
echo     Vector3(float x, float y, float z) : x(x), y(y), z(z) {} >> "include\includes.h"
echo }; >> "include\includes.h"
echo. >> "include\includes.h"
echo #endif // INCLUDES_H >> "include\includes.h"

echo.
echo Compiling with MinGW...

:: Компиляция основного файла
g++ -std=c++17 -O2 -static -I"./include" -o "bin/rage-mp-mingw.exe" "src/main.cpp" -lstdc++ -lgdi32 -luser32

if %errorlevel% neq 0 (
    echo.
    echo Compilation failed! Trying simpler approach...
    
    :: Упрощенная компиляция
    g++ -o "bin/rage-mp-simple.exe" "src/main.cpp"
    
    if %errorlevel% neq 0 (
        echo.
        echo ERROR: Compilation failed!
        echo.
        echo Common issues:
        echo 1. Check if MinGW is properly installed
        echo 2. Make sure g++ is in PATH
        echo 3. Try running as Administrator
        pause
        exit /b 1
    )
    
    echo Simple compilation successful!
    set EXE_NAME=rage-mp-simple.exe
) else (
    echo Compilation successful!
    set EXE_NAME=rage-mp-mingw.exe
)

echo.
echo ========================================
echo    BUILD SUCCESSFUL!
echo ========================================
echo Output: bin\%EXE_NAME%
echo.
echo Testing executable...
echo.

cd bin
%EXE_NAME%
cd ..

echo.
echo ========================================
echo    NEXT STEPS
echo ========================================
echo.
echo 1. Now you can add more features:
echo    - ESP system
echo    - Aimbot
echo    - Menu with ImGui
echo.
echo 2. Copy the code from previous messages
echo    into corresponding .cpp and .h files
echo.
echo 3. Run this script again to rebuild
echo.
pause