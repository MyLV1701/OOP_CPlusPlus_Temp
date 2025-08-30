# OOP Design Explanation - Zoo Management System

This document explains the Object-Oriented Programming (OOP) concepts used in the Zoo Management System, specifically designed for beginners to understand the four fundamental pillars of OOP.

## 🏗️ High-Level System Design

### Class Hierarchy Overview

```
                    Animal (Base Class)
                        ⬆️
                     [Abstract]
                        |
        ┌───────────────┼───────────────┐───────────────┐
        |               |               |               |
      Dog             Cat             Lion            Bird
   [Concrete]      [Concrete]      [Concrete]     [Concrete]
```

### Detailed Class Diagrams

#### 📋 Animal (Abstract Base Class)
```
┌─────────────────────────────────────────┐
│                Animal                   │
├─────────────────────────────────────────┤
│ # name: string                          │
│ # age: int                              │
│ # type: string                          │
│ # species: string                       │
├─────────────────────────────────────────┤
│ + Animal(name, age, type, species)      │
│ + virtual ~Animal()                     │
│ + getName(): string                     │
│ + getAge(): int                         │
│ + getType(): string                     │
│ + getSpecies(): string                  │
│ + setName(string): void                 │
│ + setAge(int): void                     │
│ + virtual makeSound(): void = 0         │ ← Pure Virtual
│ + virtual displayInfo(): void           │
│ + virtual getFileString(): string       │
└─────────────────────────────────────────┘
```

#### 🐕 Dog Class (Inherits from Animal)
```
┌─────────────────────────────────────────┐
│                  Dog                    │
├─────────────────────────────────────────┤
│ - breed: string                         │
├─────────────────────────────────────────┤
│ + Dog(name, age, breed)                 │
│ + makeSound(): void override            │ ← Implements pure virtual
│ + displayInfo(): void override          │
│ + getFileString(): string override      │
│ + getBreed(): string                    │
│ + setBreed(string): void                │
└─────────────────────────────────────────┘
                     ▲ Inherits
                     │
┌─────────────────────────────────────────┐
│                Animal                   │
└─────────────────────────────────────────┘
```

#### 🐱 Cat Class (Inherits from Animal)
```
┌─────────────────────────────────────────┐
│                  Cat                    │
├─────────────────────────────────────────┤
│ - isIndoor: bool                        │
├─────────────────────────────────────────┤
│ + Cat(name, age, isIndoor)              │
│ + makeSound(): void override            │
│ + displayInfo(): void override          │
│ + getFileString(): string override      │
│ + getIsIndoor(): bool                   │
│ + setIsIndoor(bool): void               │
└─────────────────────────────────────────┘
```

#### 🦁 Lion Class (Inherits from Animal)
```
┌─────────────────────────────────────────┐
│                  Lion                   │
├─────────────────────────────────────────┤
│ - isMale: bool                          │
├─────────────────────────────────────────┤
│ + Lion(name, age, isMale)               │
│ + makeSound(): void override            │
│ + displayInfo(): void override          │
│ + getFileString(): string override      │
│ + getIsMale(): bool                     │
│ + setIsMale(bool): void                 │
└─────────────────────────────────────────┘
```

#### 🐦 Bird Class (Inherits from Animal)
```
┌─────────────────────────────────────────┐
│                  Bird                   │
├─────────────────────────────────────────┤
│ - canFly: bool                          │
│ - wingspan: double                      │
├─────────────────────────────────────────┤
│ + Bird(name, age, species, canFly, span)│
│ + makeSound(): void override            │
│ + displayInfo(): void override          │
│ + getFileString(): string override      │
│ + getCanFly(): bool                     │
│ + getWingspan(): double                 │
│ + setCanFly(bool): void                 │
│ + setWingspan(double): void             │
└─────────────────────────────────────────┘
```

#### 🏛️ Zoo Management Class
```
┌─────────────────────────────────────────┐
│                  Zoo                    │
├─────────────────────────────────────────┤
│ - animals: vector<unique_ptr<Animal>>   │ ← Container of Animal pointers
├─────────────────────────────────────────┤
│ + Zoo()                                 │
│ + ~Zoo()                                │
│ + addAnimal(unique_ptr<Animal>): void   │
│ + removeAnimal(string): void            │
│ + displayAllAnimals(): void             │
│ + displayAnimalSounds(): void           │
│ + searchByName(string): vector<Animal*> │
│ + searchByType(string): vector<Animal*> │
│ + searchBySpecies(string): vector<Animal*>│
│ + sortByName(): void                    │
│ + sortByAge(): void                     │
│ + sortByType(): void                    │
│ + saveToFile(string): void              │
│ + loadFromFile(string): void            │
│ + getAnimalCount(): size_t              │
│ + isEmpty(): bool                       │
└─────────────────────────────────────────┘
```

### System Architecture Diagram

```
┌─────────────────┐    ┌─────────────────┐    ┌─────────────────┐
│   main.cpp      │───→│      Zoo        │───→│     Animal      │
│  (UI Interface) │    │  (Management)   │    │  (Base Class)   │
└─────────────────┘    └─────────────────┘    └─────────────────┘
                                                        ▲
                                                        │ Inherits
                                          ┌─────────────┼─────────────┐──────────┐
                                          │             │             │          │
                                    ┌──────────┐ ┌──────────┐ ┌──────────┐ ┌──────────┐
                                    │   Dog    │ │   Cat    │ │   Lion   │ │   Bird   │
                                    │(Concrete)│ │(Concrete)│ │(Concrete)│ │(Concrete)│
                                    └──────────┘ └──────────┘ └──────────┘ └──────────┘
```

### Data Flow Diagram

```
User Input
    ↓
┌─────────────┐
│ main.cpp    │ ← Menu Interface
│ (UI Layer)  │
└─────────────┘
    ↓
┌─────────────┐
│ Zoo Class   │ ← Business Logic Layer
│(Management) │   • Add/Remove Animals
└─────────────┘   • Search & Sort
    ↓               • File I/O
┌─────────────┐
│Animal Classes│ ← Data Layer
│(Dog,Cat,etc)│   • Store Animal Data
└─────────────┘   • Implement Behaviors
    ↓
┌─────────────┐
│ File System │ ← Persistence Layer
│(.csv files) │   • Save/Load Data
└─────────────┘
```

---

## 1. 🧬 **INHERITANCE** - "IS-A" Relationship

**Definition:** A mechanism where a new class (derived/child class) inherits properties and methods from an existing class (base/parent class).

### Where to find it in our code:

**Base Class (`include/Animal.h`):**
```cpp
class Animal {
protected:                          // ← Accessible by derived classes
    std::string name;
    int age;
    std::string type;
    std::string species;

public:
    Animal(const std::string& name, int age, const std::string& type, const std::string& species);
    virtual ~Animal() = default;    // ← Virtual destructor for proper cleanup
    
    // Virtual functions can be overridden by derived classes
    virtual void makeSound() const = 0;     // ← Pure virtual (must be implemented)
    virtual void displayInfo() const;       // ← Can be overridden
    virtual std::string getFileString() const;
    
    // Getters and setters
    std::string getName() const { return name; }
    int getAge() const { return age; }
    // ... more methods
};
```

**Derived Class Example (`include/Dog.h`):**
```cpp
class Dog : public Animal {         // ← INHERITANCE: Dog inherits from Animal
private:
    std::string breed;              // ← Dog-specific attribute

public:
    // Constructor calls parent constructor
    Dog(const std::string& name, int age, const std::string& breed);
    
    // Override virtual functions
    void makeSound() const override;        // ← Override pure virtual function
    void displayInfo() const override;     // ← Override virtual function
    std::string getFileString() const override;
    
    // Dog-specific methods
    std::string getBreed() const { return breed; }
};
```

**What Dog inherits from Animal:**
- ✅ All `protected` and `public` members: `name`, `age`, `type`, `species`
- ✅ All public methods: `getName()`, `getAge()`, `setName()`, etc.
- ✅ Constructor pattern (must call parent constructor)

---

## 2. 🎭 **POLYMORPHISM** - "Many Forms"

**Definition:** The ability of objects of different classes to be treated as objects of a common base class, while each maintains its own specific behavior.

### Where to find it in our code:

**1. Virtual Functions (`src/Dog.cpp`, `src/Cat.cpp`, etc.):**
```cpp
// Each animal makes a different sound - same function name, different behavior
void Dog::makeSound() const {
    std::cout << name << " says: Woof! Woof!" << std::endl;
}

void Cat::makeSound() const {
    std::cout << name << " says: Meow! Meow!" << std::endl;
}

void Lion::makeSound() const {
    std::cout << name << " says: ROAR! ROAR!" << std::endl;
}
```

**2. Runtime Polymorphism in Zoo Class (`src/Zoo.cpp`):**
```cpp
void Zoo::displayAnimalSounds() const {
    for (const auto& animal : animals) {        // ← animal is Animal* pointer
        animal->makeSound();                    // ← Calls correct derived class method
    }                                           //   (Dog::makeSound, Cat::makeSound, etc.)
}
```

**How it works:**
```cpp
std::vector<std::unique_ptr<Animal>> animals;   // ← Container of Animal pointers

// At runtime:
animals[0] = Dog object     → calls Dog::makeSound()      → "Woof! Woof!"
animals[1] = Cat object     → calls Cat::makeSound()      → "Meow! Meow!"  
animals[2] = Lion object    → calls Lion::makeSound()     → "ROAR! ROAR!"
```

---

## 3. 📦 **ENCAPSULATION** - "Data Hiding"

**Definition:** Bundling data and methods together within a class and controlling access to them using access specifiers.

### Where to find it in our code:

**Access Control Example (`include/Dog.h`):**
```cpp
class Dog : public Animal {
private:                           // ← ENCAPSULATION: Hidden from outside world
    std::string breed;             //   Only Dog class can access directly

public:                            // ← Public interface for controlled access
    Dog(const std::string& name, int age, const std::string& breed);
    
    // Controlled access through methods
    std::string getBreed() const { return breed; }           // ← Getter (read-only)
    void setBreed(const std::string& newBreed) { breed = newBreed; }  // ← Setter (controlled write)
};
```

**Benefits shown in our code:**
```cpp
// ❌ CANNOT do this (breed is private):
Dog myDog("Buddy", 3, "Golden Retriever");
// myDog.breed = "Poodle";  // ← Compilation error!

// ✅ CAN do this (using public interface):
myDog.setBreed("Poodle");           // ← Controlled access
std::string dogBreed = myDog.getBreed();  // ← Safe read access
```

**Data Protection Levels in Animal hierarchy:**
- `private`: Only the same class can access (e.g., `Dog::breed`)
- `protected`: Class and its derived classes can access (e.g., `Animal::name`)
- `public`: Anyone can access (e.g., `getName()` methods)

---

## 4. 🎨 **ABSTRACTION** - "Hide Complexity"

**Definition:** Hiding complex implementation details while showing only essential features to the user.

### Where to find it in our code:

**1. Abstract Base Class (`include/Animal.h`):**
```cpp
class Animal {
public:
    // Pure virtual function = abstract method
    virtual void makeSound() const = 0;     // ← ABSTRACTION: No implementation
                                           //   Forces derived classes to implement
    
    // Regular virtual function with default implementation
    virtual void displayInfo() const;       // ← Can be overridden but not required
};
```

**2. Interface Abstraction (`include/Zoo.h`):**
```cpp
class Zoo {
private:
    std::vector<std::unique_ptr<Animal>> animals;  // ← Hidden complex data structure

public:
    // Simple interface hides complex operations
    void addAnimal(std::unique_ptr<Animal> animal);     // ← Simple method name
    void displayAllAnimals() const;                     //   hides complex iteration
    std::vector<Animal*> searchByName(const std::string& name) const;  // ← Complex search
    void sortByName();                                  //   algorithms hidden
};
```

**3. User Interface Abstraction (`src/main.cpp`):**
```cpp
// User sees simple menu options:
void displayMenu() {
    std::cout << "1. Add new animal" << std::endl;        // ← Simple choices
    std::cout << "2. Display all animals" << std::endl;
    std::cout << "3. Search animals" << std::endl;
    // ...
}

// Behind the scenes: complex operations
switch (choice) {
    case 1: 
        addAnimalMenu(zoo);          // ← Hides complex object creation
        break;
    case 3:
        searchMenu(zoo);            // ← Hides complex search algorithms
        break;
}
```

---

## 🔍 **How OOP Concepts Work Together**

### Example: Adding and Playing with Animals

```cpp
// 1. ABSTRACTION: Simple interface to create animals
zoo.addAnimal(std::make_unique<Dog>("Buddy", 3, "Golden Retriever"));
zoo.addAnimal(std::make_unique<Cat>("Whiskers", 2, true));
zoo.addAnimal(std::make_unique<Lion>("Simba", 5, true));

// 2. ENCAPSULATION: Data is safely stored inside objects
// Cannot directly access animal.name, must use methods

// 3. INHERITANCE: All animals share common properties
// Each animal has name, age, type, species from Animal base class

// 4. POLYMORPHISM: Same method call, different behaviors
zoo.displayAnimalSounds();
// Output:
// Buddy says: Woof! Woof!     ← Dog's version of makeSound()
// Whiskers says: Meow! Meow!  ← Cat's version of makeSound()
// Simba says: ROAR! ROAR!     ← Lion's version of makeSound()
```

---

## 📋 **Summary Table**

| OOP Concept | Purpose | Where Found | Benefits |
|-------------|---------|-------------|----------|
| **Inheritance** | Code reuse, "IS-A" relationship | `Dog : public Animal` | Avoids code duplication, establishes relationships |
| **Polymorphism** | Same interface, different behaviors | Virtual functions, `animal->makeSound()` | Flexible code, runtime behavior selection |
| **Encapsulation** | Data protection, controlled access | `private:` members, getter/setter methods | Data safety, controlled modification |
| **Abstraction** | Hide complexity, essential features only | Pure virtual functions, simple interfaces | Easier to use, maintainable code |

---

## 🚀 **For Beginners: Key Takeaways**

1. **Inheritance** lets you create new classes based on existing ones (Dog inherits from Animal)
2. **Polymorphism** allows the same function call to do different things (all animals make sounds differently)
3. **Encapsulation** protects your data and provides controlled access (private variables, public methods)
4. **Abstraction** hides complex details and shows only what's necessary (simple menu hides complex operations)

**Real-world analogy:** Think of a car 🚗
- **Inheritance**: Sports car inherits from Car (has wheels, engine, etc.)
- **Polymorphism**: All cars can "start()" but electric vs gas engines start differently  
- **Encapsulation**: Engine internals are hidden, you use steering wheel/pedals to control
- **Abstraction**: You don't need to know how the engine works to drive

This Zoo Management System demonstrates all these concepts working together to create maintainable, extensible, and easy-to-use software!