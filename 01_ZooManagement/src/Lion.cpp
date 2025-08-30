#include "../include/Lion.h"

Lion::Lion(const std::string& name, int age, bool isMale)
    : Animal(name, age, "Mammal", "Lion"), isMale(isMale) {}

void Lion::makeSound() const {
    std::cout << name << " says: ROAR! ROAR!" << std::endl;
}

void Lion::displayInfo() const {
    Animal::displayInfo();
    std::cout << "Gender: " << (isMale ? "Male" : "Female") << std::endl;
}

std::string Lion::getFileString() const {
    return Animal::getFileString() + "," + (isMale ? "1" : "0");
}