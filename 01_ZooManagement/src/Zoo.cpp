#include "../include/Zoo.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

void Zoo::addAnimal(std::unique_ptr<Animal> animal) {
    animals.push_back(std::move(animal));
    std::cout << "Animal added successfully!" << std::endl;
}

void Zoo::removeAnimal(const std::string& name) {
    auto it = std::find_if(animals.begin(), animals.end(),
        [&name](const std::unique_ptr<Animal>& animal) {
            return animal->getName() == name;
        });
    
    if (it != animals.end()) {
        std::cout << "Removing animal: " << (*it)->getName() << std::endl;
        animals.erase(it);
        std::cout << "Animal removed successfully!" << std::endl;
    } else {
        std::cout << "Animal with name '" << name << "' not found!" << std::endl;
    }
}

void Zoo::displayAllAnimals() const {
    if (animals.empty()) {
        std::cout << "No animals in the zoo." << std::endl;
        return;
    }
    
    std::cout << "\n=== Zoo Animals ===" << std::endl;
    for (const auto& animal : animals) {
        animal->displayInfo();
        std::cout << "---" << std::endl;
    }
}

void Zoo::displayAnimalSounds() const {
    if (animals.empty()) {
        std::cout << "No animals in the zoo." << std::endl;
        return;
    }
    
    std::cout << "\n=== Animal Sounds ===" << std::endl;
    for (const auto& animal : animals) {
        animal->makeSound();
    }
}

std::vector<Animal*> Zoo::searchByName(const std::string& name) const {
    std::vector<Animal*> results;
    for (const auto& animal : animals) {
        if (animal->getName().find(name) != std::string::npos) {
            results.push_back(animal.get());
        }
    }
    return results;
}

std::vector<Animal*> Zoo::searchByType(const std::string& type) const {
    std::vector<Animal*> results;
    for (const auto& animal : animals) {
        if (animal->getType() == type) {
            results.push_back(animal.get());
        }
    }
    return results;
}

std::vector<Animal*> Zoo::searchBySpecies(const std::string& species) const {
    std::vector<Animal*> results;
    for (const auto& animal : animals) {
        if (animal->getSpecies() == species) {
            results.push_back(animal.get());
        }
    }
    return results;
}

void Zoo::sortByName() {
    std::sort(animals.begin(), animals.end(),
        [](const std::unique_ptr<Animal>& a, const std::unique_ptr<Animal>& b) {
            return a->getName() < b->getName();
        });
    std::cout << "Animals sorted by name." << std::endl;
}

void Zoo::sortByAge() {
    std::sort(animals.begin(), animals.end(),
        [](const std::unique_ptr<Animal>& a, const std::unique_ptr<Animal>& b) {
            return a->getAge() < b->getAge();
        });
    std::cout << "Animals sorted by age." << std::endl;
}

void Zoo::sortByType() {
    std::sort(animals.begin(), animals.end(),
        [](const std::unique_ptr<Animal>& a, const std::unique_ptr<Animal>& b) {
            return a->getType() < b->getType();
        });
    std::cout << "Animals sorted by type." << std::endl;
}

void Zoo::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "Error: Could not open file for writing: " << filename << std::endl;
        return;
    }
    
    for (const auto& animal : animals) {
        file << animal->getFileString() << std::endl;
    }
    
    file.close();
    std::cout << "Zoo data saved to " << filename << " successfully!" << std::endl;
}

void Zoo::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Error: Could not open file for reading: " << filename << std::endl;
        return;
    }
    
    animals.clear();
    std::string line;
    
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string item;
        std::vector<std::string> tokens;
        
        while (std::getline(ss, item, ',')) {
            tokens.push_back(item);
        }
        
        if (tokens.size() < 4) continue;
        
        std::string type = tokens[0];
        std::string name = tokens[1];
        int age = std::stoi(tokens[2]);
        std::string species = tokens[3];
        
        if (species == "Dog" && tokens.size() >= 5) {
            animals.push_back(std::make_unique<Dog>(name, age, tokens[4]));
        } else if (species == "Cat" && tokens.size() >= 5) {
            bool isIndoor = (tokens[4] == "1");
            animals.push_back(std::make_unique<Cat>(name, age, isIndoor));
        } else if (species == "Lion" && tokens.size() >= 5) {
            bool isMale = (tokens[4] == "1");
            animals.push_back(std::make_unique<Lion>(name, age, isMale));
        } else if (type == "Bird" && tokens.size() >= 6) {
            bool canFly = (tokens[4] == "1");
            double wingspan = std::stod(tokens[5]);
            animals.push_back(std::make_unique<Bird>(name, age, species, canFly, wingspan));
        }
    }
    
    file.close();
    std::cout << "Zoo data loaded from " << filename << " successfully!" << std::endl;
    std::cout << "Loaded " << animals.size() << " animals." << std::endl;
}