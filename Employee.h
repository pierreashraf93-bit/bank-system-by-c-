#pragma once

#include "Person.h"
#include <string>

class Employee : public Person {
private:
    double salary;

protected:
    // Used by Admin to apply its own name-length rule (3-20).
    Employee(int id, const std::string& name, const std::string& password,
        double salary, int minNameLength, int maxNameLength);

public:
    Employee(int id, const std::string& name,
        const std::string& password, double salary);

    bool setSalary(double salary);
    double getSalary() const;

    void display() const override;
};
