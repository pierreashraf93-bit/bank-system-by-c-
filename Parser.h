
#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <cmath>
#include "Client.h"
#include "Employee.h"
#include "Admin.h"
#include "Validation.h"

class Parser {
public:

    
    static std::vector<std::string> split(std::string line) {

        std::vector<std::string> parts;
        std::string token;

        for (size_t i = 0; i < line.length(); i++) {

            if (line[i] == '\\') {

                if (i + 1 < line.length() &&
                    (line[i + 1] == '&' || line[i + 1] == '\\')) {

                    token += line[i + 1];
                    i++;
                }
                else {
                    token += line[i];
                }
            }
            else if (line[i] == '&') {
                parts.push_back(token);
                token.clear();
            }
            else {
                token += line[i];
            }
        }

        parts.push_back(token);

        return parts;
    }

    // Escape special characters before saving a field.
    static std::string escapeField(const std::string& field) {

        std::string result;

        for (char ch : field) {

            if (ch == '&' || ch == '\\') {
                result += '\\';
            }

            result += ch;
        }

        return result;
    }

    // Convert string to integer safely.
    static bool parseId(const std::string& value, int& id) {

        try {
            size_t pos = 0;
            id = std::stoi(value, &pos);

            return pos == value.length() && id > 0;
        }
        catch (...) {
            return false;
        }
    }

    // Convert string to double safely.
    static bool parseDouble(const std::string& value, double& number) {

        try {
            size_t pos = 0;
            number = std::stod(value, &pos);

            return pos == value.length() && std::isfinite(number);
        }
        catch (...) {
            return false;
        }
    }

    // Parse a line into Client object.
    static Client parseToClient(std::string line) {

        std::vector<std::string> fields = split(line);

        if (fields.size() != 4) {
            return Client(0, "Invalid", "invalid00",
                Validation::MIN_BALANCE);
        }

        int id;
        double balance;

        if (!parseId(fields[0], id) ||
            !parseDouble(fields[3], balance) ||
            !Validation::isValidName(fields[1], 3, 40) ||
            !Validation::isValidPassword(fields[2]) ||
            !Validation::isValidBalance(balance)) {

            return Client(0, "Invalid", "invalid00",
                Validation::MIN_BALANCE);
        }

        return Client(id, fields[1], fields[2], balance);
    }

    // Parse a line into Employee object.
    static Employee parseToEmployee(std::string line) {

        std::vector<std::string> fields = split(line);

        if (fields.size() != 4) {
            return Employee(0, "Invalid", "invalid00",
                Validation::MIN_SALARY);
        }

        int id;
        double salary;

        if (!parseId(fields[0], id) ||
            !parseDouble(fields[3], salary) ||
            !Validation::isValidName(fields[1], 3, 40) ||
            !Validation::isValidPassword(fields[2]) ||
            !Validation::isValidSalary(salary)) {

            return Employee(0, "Invalid", "invalid00",
                Validation::MIN_SALARY);
        }

        return Employee(id, fields[1], fields[2], salary);
    }

    // Parse a line into Admin object.
    static Admin parseToAdmin(std::string line) {

        std::vector<std::string> fields = split(line);

        if (fields.size() != 4) {
            return Admin(0, "Invalid", "invalid00",
                Validation::MIN_SALARY);
        }

        int id;
        double salary;

        if (!parseId(fields[0], id) ||
            !parseDouble(fields[3], salary) ||
            !Validation::isValidName(fields[1], 3, 20) ||
            !Validation::isValidPassword(fields[2]) ||
            !Validation::isValidSalary(salary)) {

            return Admin(0, "Invalid", "invalid00",
                Validation::MIN_SALARY);
        }

        return Admin(id, fields[1], fields[2], salary);
    }
};
