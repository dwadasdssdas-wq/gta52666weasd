@echo off
chcp 65001
title Creating RAGE MP Project Structure

echo Creating directory structure...

:: Основные папки
mkdir src 2>nul
mkdir include 2>nul
mkdir lib 2>nul
mkdir lib\imgui 2>nul
mkdir bin 2>nul
mkdir bin\Release 2>nul
mkdir bin\Debug 2>nul
mkdir drivers 2>nul

echo Creating source files...

:: Создание основных .cpp файлов
type nul > src\main.cpp
type nul > src\core.cpp
type nul > src\esp.cpp
type nul > src\aimbot.cpp
type nul > src\menu.cpp
type nul > src\overlay.cpp
type nul > src\config.cpp
type nul > src\driver.cpp
type nul > src\vector.cpp
type nul > src\math.cpp

echo Creating header files...

:: Создание .h файлов
type nul > include\includes.h
type nul > include\core.h
type nul > include\esp.h
type nul > include\aimbot.h
type nul > include\menu.h
type nul > include\overlay.h
type nul > include\config.h
type nul > include\driver.h
type nul > include\vector.h
type nul > include\math.h

echo Creating ImGui files...

:: Базовые ImGui файлы (минимум для компиляции)
type nul > lib\imgui\imgui.cpp
type nul > lib\imgui\imgui_draw.cpp
type nul > lib\imgui\imgui_tables.cpp
type nul > lib\imgui\imgui_widgets.cpp
type nul > lib\imgui\imgui_impl_win32.cpp
type nul > lib\imgui\imgui_impl_dx11.cpp
type nul > lib\imgui\imgui.h
type nul > lib\imgui\imgui_internal.h
type nul > lib\imgui\imconfig.h

echo Creating configuration files...

type nul > config.ini
type nul > offsets.txt
type nul > build.bat
type nul > run.bat

echo Structure created successfully!
echo Now run: build.bat
pause