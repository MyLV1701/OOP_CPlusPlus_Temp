@echo off
echo Building Student Management System (C Version)...

gcc -Wall -Wextra -std=c99 -O2 -c main.c
gcc -Wall -Wextra -std=c99 -O2 -c student.c
gcc -Wall -Wextra -std=c99 -O2 -c student_manager.c

gcc main.o student.o student_manager.o -o student_management.exe

if %ERRORLEVEL% == 0 (
    echo Build successful! Executable: student_management.exe
) else (
    echo Build failed!
)

pause