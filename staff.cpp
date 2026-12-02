
#include <iostream>
#include <string>

#include "Employee.h"
#include "Admin.h"
#include "storage.h"
#include "FileManager.h"
#include "FilesHelper.h"
#include "Validation.h"

using namespace std;


// Employee: Client Management 

// Add a new client
void Employee::addClient(Client& client) {

    // Validate client information
    if (!Validation::isValidName(client.getName(), 3, 40) ||
        !Validation::isValidPassword(client.getPassword()) ||
        !Validation::isValidBalance(client.getBalance())) {

        cout << "Invalid client data.\n";
        return;
    }

    // Generate a new ID
    int newId = FilesHelper::getLast(CLIENT_LAST) + 1;

    client.setId(newId);

    if (client.getId() != newId) {
        cout << "Failed to assign client ID.\n";
        return;
    }

    // Save client to file
    FileManager fm;
    fm.addClient(client);

    // Check if the client was saved
    FilesHelper::fetchClients();

    for (const auto& c : allClients) {
        if (c.getId() == newId) {
            cout << "Client added successfully.\n";
            return;
        }
    }

    cout << "Failed to save client.\n";
}


// Search for a client using ID
Client* Employee::searchClient(int id) {

    FilesHelper::fetchClients();

    for (auto& client : allClients) {

        if (client.getId() == id) {
            return &client;
        }
    }

    return nullptr;
}


// Display all clients
void Employee::listClient() {

    FilesHelper::fetchClients();

    if (allClients.empty()) {
        cout << "No clients found.\n";
        return;
    }

    cout << "\nClients List \n";

    for (const auto& client : allClients) {
        client.display();
        cout << "----------------------\n";
    }
}


// Edit client information
void Employee::editClient(int id, string name,
    string password, double balance) {

    Client* client = searchClient(id);

    if (client == nullptr) {
        cout << "Client not found.\n";
        return;
    }

    // Validate new information
    if (!Validation::isValidName(name, 3, 40) ||
        !Validation::isValidPassword(password) ||
        !Validation::isValidBalance(balance)) {

        cout << "Invalid client data.\n";
        return;
    }

    // Work on a copy to protect the original data
    Client updatedClient = *client;

    if (!updatedClient.setName(name) ||
        !updatedClient.setPassword(password) ||
        !updatedClient.setBalance(balance)) {

        cout << "Failed to update client data.\n";
        return;
    }

    // Save the updated client
    FileManager fm;
    fm.UpdateClient(updatedClient);

    cout << "Client updated successfully.\n";
}



// Admin: Employee Management 

// Add a new employee
void Admin::addEmployee(Employee& employee) {

    // Validate employee information
    if (!Validation::isValidName(employee.getName(), 3, 40) ||
        !Validation::isValidPassword(employee.getPassword()) ||
        !Validation::isValidSalary(employee.getSalary())) {

        cout << "Invalid employee data.\n";
        return;
    }

    // Generate a new ID
    int newId = FilesHelper::getLast(EMPLOYEE_LAST) + 1;

    employee.setId(newId);

    if (employee.getId() != newId) {
        cout << "Failed to assign employee ID.\n";
        return;
    }

    // Save employee to file
    FileManager fm;
    fm.addEmployee(employee);

    // Check if the employee was saved
    FilesHelper::fetchEmployees();

    for (const auto& e : allEmployees) {
        if (e.getId() == newId) {
            cout << "Employee added successfully.\n";
            return;
        }
    }

    cout << "Failed to save employee.\n";
}


// Search for an employee using ID
Employee* Admin::searchEmployee(int id) {

    FilesHelper::fetchEmployees();

    for (auto& employee : allEmployees) {

        if (employee.getId() == id) {
            return &employee;
        }
    }

    return nullptr;
}


// Edit employee information
void Admin::editEmployee(int id, string name,
    string password, double salary) {

    Employee* employee = searchEmployee(id);

    if (employee == nullptr) {
        cout << "Employee not found.\n";
        return;
    }

    // Validate new information
    if (!Validation::isValidName(name, 3, 40) ||
        !Validation::isValidPassword(password) ||
        !Validation::isValidSalary(salary)) {

        cout << "Invalid employee data.\n";
        return;
    }

    // Work on a copy to protect the original data
    Employee updatedEmployee = *employee;

    if (!updatedEmployee.setName(name) ||
        !updatedEmployee.setPassword(password) ||
        !updatedEmployee.setSalary(salary)) {

        cout << "Failed to update employee data.\n";
        return;
    }

    // Save the updated employee
    FileManager fm;
    fm.UpdateEmployee(updatedEmployee);

    cout << "Employee updated successfully.\n";
}


// Display all employees
void Admin::listEmployee() {

    FilesHelper::fetchEmployees();

    if (allEmployees.empty()) {
        cout << "No employees found.\n";
        return;
    }

    cout << "\n Employees List \n";

    for (const auto& employee : allEmployees) {
        employee.display();
        cout << "----------------------\n";
    }
}
