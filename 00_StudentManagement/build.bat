@echo off
echo ========================================
echo Student Management System - Build Script
echo ========================================

REM Check if g++ is available
g++ --version >nul 2>&1
if errorlevel 1 (
    echo ERROR: g++ compiler not found!
    echo Please install MinGW-w64 or add it to your PATH.
    pause
    exit /b 1
)

echo.
echo Compiling Student Management System...
echo.

REM Clean previous build files
if exist *.o del *.o
if exist student_management.exe del student_management.exe

REM Compile the program
g++ -std=c++11 -Wall -Wextra -O2 main.cpp Student.cpp StudentManager.cpp -o student_management.exe

REM Check if compilation was successful
if exist student_management.exe (
    echo.
    echo ========================================
    echo BUILD SUCCESSFUL!
    echo ========================================
    echo Executable created: student_management.exe
    echo.
    echo To run the program, type: student_management.exe
    echo.
) else (
    echo.
    echo ========================================
    echo BUILD FAILED!
    echo ========================================
    echo Please check for compilation errors above.
    echo.
)

pause