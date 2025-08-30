#include "Student.h"
#include <iostream>
#include <sstream>

Student::Student() : id(0), name(""), age(0), grade("") {}

Student::Student(int id, const std::string& name, int age, const std::string& grade) 
    : id(id), name(name), age(age), grade(grade) {}

int Student::getId() const { return id; }
std::string Student::getName() const { return name; }
int Student::getAge() const { return age; }
std::string Student::getGrade() const { return grade; }

void Student::setId(int id) { this->id = id; }
void Student::setName(const std::string& name) { this->name = name; }
void Student::setAge(int age) { this->age = age; }
void Student::setGrade(const std::string& grade) { this->grade = grade; }

void Student::display() const {
    std::cout << "ID: " << id << ", Name: " << name 
              << ", Age: " << age << ", Grade: " << grade << std::endl;
}

std::string Student::toString() const {
    std::stringstream ss;
    ss << id << "," << name << "," << age << "," << grade;
    return ss.str();
}

void Student::fromString(const std::string& data) {
    std::stringstream ss(data);
    std::string item;
    
    if (std::getline(ss, item, ',')) {
        id = std::stoi(item);
    }
    if (std::getline(ss, item, ',')) {
        name = item;
    }
    if (std::getline(ss, item, ',')) {
        age = std::stoi(item);
    }
    if (std::getline(ss, item, ',')) {
        grade = item;
    }
}