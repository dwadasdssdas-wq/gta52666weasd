@echo off
chcp 65001
title Creating Full Project Structure

echo ========================================
echo    Creating Complete RAGE MP Structure
echo ========================================

:: Создание всех необходимых файлов
echo Creating core files...

:: core.h
echo #pragma once > include\core.h
echo #include "includes.h" >> include\core.h
echo. >> include\core.h
echo class RAGECore { >> include\core.h
echo public: >> include\core.h
echo     static RAGECore* get_instance(); >> include\core.h
echo     bool initialize(); >> include\core.h
echo     void update_entities(); >> include\core.h
echo     Vector3 get_local_player_position(); >> include\core.h
echo }; >> include\core.h

:: core.cpp
echo #include "core.h" > src\core.cpp
echo. >> src\core.cpp
echo RAGECore* RAGECore::get_instance() { >> src\core.cpp
echo     static RAGECore instance; >> src\core.cpp
echo     return &instance; >> src\core.cpp
echo } >> src\core.cpp
echo. >> src\core.cpp
echo bool RAGECore::initialize() { >> src\core.cpp
echo     return true; >> src\core.cpp
echo } >> src\core.cpp
echo. >> src\core.cpp
echo void RAGECore::update_entities() { >> src\core.cpp
echo     // TODO: Implement entity update >> src\core.cpp
echo } >> src\core.cpp
echo. >> src\core.cpp
echo Vector3 RAGECore::get_local_player_position() { >> src\core.cpp
echo     return Vector3(0, 0, 0); >> src\core.cpp
echo } >> src\core.cpp

:: config.h
echo #pragma once > include\config.h
echo #include "includes.h" >> include\config.h
echo. >> include\config.h
echo struct Config { >> include\config.h
echo     bool enable_esp = true; >> include\config.h
echo     bool enable_aimbot = false; >> include\config.h
echo     float max_distance = 1000.0f; >> include\config.h
echo }; >> include\config.h
echo. >> include\config.h
echo extern Config config; >> include\config.h

:: config.cpp
echo #include "config.h" > src\config.cpp
echo. >> src\config.cpp
echo Config config; >> src\config.cpp

:: esp.h
echo #pragma once > include\esp.h
echo #include "includes.h" >> include\esp.h
echo. >> include\esp.h
echo class ESP { >> include\esp.h
echo public: >> include\esp.h
echo     static void render(); >> include\esp.h
echo }; >> include\esp.h

:: esp.cpp
echo #include "esp.h" > src\esp.cpp
echo #include "config.h" >> src\esp.cpp
echo. >> src\esp.cpp
echo void ESP::render() { >> src\esp.cpp
echo     if (!config.enable_esp) return; >> src\esp.cpp
echo     // TODO: Implement ESP rendering >> src\esp.cpp
echo } >> src\esp.cpp

echo.
echo Structure created successfully!
echo Now run: mingw.bat
echo.
pause