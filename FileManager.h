#pragma once

#include <fstream>
#include <iomanip>
#include <vector>

#include "DataSourceInterface.h"
#include "FilesHelper.h"

class FileManager : public DataSourceInterface {

private:

    // Rewrite all clients in the file.
    static void rewriteClients() {

        std::ofstream out(CLIENT_FILE, std::ios::trunc);

        if (!out.is_open()) {
            return;
        }

        for (const auto& c : allClients) {

            out << c.getId() << '&'
                << Parser::escapeField(c.getName()) << '&'
                << Parser::escapeField(c.getPassword()) << '&'
                << std::fixed << std::setprecision(2)
                << c.getBalance() << '\n';
        }

        out.close();
    }

    // Rewrite employees or admins in the file.
    template <class T>
    static void rewriteStaff(
        const std::string& fileName,
        const std::vector<T>& list) {

        std::ofstream out(fileName, std::ios::trunc);

        if (!out.is_open()) {
            return;
        }

        for (const auto& e : list) {

            out << e.getId() << '&'
                << Parser::escapeField(e.getName()) << '&'
                << Parser::escapeField(e.getPassword()) << '&'
                //<< std::fixed << std::setprecision(2)
                << e.getSalary() << '\n';
        }

        out.close();
    }

public:

    // Add operations.
    void addClient(Client obj) override {
        FilesHelper::saveClient(obj);
    }

    void addEmployee(Employee obj) override
    {
        FilesHelper::saveEmployee(EMPLOYEE_FILE, EMPLOYEE_LAST, obj);
    }

    void addAdmin(Admin obj) override 
    {
        FilesHelper::saveEmployee(ADMIN_FILE, ADMIN_LAST, obj);  //Because Admin is an heir of Employee,
    }

    // Fetch operations.
    void fetchAllClients()
    {
        FilesHelper::fetchClients();
    }

    void fetchAllEmployees() 
    {
        FilesHelper::fetchEmployees();
    }

    void fetchAllAdmins()
    {
        FilesHelper::fetchAdmins();
    }

    std::vector<Client> getAllClients() override {
        fetchAllClients();
        return allClients;
    }

    std::vector<Employee> getAllEmployees() override {
        fetchAllEmployees();
        return allEmployees;
    }

    std::vector<Admin> getAllAdmins() override {
        fetchAllAdmins();
        return allAdmins;
    }

    // Remove all operations.
    void removeAllClients() override {

        FilesHelper::clearFile(CLIENT_FILE, CLIENT_LAST);
        allClients.clear();
    }

    void removeAllEmployees() override {

        FilesHelper::clearFile(EMPLOYEE_FILE, EMPLOYEE_LAST);
        allEmployees.clear();
    }

    void removeAllAdmins() override {

        FilesHelper::clearFile(ADMIN_FILE, ADMIN_LAST);
        allAdmins.clear();
    }

    // Update client.
    void UpdateClient(Client client) {

        FilesHelper::fetchClients();

        for (auto& c : allClients) {

            if (c.getId() == client.getId()) {
                c = client;
                rewriteClients();
                return;
            }
        }
    }

    // Update employee.
    void UpdateEmployee(Employee employee) {

        FilesHelper::fetchEmployees();

        for (auto& e : allEmployees) {

            if (e.getId() == employee.getId()) {
                e = employee;
                rewriteStaff(EMPLOYEE_FILE, allEmployees);
                return;
            }
        }
    }

    // Update admin.
    void UpdateAdmin(Admin admin) {

        FilesHelper::fetchAdmins();

        for (auto& a : allAdmins) {

            if (a.getId() == admin.getId()) {
                a = admin;
                rewriteStaff(ADMIN_FILE, allAdmins);
                return;
            }
        }
    }
};
