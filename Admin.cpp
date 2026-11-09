#include "Admin.h"
#include "Validation.h"
#include <iostream>

Admin::Admin(int id, const std::string& name,
    const std::string& password, double salary)
    : Employee(id, name, password, salary, 3, 20) {
}

// Admin names are limited to 3-20 characters.
bool Admin::setName(const std::string& newName) {
    return  Person::setNameWithLimits(newName, 3, 20);
}

void Admin::display() const {
    std::cout << "Admin Information \n";
    Person::display();   
    std::cout << "Salary: " << getSalary() << '\n';
}


