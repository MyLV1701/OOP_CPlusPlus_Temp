#include "StudentManager.h"
#include <iostream>
#include <fstream>
#include <algorithm>

StudentManager::StudentManager() : nextId(1), filename("students.txt") {}

StudentManager::StudentManager(const std::string& filename) : nextId(1), filename(filename) {
    loadFromFile();
}

void StudentManager::addStudent(const std::string& name, int age, const std::string& grade) {
    int id = generateNextId();
    students.push_back(Student(id, name, age, grade));
    std::cout << "Student added successfully. ID: " << id << std::endl;
}

void StudentManager::displayAllStudents() const {
    if (students.empty()) {
        std::cout << "No students registered." << std::endl;
        return;
    }
    
    std::cout << "\n=== Student List ===" << std::endl;
    for (const auto& student : students) {
        student.display();
    }
    std::cout << "Total: " << students.size() << " students" << std::endl;
}

Student* StudentManager::searchById(int id) {
    for (auto& student : students) {
        if (student.getId() == id) {
            return &student;
        }
    }
    return nullptr;
}

std::vector<Student*> StudentManager::searchByName(const std::string& name) {
    std::vector<Student*> results;
    for (auto& student : students) {
        if (student.getName().find(name) != std::string::npos) {
            results.push_back(&student);
        }
    }
    return results;
}

bool StudentManager::updateStudent(int id, const std::string& name, int age, const std::string& grade) {
    Student* student = searchById(id);
    if (student != nullptr) {
        student->setName(name);
        student->setAge(age);
        student->setGrade(grade);
        std::cout << "Student information updated successfully." << std::endl;
        return true;
    }
    std::cout << "Student with ID " << id << " not found." << std::endl;
    return false;
}

bool StudentManager::deleteStudent(int id) {
    auto it = std::find_if(students.begin(), students.end(),
                          [id](const Student& s) { return s.getId() == id; });
    
    if (it != students.end()) {
        students.erase(it);
        std::cout << "Student deleted successfully. ID: " << id << std::endl;
        return true;
    }
    std::cout << "Student with ID " << id << " not found." << std::endl;
    return false;
}

void StudentManager::sortById() {
    std::sort(students.begin(), students.end(),
              [](const Student& a, const Student& b) { return a.getId() < b.getId(); });
    std::cout << "Students sorted by ID." << std::endl;
}

void StudentManager::sortByName() {
    std::sort(students.begin(), students.end(),
              [](const Student& a, const Student& b) { return a.getName() < b.getName(); });
    std::cout << "Students sorted by name." << std::endl;
}

bool StudentManager::saveToFile() const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "Failed to save to file." << std::endl;
        return false;
    }
    
    for (const auto& student : students) {
        file << student.toString() << std::endl;
    }
    
    file.close();
    std::cout << "Data saved to file: " << filename << std::endl;
    return true;
}

bool StudentManager::loadFromFile() {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    students.clear();
    std::string line;
    int maxId = 0;
    
    while (std::getline(file, line)) {
        if (!line.empty()) {
            Student student;
            student.fromString(line);
            students.push_back(student);
            if (student.getId() > maxId) {
                maxId = student.getId();
            }
        }
    }
    
    nextId = maxId + 1;
    file.close();
    
    if (!students.empty()) {
        std::cout << "Data loaded from file: " << filename << std::endl;
        std::cout << "Number of students loaded: " << students.size() << std::endl;
    }
    return true;
}

bool StudentManager::isEmpty() const {
    return students.empty();
}

int StudentManager::getStudentCount() const {
    return students.size();
}

int StudentManager::generateNextId() {
    return nextId++;
}