#include "Person.h"
#include "Validation.h"
#include <iostream>

Person::Person(int initialId, const std::string& initialName,
    const std::string& initialPassword)
    : Person(initialId, initialName, initialPassword, 3, 40) {
}

Person::Person(int initialId, const std::string& initialName,
    const std::string& initialPassword,
    int minNameLength, int maxNameLength)
    : id(initialId), name(), password() {
    setNameWithLimits(initialName, minNameLength, maxNameLength);
    setPassword(initialPassword);
}

void Person::setId(int newId) {
    id = newId;
}

bool Person::setNameWithLimits(const std::string& newName,
    int minLength, int maxLength) {
    if (Validation::isValidName(newName, minLength, maxLength)) {
        name = newName;
        return true;
    }
    std::cout << "Invalid name. Use letters and spaces only, length "
        << minLength << "-" << maxLength << ".\n";
    return false;
}

bool Person::setName(const std::string& newName) {
    return setNameWithLimits(newName, 3, 40);
}

bool Person::setPassword(const std::string& newPassword) {
    if (Validation::isValidPassword(newPassword)) {
        password = newPassword;
        return true;
    }
    std::cout << "Invalid password. Length must be 8-20 with no spaces.\n";
    return false;
}

int Person::getId() const {
    return id;
}

const std::string& Person::getName() const {
    return name;
}

const std::string& Person::getPassword() const {
    return password;
}

void Person::display() const {
    std::cout << "ID: " << id << '\n';
    std::cout << "Name: " << name << '\n';
    // Password is intentionally not displayed.
}
