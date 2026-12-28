#include <iostream>
#include <string>
using namespace std;

class BankAccount {
private:
    string owner;
    double balance;

public:
    BankAccount(string name, double initialBalance) {
        owner = name;
        balance = initialBalance;
    }

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Deposited: " << amount << endl;
        } else {
            cout << "Invalid amount." << endl;
        }
    }

    void withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            cout << "Withdrawn: " << amount << endl;
        } else {
            cout << "Insufficient balance or invalid amount." << endl;
        }
    }

    void checkBalance() {
        cout << owner << "'s balance: " << balance << endl;
    }

    ~BankAccount() {
        cout << "Account closed for " << owner << endl;
    }
};

int main() {
    BankAccount acc("Minahil", 1000);
    acc.checkBalance();
    acc.deposit(500);
    acc.withdraw(300);
    acc.withdraw(5000);  
    acc.checkBalance();
    return 0;
}