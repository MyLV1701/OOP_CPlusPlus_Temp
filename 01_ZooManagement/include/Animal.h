#pragma once
#include <string>
#include <iostream>
#include <fstream>

class Animal {
protected:
    std::string name;
    int age;
    std::string type;
    std::string species;

public:
    Animal(const std::string& name, int age, const std::string& type, const std::string& species);
    virtual ~Animal() = default;
    
    virtual void makeSound() const = 0;
    virtual void displayInfo() const;
    virtual std::string getFileString() const;
    
    std::string getName() const { return name; }
    int getAge() const { return age; }
    std::string getType() const { return type; }
    std::string getSpecies() const { return species; }
    
    void setName(const std::string& newName) { name = newName; }
    void setAge(int newAge) { age = newAge; }
};