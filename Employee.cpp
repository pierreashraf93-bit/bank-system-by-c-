#include "Employee.h"
#include "Validation.h"
#include <iostream>

Employee::Employee(int id, const std::string& name,
    const std::string& password, double initialSalary)
    : Employee(id, name, password, initialSalary, 3, 40) {
}

Employee::Employee(int id, const std::string& name,
    const std::string& password, double initialSalary,
    int minNameLength, int maxNameLength)
    : Person(id, name, password, minNameLength, maxNameLength),
    salary(Validation::MIN_SALARY) {
    setSalary(initialSalary);
}

bool Employee::setSalary(double newSalary) {
    if (Validation::isValidSalary(newSalary)) {
        salary = newSalary;
        return true;
    }
    std::cout << "Invalid salary. Minimum salary is "
        << Validation::MIN_SALARY << ".\n";
    return false;
}

double Employee::getSalary() const {
    return salary;
}

void Employee::display() const {
    std::cout << "Employee Information \n";
    Person::display();
    std::cout << "Salary: " << salary << '\n';
}
