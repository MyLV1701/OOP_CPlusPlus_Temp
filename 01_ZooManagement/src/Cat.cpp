#include "../include/Cat.h"

Cat::Cat(const std::string& name, int age, bool isIndoor)
    : Animal(name, age, "Mammal", "Cat"), isIndoor(isIndoor) {}

void Cat::makeSound() const {
    std::cout << name << " says: Meow! Meow!" << std::endl;
}

void Cat::displayInfo() const {
    Animal::displayInfo();
    std::cout << "Indoor cat: " << (isIndoor ? "Yes" : "No") << std::endl;
}

std::string Cat::getFileString() const {
    return Animal::getFileString() + "," + (isIndoor ? "1" : "0");
}