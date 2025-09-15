@echo off
echo Building Zoo Management System (C Version)...

if not exist build mkdir build

gcc -Wall -Wextra -std=c99 -O2 -Iinclude -c src/main.c -o build/main.o
gcc -Wall -Wextra -std=c99 -O2 -Iinclude -c src/animal.c -o build/animal.o
gcc -Wall -Wextra -std=c99 -O2 -Iinclude -c src/dog.c -o build/dog.o
gcc -Wall -Wextra -std=c99 -O2 -Iinclude -c src/cat.c -o build/cat.o
gcc -Wall -Wextra -std=c99 -O2 -Iinclude -c src/lion.c -o build/lion.o
gcc -Wall -Wextra -std=c99 -O2 -Iinclude -c src/bird.c -o build/bird.o
gcc -Wall -Wextra -std=c99 -O2 -Iinclude -c src/zoo.c -o build/zoo.o

gcc build/main.o build/animal.o build/dog.o build/cat.o build/lion.o build/bird.o build/zoo.o -o build/zoo_management.exe

if %ERRORLEVEL% == 0 (
    echo Build successful! Executable: build/zoo_management.exe
) else (
    echo Build failed!
)

pause