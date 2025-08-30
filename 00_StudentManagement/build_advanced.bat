@echo off
setlocal enabledelayedexpansion

echo ========================================
echo Student Management System - Build Script
echo ========================================

REM Check if g++ is available
g++ --version >nul 2>&1
if errorlevel 1 (
    echo ERROR: g++ compiler not found!
    echo Please install MinGW-w64 or add it to your PATH.
    echo.
    echo Download from: https://www.mingw-w64.org/downloads/
    pause
    exit /b 1
)

echo.
echo Select build type:
echo 1. Debug build (with debugging symbols)
echo 2. Release build (optimized)
echo 3. Both debug and release
echo.
set /p choice="Enter your choice (1-3): "

if "%choice%"=="1" goto debug
if "%choice%"=="2" goto release
if "%choice%"=="3" goto both
echo Invalid choice. Building release version by default.
goto release

:debug
echo.
echo Building DEBUG version...
g++ -std=c++11 -Wall -Wextra -g -DDEBUG main.cpp Student.cpp StudentManager.cpp -o student_management_debug.exe
if exist student_management_debug.exe (
    echo DEBUG build successful: student_management_debug.exe
) else (
    echo DEBUG build failed!
)
goto end

:release
echo.
echo Building RELEASE version...
g++ -std=c++11 -Wall -Wextra -O2 -DNDEBUG main.cpp Student.cpp StudentManager.cpp -o student_management.exe
if exist student_management.exe (
    echo RELEASE build successful: student_management.exe
) else (
    echo RELEASE build failed!
)
goto end

:both
echo.
echo Building DEBUG version...
g++ -std=c++11 -Wall -Wextra -g -DDEBUG main.cpp Student.cpp StudentManager.cpp -o student_management_debug.exe
if exist student_management_debug.exe (
    echo DEBUG build successful: student_management_debug.exe
) else (
    echo DEBUG build failed!
    set build_failed=1
)

echo.
echo Building RELEASE version...
g++ -std=c++11 -Wall -Wextra -O2 -DNDEBUG main.cpp Student.cpp StudentManager.cpp -o student_management.exe
if exist student_management.exe (
    echo RELEASE build successful: student_management.exe
) else (
    echo RELEASE build failed!
    set build_failed=1
)
goto end

:end
echo.
echo ========================================
if defined build_failed (
    echo BUILD COMPLETED WITH ERRORS!
) else (
    echo BUILD COMPLETED SUCCESSFULLY!
)
echo ========================================

echo.
echo Available executables:
if exist student_management.exe echo - student_management.exe (Release)
if exist student_management_debug.exe echo - student_management_debug.exe (Debug)
if exist student_management_english.exe echo - student_management_english.exe (English Release)
if exist student_management_64.exe echo - student_management_64.exe (64-bit)

echo.
echo Clean object files? (y/n)
set /p clean="Clean .o files: "
if /i "%clean%"=="y" (
    del *.o >nul 2>&1
    echo Object files cleaned.
)

echo.
pause