#pragma once
#include "Animal.h"

class Bird : public Animal {
private:
    bool canFly;
    double wingspan;

public:
    Bird(const std::string& name, int age, const std::string& species, bool canFly, double wingspan);
    
    void makeSound() const override;
    void displayInfo() const override;
    std::string getFileString() const override;
    
    bool getCanFly() const { return canFly; }
    double getWingspan() const { return wingspan; }
    void setCanFly(bool fly) { canFly = fly; }
    void setWingspan(double span) { wingspan = span; }
};