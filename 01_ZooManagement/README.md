# Zoo Management System

A comprehensive C++ Object-Oriented Programming project that implements a zoo management system with polymorphism, file I/O, and various animal management features.

## Features

1. **Add new animals to the zoo** - Support for Dogs, Cats, Lions, and Birds
2. **Display information about animals** - View all animals with their details
3. **Search for animals** - Search by name, type, or species
4. **Remove animals from the zoo** - Remove animals by name
5. **Display animal sounds** - Polymorphism demonstration with virtual functions
6. **Sort the list of animals** - Sort by name, age, or type
7. **Save and read animal lists from files** - Persistent data storage

## Class Hierarchy

- **Animal** (Base class with virtual functions)
  - **Dog** (Derived class with breed attribute)
  - **Cat** (Derived class with indoor/outdoor attribute)
  - **Lion** (Derived class with gender attribute)
  - **Bird** (Derived class with flight capability and wingspan)

## Project Structure

```
01_ZooManagement/
├── src/                    # Source files (.cpp)
│   ├── main.cpp
│   ├── Animal.cpp
│   ├── Dog.cpp
│   ├── Cat.cpp
│   ├── Lion.cpp
│   ├── Bird.cpp
│   └── Zoo.cpp
├── include/                # Header files (.h)
│   ├── Animal.h
│   ├── Dog.h
│   ├── Cat.h
│   ├── Lion.h
│   ├── Bird.h
│   └── Zoo.h
├── build/                  # Compiled objects and executable
├── build.bat              # Windows build script
├── clean.bat              # Windows clean script
├── Makefile               # Unix/Linux build file
└── README.md              # This file
```

## Compilation

### Windows (using build.bat):
```cmd
build.bat
```

### Unix/Linux (using Makefile):
```bash
make
```

### Manual compilation:
```bash
g++ -std=c++14 -Wall -Wextra -O2 -Iinclude src/*.cpp -o build/zoo_management
```

## Running the Program

### Windows:
```cmd
build\zoo_management.exe
```

### Unix/Linux:
```bash
./build/zoo_management
```

## Usage

The program provides an interactive menu system with the following options:

1. **Add new animal** - Choose from Dog, Cat, Lion, or Bird and enter details
2. **Display all animals** - Shows information about all animals in the zoo
3. **Search animals** - Search by name, type, or species
4. **Remove animal** - Remove an animal by name
5. **Display animal sounds** - Hear what each animal says (polymorphism demo)
6. **Sort animals** - Sort by name, age, or type
7. **Save to file** - Save current zoo data to a file
8. **Load from file** - Load zoo data from a file
9. **Exit** - Close the program

## File Format

The program saves data in CSV format:
```
Type,Name,Age,Species,AdditionalInfo
Mammal,Buddy,3,Dog,Golden Retriever
Mammal,Whiskers,2,Cat,1
Bird,Tweety,1,Canary,1,15.5
```

## Key OOP Concepts Demonstrated

- **Inheritance** - Animal base class with derived classes
- **Polymorphism** - Virtual functions for makeSound() and displayInfo()
- **Encapsulation** - Private member variables with public methods
- **Abstraction** - Pure virtual functions in base class
- **Smart Pointers** - Using std::unique_ptr for memory management
- **STL Containers** - Using std::vector for animal storage
- **File I/O** - Reading and writing animal data to files