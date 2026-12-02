
#pragma once

#include <fstream>
#include <iomanip>
#include <string>

#include "Parser.h"
#include "storage.h"

// File names
inline const std::string CLIENT_FILE = "Clients.txt";
inline const std::string EMPLOYEE_FILE = "Employee.txt";
inline const std::string ADMIN_FILE = "Admin.txt";

inline const std::string CLIENT_LAST = "LastClientId.txt";
inline const std::string EMPLOYEE_LAST = "LastEmployeeId.txt";
inline const std::string ADMIN_LAST = "LastAdminId.txt";

class FilesHelper {
private:

    static std::string cleanLine(std::string line) {

        while (!line.empty() &&(line.back() == '\r' || line.back() == '\n')) 
        {
            line.pop_back();
        }

        return line;
    }

public:

    // Create files if they don't exist
    static void createFiles() {

        std::ofstream clients(CLIENT_FILE, std::ios::app);
        std::ofstream employees(EMPLOYEE_FILE, std::ios::app);
        std::ofstream admins(ADMIN_FILE, std::ios::app);

        std::ofstream clientLast(CLIENT_LAST, std::ios::app);
        std::ofstream employeeLast(EMPLOYEE_LAST, std::ios::app);
        std::ofstream adminLast(ADMIN_LAST, std::ios::app);
    }

    // Save the last used ID
    static void saveLast(std::string fileName, int id) {

        std::ofstream out(fileName, std::ios::trunc);

        if (out.is_open()) {
            out << id;
            out.close();
        }
    }

    // Get the last used ID
    static int getLast(std::string fileName) {

        std::ifstream in(fileName);

        int id = 0;

        if (in.is_open()) {
            in >> id;
            in.close();
        }

        return id;
    }

    // Save a new client
    static void saveClient(Client c) {

        std::ofstream out(CLIENT_FILE, std::ios::app);

        if (!out.is_open())
            return;

        out << c.getId() << '&'   // last+1
            << Parser::escapeField(c.getName()) << '&'
            << Parser::escapeField(c.getPassword()) << '&'
          //  << std::fixed << std::setprecision(2)
            << c.getBalance() << '\n';

        out.close();

        if (out)
            saveLast(CLIENT_LAST, c.getId()); // +1
    }

    // Save an employee or admin
    static void saveEmployee(
        std::string fileName,
        std::string lastIdFile,
        Employee e) {

        std::ofstream out(fileName, std::ios::app);

        if (!out.is_open())
            return;

        out << e.getId() << '&'
            << Parser::escapeField(e.getName()) << '&'
            << Parser::escapeField(e.getPassword()) << '&'
            << std::fixed << std::setprecision(2)
            << e.getSalary() << '\n';

        out.close();

        if (out)
            saveLast(lastIdFile, e.getId());
    }

    // Read all clients
    static void fetchClients() {

        allClients.clear();

        std::ifstream in(CLIENT_FILE);

        if (!in.is_open())
            return;

        std::string line;

        while (std::getline(in, line)) {

            line = cleanLine(line);

            if (line.empty())
                continue;

            Client c = Parser::parseToClient(line);

            if (c.getId() > 0)
                allClients.push_back(c);
        }

        in.close();
    }

    // Read all employees
    static void fetchEmployees() {

        allEmployees.clear();

        std::ifstream in(EMPLOYEE_FILE);

        if (!in.is_open())
            return;

        std::string line;

        while (std::getline(in, line)) {

            line = cleanLine(line);

            if (line.empty())
                continue;

            Employee e = Parser::parseToEmployee(line);

            if (e.getId() > 0)
                allEmployees.push_back(e);
        }

        in.close();
    }

    // Read all admins
    static void fetchAdmins() {

        allAdmins.clear();

        std::ifstream in(ADMIN_FILE);

        if (!in.is_open())
            return;

        std::string line;

        while (std::getline(in, line)) {

            line = cleanLine(line);

            if (line.empty())
                continue;

            Admin a = Parser::parseToAdmin(line);

            if (a.getId() > 0)
                allAdmins.push_back(a);
        }

        in.close();
    }

    // Delete all records from a file
    static void clearFile(
        std::string fileName,
        std::string lastIdFile) {

        std::ofstream out(fileName, std::ios::trunc);

        if (out.is_open()) {
            out.close();
            saveLast(lastIdFile, 0);
        }
    }
};
