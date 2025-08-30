#pragma once
#include "Animal.h"

class Cat : public Animal {
private:
    bool isIndoor;

public:
    Cat(const std::string& name, int age, bool isIndoor);
    
    void makeSound() const override;
    void displayInfo() const override;
    std::string getFileString() const override;
    
    bool getIsIndoor() const { return isIndoor; }
    void setIsIndoor(bool indoor) { isIndoor = indoor; }
};