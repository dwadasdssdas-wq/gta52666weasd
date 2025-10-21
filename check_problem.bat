@echo off
chcp 65001
title Diagnosing mingw.bat Issue

echo ========================================
echo    Diagnostic Information
echo ========================================

echo 1. Checking current directory...
echo Current path: %CD%
echo.

echo 2. Checking if mingw.bat exists...
if exist "mingw.bat" (
    echo mingw.bat found - Size: %~z0 bytes
) else (
    echo mingw.bat NOT found!
    goto :CREATE_NEW
)

echo.
echo 3. Checking file attributes...
attrib mingw.bat

echo.
echo 4. Testing batch execution...
echo Attempting to run mingw.bat...
call mingw.bat

if %errorlevel% neq 0 (
    echo.
    echo ERROR: mingw.bat failed to execute!
    goto :CREATE_NEW
)

echo.
echo mingw.bat executed successfully!
pause
exit /b 0

:CREATE_NEW
echo.
echo ========================================
echo    Creating New mingw.bat
echo ========================================

echo Creating new mingw.bat file...
(
echo @echo off
echo chcp 65001
echo echo Hello from new mingw.bat!
echo echo Working directory: %%CD%%
echo echo.
echo echo Step 1: Checking MinGW...
echo gcc --version
echo if ^^!errorlevel^^! neq 0 (
echo     echo ERROR: MinGW not found in PATH!
echo     echo Please make sure TDM-GCC is installed.
echo     pause
echo     exit /b 1
echo )
echo.
echo echo Step 2: Creating minimal test...
echo if not exist "src" mkdir src
echo if not exist "bin" mkdir bin
echo.
echo echo Step 3: Creating test program...
echo(
echo echo #include ^<iostream^> > src\test.cpp
echo echo int main() ^{ >> src\test.cpp
echo echo     std::cout ^<^< "RAGE MP Test - COMPILATION WORKING!" ^<^< std::endl; >> src\test.cpp
echo echo     std::cout ^<^< "Press Enter to exit..." ^<^< std::endl; >> src\test.cpp
echo echo     std::cin.get(); >> src\test.cpp
echo echo     return 0; >> src\test.cpp
echo echo ^} >> src\test.cpp
echo.
echo echo Step 4: Compiling...
echo g++ -o bin\test.exe src\test.cpp
echo.
echo echo Step 5: Running...
echo if exist "bin\test.exe" (
echo     bin\test.exe
echo ) else (
echo     echo COMPILATION FAILED!
echo     pause
echo )
) > mingw_new.bat

echo New batch file created: mingw_new.bat
echo.
echo Please run: mingw_new.bat
pause