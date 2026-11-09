#include "Client.h"
#include "Validation.h"
#include <iostream>

Client::Client(int id, const std::string& name,
    const std::string& password, double initialBalance)
    : Person(id, name, password), balance(Validation::MIN_BALANCE) {
    setBalance(initialBalance);
}

bool Client::setBalance(double newBalance) {
    if (Validation::isValidBalance(newBalance)) {
        balance = newBalance;
        return true;
    }
    std::cout << "Invalid balance. Minimum balance is "
        << Validation::MIN_BALANCE << ".\n";
    return false;
}

double Client::getBalance() const {
    return balance;
}

void Client::deposit(double amount) {
    if (!Validation::isValidAmount(amount)) {
        std::cout << "Invalid amount. Deposit must be greater than zero.\n";
        return;
    }
    balance += amount;
    std::cout << "Deposit successful.\n";
}

void Client::withdraw(double amount) {
    if (!Validation::isValidAmount(amount)) {
        std::cout << "Invalid amount. Withdrawal must be greater than zero.\n";
    }
    else if (balance - amount < Validation::MIN_BALANCE) {
        std::cout << "Insufficient balance. Minimum balance is "
            << Validation::MIN_BALANCE << ".\n";
    }
    else {
        balance -= amount;
        std::cout << "Withdrawal successful.\n";
    }
}

void Client::transferTo(double amount, Client& recipient) {
    if (!Validation::isValidAmount(amount)) {
        std::cout << "Invalid amount. Transfer must be greater than zero.\n";
    }
    else if (this == &recipient) {
        std::cout << "Cannot transfer money to the same account.\n";
    }
    else if (balance - amount < Validation::MIN_BALANCE) {
        std::cout << "Insufficient balance. Minimum balance is "
            << Validation::MIN_BALANCE << ".\n";
    }
    else {
        balance -= amount;
        recipient.balance += amount;
        std::cout << "Transfer successful.\n";
    }
}

void Client::checkBalance() const {
    std::cout << "Current Balance: " << balance << '\n';
}

void Client::display() const {
    std::cout << " Client Information \n";
    Person::display();
    std::cout << "Balance: " << balance << '\n';
}
