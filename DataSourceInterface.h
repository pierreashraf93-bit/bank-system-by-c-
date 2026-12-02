#pragma once
#include <vector>
#include "Client.h"
#include "Employee.h"
#include "Admin.h"

class DataSourceInterface {
public:
    virtual ~DataSourceInterface() {}
    virtual void addClient(Client obj) = 0;
    virtual void addEmployee(Employee obj) = 0;
    virtual void addAdmin(Admin obj) = 0;
    virtual std::vector<Client>   getAllClients() = 0;
    virtual std::vector<Employee> getAllEmployees() = 0;
    virtual std::vector<Admin>    getAllAdmins() = 0;
    virtual void removeAllClients() = 0;
    virtual void removeAllEmployees() = 0;
    virtual void removeAllAdmins() = 0;
};
