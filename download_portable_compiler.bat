@echo off
chcp 65001
title Portable Compiler Solution

echo This will download a portable C++ compiler...
echo.

:: Скачивание TDM-GCC portable
echo Downloading portable compiler...
powershell -Command "Invoke-WebRequest -Uri 'https://github.com/jmeubank/tdm-gcc/releases/download/v10.3.0-tdm64-2/tdm64-gcc-10.3.0-2.exe' -OutFile 'tdm-gcc.exe'"

echo.
echo Please run the installer and select "Minimal" option.
echo Install to: %~dp0tdm-gcc\
echo.
echo Press any key when installation is complete...
pause > nul

set "PATH=%~dp0tdm-gcc\bin;%PATH%"

echo Testing compiler...
gcc --version
if %errorlevel% equ 0 (
    echo Compiler ready!
    echo Now run build_mingw.bat
) else (
    echo Setup failed!
)

pause