
#include <iostream>
#include "Client.h"
#include "Employee.h"
#include "Admin.h"
#include "FilesHelper.h"
#include "FileManager.h"

using namespace std;

int main() {

    FilesHelper::createFiles();

    Employee employee(0, "Test Employee", "Test@123", 6000);
    Admin admin(0, "Test Admin", "Admin@123", 9000);

    int choice;

    do {
        cout << "\n Phase 2 test \n";
        cout << "1. Add Client\n";
        cout << "2. Search Client\n";
        cout << "3. List Clients\n";
        cout << "4. Edit Client\n";
        cout << "5. Add Employee\n";
        cout << "6. Search Employee\n";
        cout << "7. List Employees\n";
        cout << "8. Edit Employee\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1: {
            string name, password;
            double balance;

            cout << "Enter client name: ";
            cin.ignore();
            getline(cin, name);

            cout << "Enter password: ";
            cin >> password;

            cout << "Enter balance: ";
            cin >> balance;

            Client client(0, name, password, balance);
            employee.addClient(client);
            break;
        }

        case 2: {
            int id;
            cout << "Enter client ID: ";
            cin >> id;

            Client* client = employee.searchClient(id);

            if (client != nullptr)
                client->display();
            else
                cout << "Client not found.\n";

            break;
        }

        case 3:
            employee.listClient();
            break;

        case 4: {
            int id;
            string name, password;
            double balance;

            cout << "Enter client ID: ";
            cin >> id;

            cout << "Enter new name: ";
            cin.ignore();
            getline(cin, name);

            cout << "Enter new password: ";
            cin >> password;

            cout << "Enter new balance: ";
            cin >> balance;

            employee.editClient(id, name, password, balance);
            break;
        }

        case 5: {
            string name, password;
            double salary;

            cout << "Enter employee name: ";
            cin.ignore();
            getline(cin, name);

            cout << "Enter password: ";
            cin >> password;

            cout << "Enter salary: ";
            cin >> salary;

            Employee newEmployee(0, name, password, salary);
            admin.addEmployee(newEmployee);
            break;
        }

        case 6: {
            int id;
            cout << "Enter employee ID: ";
            cin >> id;

            Employee* e = admin.searchEmployee(id);

            if (e != nullptr)
                e->display();
            else
                cout << "Employee not found.\n";

            break;
        }

        case 7:
            admin.listEmployee();
            break;

        case 8: {
            int id;
            string name, password;
            double salary;

            cout << "Enter employee ID: ";
            cin >> id;

            cout << "Enter new name: ";
            cin.ignore();
            getline(cin, name);

            cout << "Enter new password: ";
            cin >> password;

            cout << "Enter new salary: ";
            cin >> salary;

            admin.editEmployee(id, name, password, salary);
            break;
        }

        case 0:
            cout << "Exiting Phase 2...\n";
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}
