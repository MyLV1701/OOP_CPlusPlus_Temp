@echo off
echo Cleaning build directory...

if exist build (
    rmdir /s /q build
    echo Build directory removed.
) else (
    echo Build directory does not exist.
)

if exist zoo_management.exe (
    del zoo_management.exe
    echo Removed zoo_management.exe from root directory.
)

echo Clean complete!
pause