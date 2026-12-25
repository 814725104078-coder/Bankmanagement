#include "BankAccount.h"

#include <fstream>
#include <iostream>
#include <limits>
#include <string>

namespace {
void clearInvalidInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

bool findAccount(int accountNumber, BankAccount& account) {
    // Account details are stored in accounts.txt. Search the file through
    // the public search operation, then load the matching record here.
    // The file format is: accountNumber|accountHolder|balance
        std::ifstream file("accounts.txt");
    int storedNumber;
    std::string name;
    double balance;

    while (file >> storedNumber) {
        char separator;
        file.get(separator);
        if (separator != '|') {
            file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (!std::getline(file, name, '|')) {
            break;
        }

        if (!(file >> balance)) {
            break;
        }
        file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (storedNumber == accountNumber) {
            account.setAccount(storedNumber, name, balance);
            return true;
        }
    }

    return false;
}

int readAccountNumber() {
    int accountNumber;
    std::cout << "Enter account number: ";

    while (!(std::cin >> accountNumber) || accountNumber <= 0) {
        std::cout << "Please enter a valid positive account number: ";
        clearInvalidInput();
    }

    return accountNumber;
}

double readAmount(const char* prompt) {
    double amount;
    std::cout << prompt;

    while (!(std::cin >> amount) || amount <= 0) {
        std::cout << "Please enter an amount greater than zero: ";
        clearInvalidInput();
    }

    return amount;
}
} // namespace

int main() {
    int choice = 0;

    do {
        std::cout << "\n=====================================\n";
        std::cout << "       BANK MANAGEMENT SYSTEM\n";
        std::cout << "=====================================\n";
        std::cout << "1. Create New Account\n";
        std::cout << "2. Deposit Money\n";
        std::cout << "3. Withdraw Money\n";
        std::cout << "4. Check Account Balance\n";
        std::cout << "5. Search Account\n";
        std::cout << "6. Display All Accounts\n";
        std::cout << "7. Exit\n";
        std::cout << "=====================================\n";
        std::cout << "Enter your choice: ";

        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number from 1 to 7.\n";
            clearInvalidInput();
            continue;
        }

        switch (choice) {
            case 1: {
                BankAccount account;
                account.createAccount();
                break;
            }

            case 2: {
                const int number = readAccountNumber();
                BankAccount account;

                if (findAccount(number, account)) {
                    const double amount = readAmount("Enter deposit amount: Rs. ");
                    account.deposit(amount);
                } else {
                    std::cout << "Account not found.\n";
                }
                break;
            }

            case 3: {
                const int number = readAccountNumber();
                BankAccount account;

                if (findAccount(number, account)) {
                    const double amount = readAmount("Enter withdrawal amount: Rs. ");
                    account.withdraw(amount);
                } else {
                    std::cout << "Account not found.\n";
                }
                break;
            }

            case 4: {
                const int number = readAccountNumber();
                BankAccount account;

                if (findAccount(number, account)) {
                    account.checkBalance();
                } else {
                    std::cout << "Account not found.\n";
                }
                break;
            }

            case 5: {
                const int number = readAccountNumber();
                BankAccount::searchAccount(number);
                break;
            }

            case 6:
                BankAccount::displayAllAccounts();
                break;

            case 7:
                std::cout << "Thank you for using Bank Management System. Goodbye!\n";
                break;

            default:
                std::cout << "Invalid choice. Please select from 1 to 7.\n";
        }

    } while (choice != 7);

    return 0;
}
