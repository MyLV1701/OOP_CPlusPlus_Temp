#include "../include/Dog.h"

Dog::Dog(const std::string& name, int age, const std::string& breed)
    : Animal(name, age, "Mammal", "Dog"), breed(breed) {}

void Dog::makeSound() const {
    std::cout << name << " says: Woof! Woof!" << std::endl;
}

void Dog::displayInfo() const {
    Animal::displayInfo();
    std::cout << "Breed: " << breed << std::endl;
}

std::string Dog::getFileString() const {
    return Animal::getFileString() + "," + breed;
}