#pragma once
#include "Animal.h"

class Dog : public Animal {
private:
    std::string breed;

public:
    Dog(const std::string& name, int age, const std::string& breed);
    
    void makeSound() const override;
    void displayInfo() const override;
    std::string getFileString() const override;
    
    std::string getBreed() const { return breed; }
    void setBreed(const std::string& newBreed) { breed = newBreed; }
};