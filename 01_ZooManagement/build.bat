@echo off
echo =======================================
echo        Zoo Management System Build
echo =======================================

REM Check if g++ is available
where g++ >nul 2>nul
if %errorlevel% neq 0 (
    echo ERROR: g++ compiler not found!
    echo Please install MinGW-w64 or another C++ compiler.
    pause
    exit /b 1
)

echo Creating build directory...
if not exist build mkdir build

echo Compiling source files...
g++ -std=c++14 -Wall -Wextra -O2 -Iinclude -c src/Animal.cpp -o build/Animal.o
if %errorlevel% neq 0 (
    echo ERROR: Failed to compile Animal.cpp
    pause
    exit /b 1
)

g++ -std=c++14 -Wall -Wextra -O2 -Iinclude -c src/Dog.cpp -o build/Dog.o
if %errorlevel% neq 0 (
    echo ERROR: Failed to compile Dog.cpp
    pause
    exit /b 1
)

g++ -std=c++14 -Wall -Wextra -O2 -Iinclude -c src/Cat.cpp -o build/Cat.o
if %errorlevel% neq 0 (
    echo ERROR: Failed to compile Cat.cpp
    pause
    exit /b 1
)

g++ -std=c++14 -Wall -Wextra -O2 -Iinclude -c src/Lion.cpp -o build/Lion.o
if %errorlevel% neq 0 (
    echo ERROR: Failed to compile Lion.cpp
    pause
    exit /b 1
)

g++ -std=c++14 -Wall -Wextra -O2 -Iinclude -c src/Bird.cpp -o build/Bird.o
if %errorlevel% neq 0 (
    echo ERROR: Failed to compile Bird.cpp
    pause
    exit /b 1
)

g++ -std=c++14 -Wall -Wextra -O2 -Iinclude -c src/Zoo.cpp -o build/Zoo.o
if %errorlevel% neq 0 (
    echo ERROR: Failed to compile Zoo.cpp
    pause
    exit /b 1
)

g++ -std=c++14 -Wall -Wextra -O2 -Iinclude -c src/main.cpp -o build/main.o
if %errorlevel% neq 0 (
    echo ERROR: Failed to compile main.cpp
    pause
    exit /b 1
)

echo Linking executable...
g++ build/Animal.o build/Dog.o build/Cat.o build/Lion.o build/Bird.o build/Zoo.o build/main.o -o build/zoo_management.exe
if %errorlevel% neq 0 (
    echo ERROR: Failed to link executable
    pause
    exit /b 1
)

echo.
echo =======================================
echo        BUILD SUCCESSFUL!
echo =======================================
echo Executable created: build\zoo_management.exe
echo.
echo To run the program:
echo   cd build
echo   zoo_management.exe
echo.
echo Or use: build\zoo_management.exe
echo.
pause