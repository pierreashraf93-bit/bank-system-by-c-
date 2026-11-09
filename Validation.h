#pragma once

#include <string>

class Validation {
public:
    // Business rules in ONE place (no magic numbers anywhere else).
    static constexpr double MIN_BALANCE = 1500.0;
    static constexpr double MIN_SALARY = 5000.0;

    // Name: letters and spaces only, length between minLength and maxLength.
    static bool isValidName(const std::string& name,
        int minLength = 3, int maxLength = 40);

    // Password: 8-20 characters, no spaces (special characters allowed).
    static bool isValidPassword(const std::string& password);

    // Client balance must be >= MIN_BALANCE.
    static bool isValidBalance(double balance);

    // Employee/Admin salary must be >= MIN_SALARY.
    static bool isValidSalary(double salary);

    // Transaction amount must be a finite number greater than zero.
    static bool isValidAmount(double amount);
};
