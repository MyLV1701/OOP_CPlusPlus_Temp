#include "../include/Zoo.h"
#include <iostream>
#include <string>
#include <limits>

void clearScreen() {
    system("cls");
}

void displayMenu() {
    std::cout << "\n=== Zoo Management System ===" << std::endl;
    std::cout << "1. Add new animal" << std::endl;
    std::cout << "2. Display all animals" << std::endl;
    std::cout << "3. Search animals" << std::endl;
    std::cout << "4. Remove animal" << std::endl;
    std::cout << "5. Display animal sounds" << std::endl;
    std::cout << "6. Sort animals" << std::endl;
    std::cout << "7. Save to file" << std::endl;
    std::cout << "8. Load from file" << std::endl;
    std::cout << "9. Exit" << std::endl;
    std::cout << "Choose an option (1-9): ";
}

void addAnimalMenu(Zoo& zoo) {
    std::cout << "\n=== Add New Animal ===" << std::endl;
    std::cout << "1. Dog" << std::endl;
    std::cout << "2. Cat" << std::endl;
    std::cout << "3. Lion" << std::endl;
    std::cout << "4. Bird" << std::endl;
    std::cout << "Choose animal type (1-4): ";
    
    int choice;
    std::cin >> choice;
    std::cin.ignore();
    
    std::string name;
    int age;
    
    std::cout << "Enter animal name: ";
    std::getline(std::cin, name);
    std::cout << "Enter animal age: ";
    std::cin >> age;
    std::cin.ignore();
    
    switch (choice) {
        case 1: {
            std::string breed;
            std::cout << "Enter dog breed: ";
            std::getline(std::cin, breed);
            zoo.addAnimal(std::make_unique<Dog>(name, age, breed));
            break;
        }
        case 2: {
            char indoor;
            std::cout << "Is it an indoor cat? (y/n): ";
            std::cin >> indoor;
            bool isIndoor = (indoor == 'y' || indoor == 'Y');
            zoo.addAnimal(std::make_unique<Cat>(name, age, isIndoor));
            break;
        }
        case 3: {
            char gender;
            std::cout << "Is it male? (y/n): ";
            std::cin >> gender;
            bool isMale = (gender == 'y' || gender == 'Y');
            zoo.addAnimal(std::make_unique<Lion>(name, age, isMale));
            break;
        }
        case 4: {
            std::string species;
            char fly;
            double wingspan;
            std::cin.ignore();
            std::cout << "Enter bird species: ";
            std::getline(std::cin, species);
            std::cout << "Can it fly? (y/n): ";
            std::cin >> fly;
            bool canFly = (fly == 'y' || fly == 'Y');
            std::cout << "Enter wingspan (cm): ";
            std::cin >> wingspan;
            zoo.addAnimal(std::make_unique<Bird>(name, age, species, canFly, wingspan));
            break;
        }
        default:
            std::cout << "Invalid choice!" << std::endl;
            break;
    }
}

void searchMenu(Zoo& zoo) {
    std::cout << "\n=== Search Animals ===" << std::endl;
    std::cout << "1. Search by name" << std::endl;
    std::cout << "2. Search by type" << std::endl;
    std::cout << "3. Search by species" << std::endl;
    std::cout << "Choose search type (1-3): ";
    
    int choice;
    std::cin >> choice;
    std::cin.ignore();
    
    std::string searchTerm;
    std::vector<Animal*> results;
    
    switch (choice) {
        case 1:
            std::cout << "Enter name to search: ";
            std::getline(std::cin, searchTerm);
            results = zoo.searchByName(searchTerm);
            break;
        case 2:
            std::cout << "Enter type (Mammal/Bird): ";
            std::getline(std::cin, searchTerm);
            results = zoo.searchByType(searchTerm);
            break;
        case 3:
            std::cout << "Enter species (Dog/Cat/Lion/etc.): ";
            std::getline(std::cin, searchTerm);
            results = zoo.searchBySpecies(searchTerm);
            break;
        default:
            std::cout << "Invalid choice!" << std::endl;
            return;
    }
    
    if (results.empty()) {
        std::cout << "No animals found matching your search." << std::endl;
    } else {
        std::cout << "\n=== Search Results ===" << std::endl;
        for (const auto& animal : results) {
            animal->displayInfo();
            std::cout << "---" << std::endl;
        }
    }
}

void sortMenu(Zoo& zoo) {
    std::cout << "\n=== Sort Animals ===" << std::endl;
    std::cout << "1. Sort by name" << std::endl;
    std::cout << "2. Sort by age" << std::endl;
    std::cout << "3. Sort by type" << std::endl;
    std::cout << "Choose sort option (1-3): ";
    
    int choice;
    std::cin >> choice;
    
    switch (choice) {
        case 1:
            zoo.sortByName();
            break;
        case 2:
            zoo.sortByAge();
            break;
        case 3:
            zoo.sortByType();
            break;
        default:
            std::cout << "Invalid choice!" << std::endl;
            break;
    }
}

void fileMenu(Zoo& zoo) {
    std::cout << "\n=== File Operations ===" << std::endl;
    std::cout << "1. Save to file" << std::endl;
    std::cout << "2. Load from file" << std::endl;
    std::cout << "Choose option (1-2): ";
    
    int choice;
    std::cin >> choice;
    std::cin.ignore();
    
    std::string filename;
    std::cout << "Enter filename: ";
    std::getline(std::cin, filename);
    
    switch (choice) {
        case 1:
            zoo.saveToFile(filename);
            break;
        case 2:
            zoo.loadFromFile(filename);
            break;
        default:
            std::cout << "Invalid choice!" << std::endl;
            break;
    }
}

int main() {
    Zoo zoo;
    int choice;
    
    std::cout << "Welcome to the Zoo Management System!" << std::endl;
    
    while (true) {
        displayMenu();
        std::cin >> choice;
        std::cin.ignore();
        
        switch (choice) {
            case 1:
                addAnimalMenu(zoo);
                break;
            case 2:
                zoo.displayAllAnimals();
                break;
            case 3:
                searchMenu(zoo);
                break;
            case 4: {
                std::string name;
                std::cout << "Enter name of animal to remove: ";
                std::getline(std::cin, name);
                zoo.removeAnimal(name);
                break;
            }
            case 5:
                zoo.displayAnimalSounds();
                break;
            case 6:
                sortMenu(zoo);
                break;
            case 7: {
                std::string filename;
                std::cout << "Enter filename to save: ";
                std::getline(std::cin, filename);
                zoo.saveToFile(filename);
                break;
            }
            case 8: {
                std::string filename;
                std::cout << "Enter filename to load: ";
                std::getline(std::cin, filename);
                zoo.loadFromFile(filename);
                break;
            }
            case 9:
                std::cout << "Thank you for using Zoo Management System!" << std::endl;
                return 0;
            default:
                std::cout << "Invalid choice! Please try again." << std::endl;
                break;
        }
        
        std::cout << "\nPress Enter to continue...";
        std::cin.get();
    }
    
    return 0;
}