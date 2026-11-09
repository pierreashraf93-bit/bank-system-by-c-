
#include "Client.h"
#include "Employee.h"
#include "Admin.h"
#include <iostream>

using namespace std;

/*
    Bank System Project
    Created by:
    1. Pierre Ashraf
    2. Aisha Hesham
    3. Maryam Shawky
*/

int main()
{
    Client client1(101, "Pierre Ashraf", "Pierre@123", 5000);
    Client client2(102, "Aisha Hesham", "Aisha@123", 3000);

    Employee employee(201, "Maryam Shawky", "Maryam@123", 7000);
    Admin admin(301, "Admin User", "Admin@123", 9000);
  
    cout << "\nClient Operations\n";

    client1.display();

    cout << "\nDepositing 500...\n";
    client1.deposit(500);

    cout << "\nWithdrawing 1000...\n";
    client1.withdraw(1000);

    cout << "\nTransferring 500 to Aisha...\n";
    client1.transferTo(500, client2);

    cout << "\nChecking balances:\n";
    client1.checkBalance();
    client2.checkBalance();

    cout << "\nEmployee Information \n";
    employee.display();

    cout << "\nAdmin Information\n";
    admin.display();

    cout << "\nValidation Tests\n";

    cout << "Changing client name...\n";

    if (client2.setName("Aisha Ali"))
        cout << "Name updated successfully.\n";
    else
        cout << "Invalid name.\n";

    cout << "\nTrying an invalid password...\n";

    if (client2.setPassword("123"))
        cout << "Password updated successfully.\n";
    else
        cout << "Invalid password.\n";

    cout << "\n Final Client Data \n";

    client1.display();
    cout << '\n';

    client2.display();

    return 0;
}
