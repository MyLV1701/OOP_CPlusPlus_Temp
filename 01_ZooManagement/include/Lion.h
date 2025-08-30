#pragma once
#include "Animal.h"

class Lion : public Animal {
private:
    bool isMale;

public:
    Lion(const std::string& name, int age, bool isMale);
    
    void makeSound() const override;
    void displayInfo() const override;
    std::string getFileString() const override;
    
    bool getIsMale() const { return isMale; }
    void setIsMale(bool male) { isMale = male; }
};