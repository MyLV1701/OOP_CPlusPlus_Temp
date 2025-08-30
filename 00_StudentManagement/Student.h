#ifndef STUDENT_H
#define STUDENT_H

#include <string>

class Student {
private:
    int id;
    std::string name;
    int age;
    std::string grade;

public:
    Student();
    Student(int id, const std::string& name, int age, const std::string& grade);
    
    int getId() const;
    std::string getName() const;
    int getAge() const;
    std::string getGrade() const;
    
    void setId(int id);
    void setName(const std::string& name);
    void setAge(int age);
    void setGrade(const std::string& grade);
    
    void display() const;
    std::string toString() const;
    void fromString(const std::string& data);
};

#endif