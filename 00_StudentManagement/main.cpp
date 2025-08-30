#include "StudentManager.h"
#include <iostream>
#include <limits>

void displayMenu() {
    std::cout << "\n========== Student Management System ==========\n";
    std::cout << "1. Add Student\n";
    std::cout << "2. Display All Students\n";
    std::cout << "3. Search Student by ID\n";
    std::cout << "4. Search Student by Name\n";
    std::cout << "5. Update Student Information\n";
    std::cout << "6. Delete Student\n";
    std::cout << "7. Sort Students by ID\n";
    std::cout << "8. Sort Students by Name\n";
    std::cout << "9. Save to File\n";
    std::cout << "10. Load from File\n";
    std::cout << "0. Exit\n";
    std::cout << "======================================\n";
    std::cout << "Please select an option: ";
}

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    StudentManager manager("students.txt");
    int choice;
    std::string name, grade;
    int id, age;
    
    std::cout << "Welcome to Student Management System!\n";
    
    while (true) {
        displayMenu();
        
        if (!(std::cin >> choice)) {
            clearInput();
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        clearInput();
        
        switch (choice) {
            case 1: {
                std::cout << "\n--- Add Student ---\n";
                std::cout << "Name: ";
                std::getline(std::cin, name);
                std::cout << "Age: ";
                std::cin >> age;
                clearInput();
                std::cout << "Grade: ";
                std::getline(std::cin, grade);
                
                manager.addStudent(name, age, grade);
                break;
            }
            
            case 2: {
                std::cout << "\n--- Student List ---\n";
                manager.displayAllStudents();
                break;
            }
            
            case 3: {
                std::cout << "\n--- Search Student by ID ---\n";
                std::cout << "Enter ID to search: ";
                std::cin >> id;
                clearInput();
                
                Student* student = manager.searchById(id);
                if (student != nullptr) {
                    std::cout << "Search Result:\n";
                    student->display();
                } else {
                    std::cout << "Student with ID " << id << " not found.\n";
                }
                break;
            }
            
            case 4: {
                std::cout << "\n--- Search Student by Name ---\n";
                std::cout << "Enter name to search (partial match): ";
                std::getline(std::cin, name);
                
                auto results = manager.searchByName(name);
                if (!results.empty()) {
                    std::cout << "Search Results (" << results.size() << " students):\n";
                    for (auto* student : results) {
                        student->display();
                    }
                } else {
                    std::cout << "No students found containing \"" << name << "\".\n";
                }
                break;
            }
            
            case 5: {
                std::cout << "\n--- Update Student Information ---\n";
                std::cout << "Enter ID to update: ";
                std::cin >> id;
                clearInput();
                
                Student* student = manager.searchById(id);
                if (student != nullptr) {
                    std::cout << "Current Information:\n";
                    student->display();
                    std::cout << "\nNew Name: ";
                    std::getline(std::cin, name);
                    std::cout << "New Age: ";
                    std::cin >> age;
                    clearInput();
                    std::cout << "New Grade: ";
                    std::getline(std::cin, grade);
                    
                    manager.updateStudent(id, name, age, grade);
                } else {
                    std::cout << "Student with ID " << id << " not found.\n";
                }
                break;
            }
            
            case 6: {
                std::cout << "\n--- Delete Student ---\n";
                std::cout << "Enter ID to delete: ";
                std::cin >> id;
                clearInput();
                
                Student* student = manager.searchById(id);
                if (student != nullptr) {
                    std::cout << "Student to delete:\n";
                    student->display();
                    std::cout << "Are you sure you want to delete? (y/N): ";
                    char confirm;
                    std::cin >> confirm;
                    clearInput();
                    
                    if (confirm == 'y' || confirm == 'Y') {
                        manager.deleteStudent(id);
                    } else {
                        std::cout << "Deletion cancelled.\n";
                    }
                } else {
                    std::cout << "Student with ID " << id << " not found.\n";
                }
                break;
            }
            
            case 7: {
                std::cout << "\n--- Sort by ID ---\n";
                manager.sortById();
                manager.displayAllStudents();
                break;
            }
            
            case 8: {
                std::cout << "\n--- Sort by Name ---\n";
                manager.sortByName();
                manager.displayAllStudents();
                break;
            }
            
            case 9: {
                std::cout << "\n--- Save to File ---\n";
                if (manager.saveToFile()) {
                    std::cout << "Save completed successfully.\n";
                } else {
                    std::cout << "Save failed.\n";
                }
                break;
            }
            
            case 10: {
                std::cout << "\n--- Load from File ---\n";
                if (manager.loadFromFile()) {
                    std::cout << "Load completed successfully.\n";
                } else {
                    std::cout << "Load failed.\n";
                }
                break;
            }
            
            case 0: {
                std::cout << "\nAuto-saving...\n";
                manager.saveToFile();
                std::cout << "Thank you for using Student Management System!\n";
                return 0;
            }
            
            default: {
                std::cout << "Invalid selection. Please enter a number between 0-10.\n";
                break;
            }
        }
    }
    
    return 0;
}