#pragma once

#include "Employee.h"
#include <string>

class Admin : public Employee {
public:
    Admin(int id, const std::string& name,
        const std::string& password, double salary);

    bool setName(const std::string& name) override;
    void display() const override;
};
