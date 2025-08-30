#ifndef STUDENTMANAGER_H
#define STUDENTMANAGER_H

#include "Student.h"
#include <vector>
#include <string>

class StudentManager {
private:
    std::vector<Student> students;
    int nextId;
    std::string filename;

public:
    StudentManager();
    StudentManager(const std::string& filename);
    
    void addStudent(const std::string& name, int age, const std::string& grade);
    void displayAllStudents() const;
    Student* searchById(int id);
    std::vector<Student*> searchByName(const std::string& name);
    bool updateStudent(int id, const std::string& name, int age, const std::string& grade);
    bool deleteStudent(int id);
    void sortById();
    void sortByName();
    
    bool saveToFile() const;
    bool loadFromFile();
    
    bool isEmpty() const;
    int getStudentCount() const;
    
private:
    int generateNextId();
};

#endif