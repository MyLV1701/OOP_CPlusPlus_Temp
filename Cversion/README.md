# C Programming Language Versions

This directory contains C language implementations of the C++ programs found in the parent directory.

## Directory Structure

- `00_StudentManagement/` - Student Management System in C
- `01_ZooManagement/` - Zoo Management System in C

## Key Differences from C++ Versions

### Student Management System (00_StudentManagement)
- **Object-Oriented to Procedural**: Converted C++ classes to C structs with function pointers
- **Memory Management**: Manual memory allocation/deallocation using malloc/free
- **String Handling**: Used fixed-size character arrays and string functions (strncpy, strlen, etc.)
- **Data Structure**: Used array-based storage instead of std::vector
- **File I/O**: Used standard C file functions (fopen, fwrite, fread, etc.)

### Zoo Management System (01_ZooManagement)
- **Polymorphism**: Implemented using function pointers in a VTable structure
- **Inheritance**: Simulated using composition with base Animal struct and specific data
- **Dynamic Arrays**: Replaced std::vector with fixed-size arrays
- **Memory Management**: Manual cleanup of polymorphic objects
- **Standard Library**: Replaced C++ STL with C standard library functions

## Building the Programs

### Student Management System
```bash
cd 00_StudentManagement
make
# or use the batch file on Windows:
build.bat
```

### Zoo Management System
```bash
cd 01_ZooManagement
make
# or use the batch file on Windows:
build.bat
```

## Features Preserved

Both C versions maintain all the functionality of their C++ counterparts:

### Student Management
- Add, update, delete students
- Search by ID and name
- Sort by ID and name
- File save/load functionality
- Interactive menu system

### Zoo Management
- Add different animal types (Dog, Cat, Lion, Bird)
- Display animal information and sounds
- Search by name, type, and species
- Sort by name, age, and type
- File save/load functionality
- Interactive menu system

## Technical Implementation Notes

### Memory Management
- All dynamic memory allocation is properly paired with deallocation
- Error checking for malloc failures
- Clean shutdown procedures to prevent memory leaks

### Polymorphism in C
- Implemented using function pointers in VTable structures
- Each animal type has its own implementation of virtual functions
- Type-safe casting using enum-based type identification

### Error Handling
- Input validation for all user interactions
- File I/O error checking
- Graceful handling of edge cases

## Compilation Requirements
- GCC compiler with C99 standard support
- Standard C library
- Make utility (optional, but recommended)