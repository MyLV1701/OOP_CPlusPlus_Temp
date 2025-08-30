@echo off
echo Cleaning build files...

REM Remove object files
if exist *.o (
    del *.o
    echo Deleted object files (.o)
)

REM Remove executable files
if exist student_management.exe (
    del student_management.exe
    echo Deleted student_management.exe
)

if exist student_management_debug.exe (
    del student_management_debug.exe
    echo Deleted student_management_debug.exe
)

if exist student_management_english.exe (
    del student_management_english.exe
    echo Deleted student_management_english.exe
)

if exist student_management_64.exe (
    del student_management_64.exe
    echo Deleted student_management_64.exe
)

REM Remove data files (optional - uncomment if needed)
REM if exist students.txt (
REM     del students.txt
REM     echo Deleted students.txt
REM )

echo.
echo Clean completed!
pause