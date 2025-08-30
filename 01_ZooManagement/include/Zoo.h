#pragma once
#include "Animal.h"
#include "Dog.h"
#include "Cat.h"
#include "Lion.h"
#include "Bird.h"
#include <vector>
#include <memory>
#include <algorithm>
#include <string>

class Zoo {
private:
    std::vector<std::unique_ptr<Animal>> animals;

public:
    Zoo() = default;
    ~Zoo() = default;
    
    void addAnimal(std::unique_ptr<Animal> animal);
    void removeAnimal(const std::string& name);
    void displayAllAnimals() const;
    void displayAnimalSounds() const;
    
    std::vector<Animal*> searchByName(const std::string& name) const;
    std::vector<Animal*> searchByType(const std::string& type) const;
    std::vector<Animal*> searchBySpecies(const std::string& species) const;
    
    void sortByName();
    void sortByAge();
    void sortByType();
    
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
    
    size_t getAnimalCount() const { return animals.size(); }
    bool isEmpty() const { return animals.empty(); }
};