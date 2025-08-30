#include "../include/Animal.h"

Animal::Animal(const std::string& name, int age, const std::string& type, const std::string& species)
    : name(name), age(age), type(type), species(species) {}

void Animal::displayInfo() const {
    std::cout << "Name: " << name << ", Age: " << age 
              << ", Type: " << type << ", Species: " << species << std::endl;
}

std::string Animal::getFileString() const {
    return type + "," + name + "," + std::to_string(age) + "," + species;
}