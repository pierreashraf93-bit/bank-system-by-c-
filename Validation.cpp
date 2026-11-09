#include "Validation.h"
#include <cmath>

bool Validation::isValidName(const std::string& name,
    int minLength, int maxLength) {
    const int length = name.length();
    if (minLength < 0 || maxLength < minLength ||
        length < minLength || length > maxLength) {
        return false;
    }

    bool hasLetter = false;
    for (char ch : name) {
        const bool isLetter = (ch >= 'A' && ch <= 'Z') ||
            (ch >= 'a' && ch <= 'z');
        if (isLetter) {
            hasLetter = true;
        }
        else if (ch != ' ') {
            return false;           
        }
    }
    return hasLetter;               
}

bool Validation::isValidPassword(const std::string& password) {
    if (password.length() < 8 || password.length() > 20) {
        return false;
    }
    for (char ch : password) {
        if (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r') {
            return false;
        }
    }
    return true;
}

bool Validation::isValidBalance(double balance) {
    return balance >= MIN_BALANCE;
}

bool Validation::isValidSalary(double salary) {
    return salary >= MIN_SALARY;
}

bool Validation::isValidAmount(double amount) {
    return std::isfinite(amount) && amount > 0.0;
}
