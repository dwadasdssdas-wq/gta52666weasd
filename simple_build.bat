@echo off
echo Building simple test version...

:: Простейшая компиляция
cl /Fe"bin\test.exe" src\main.cpp /link

if exist "bin\test.exe" (
    echo Build successful!
    bin\test.exe
) else (
    echo Build failed!
)

pause