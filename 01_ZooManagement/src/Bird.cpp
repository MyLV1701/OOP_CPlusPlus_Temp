#include "../include/Bird.h"
#include <iomanip>

Bird::Bird(const std::string& name, int age, const std::string& species, bool canFly, double wingspan)
    : Animal(name, age, "Bird", species), canFly(canFly), wingspan(wingspan) {}

void Bird::makeSound() const {
    std::cout << name << " says: Tweet! Tweet!" << std::endl;
}

void Bird::displayInfo() const {
    Animal::displayInfo();
    std::cout << "Can fly: " << (canFly ? "Yes" : "No") 
              << ", Wingspan: " << std::fixed << std::setprecision(1) << wingspan << " cm" << std::endl;
}

std::string Bird::getFileString() const {
    return Animal::getFileString() + "," + (canFly ? "1" : "0") + "," + std::to_string(wingspan);
}