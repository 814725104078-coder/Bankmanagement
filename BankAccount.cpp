#include "BankAccount.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace {
const char* DATA_FILE = "accounts.txt";

struct AccountRecord {
    int accountNumber;
    std::string accountHolder;
    double balance;
};

std::vector<AccountRecord> loadAccounts() {
    std::vector<AccountRecord> accounts;
    std::ifstream file(DATA_FILE);
    std::string line;

    while (std::getline(file, line)) {
        std::stringstream stream(line);
        std::string numberText, name, balanceText;

        if (std::getline(stream, numberText, '|') &&
            std::getline(stream, name, '|') &&
            std::getline(stream, balanceText)) {
            try {
                AccountRecord record;
                record.accountNumber = std::stoi(numberText);
                record.accountHolder = name;
                record.balance = std::stod(balanceText);
                accounts.push_back(record);
            } catch (const std::exception&) {
                // Ignore malformed records rather than stopping the program.
            }
        }
    }

    return accounts;
}

bool accountNumberExists(int accountNumber) {
    const std::vector<AccountRecord> accounts = loadAccounts();

    for (const AccountRecord& account : accounts) {
        if (account.accountNumber == accountNumber) {
            return true;
        }
    }
    return false;
}
} // namespace

BankAccount::BankAccount()
    : accountNumber(0), accountHolder(""), balance(0.0) {
}

void BankAccount::createAccount() {
    std::cout << "\nEnter account number: ";
    if (!(std::cin >> accountNumber)) {
        std::cout << "Invalid account number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return;
    }

    if (accountNumber <= 0) {
        std::cout << "Account number must be positive.\n";
        accountNumber = 0;
        return;
    }

    if (accountNumberExists(accountNumber)) {
        std::cout << "An account with this number already exists.\n";
        accountNumber = 0;
        return;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Enter account holder name: ";
    std::getline(std::cin, accountHolder);

    if (accountHolder.empty() || accountHolder.find('|') != std::string::npos) {
        std::cout << "Invalid name. Please do not leave it empty or use '|'.\n";
        accountNumber = 0;
        accountHolder.clear();
        return;
    }

    std::cout << "Enter opening balance: ";
    if (!(std::cin >> balance) || balance < 0) {
        std::cout << "Invalid opening balance.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        accountNumber = 0;
        accountHolder.clear();
        balance = 0.0;
        return;
    }

    saveToFile();
    std::cout << "Account created successfully.\n";
}

void BankAccount::displayAccount() const {
    std::cout << "\nAccount Number : " << accountNumber
              << "\nAccount Holder : " << accountHolder
              << "\nBalance        : Rs. " << std::fixed
              << std::setprecision(2) << balance << '\n';
}

void BankAccount::deposit(double amount) {
    if (accountNumber <= 0) {
        std::cout << "Invalid account.\n";
        return;
    }

    if (amount <= 0) {
        std::cout << "Deposit amount must be greater than zero.\n";
        return;
    }

    balance += amount;
    saveToFile();
    std::cout << "Deposit successful. Updated balance: Rs. "
              << std::fixed << std::setprecision(2) << balance << '\n';
}

void BankAccount::withdraw(double amount) {
    if (accountNumber <= 0) {
        std::cout << "Invalid account.\n";
        return;
    }

    if (amount <= 0) {
        std::cout << "Withdrawal amount must be greater than zero.\n";
        return;
    }

    if (amount > balance) {
        std::cout << "Insufficient balance.\n";
        return;
    }

    balance -= amount;
    saveToFile();
    std::cout << "Withdrawal successful. Updated balance: Rs. "
              << std::fixed << std::setprecision(2) << balance << '\n';
}

void BankAccount::checkBalance() const {
    if (accountNumber <= 0) {
        std::cout << "Invalid account.\n";
        return;
    }

    std::cout << "Available balance: Rs. "
              << std::fixed << std::setprecision(2) << balance << '\n';
}

int BankAccount::getAccountNumber() const {
    return accountNumber;
}

std::string BankAccount::getAccountHolder() const {
    return accountHolder;
}

double BankAccount::getBalance() const {
    return balance;
}

void BankAccount::setAccount(int accNo, const std::string& name, double amount) {
    accountNumber = accNo;
    accountHolder = name;
    balance = amount;
}

void BankAccount::saveToFile() const {
    std::vector<AccountRecord> accounts = loadAccounts();
    bool found = false;

    for (AccountRecord& account : accounts) {
        if (account.accountNumber == accountNumber) {
            account.accountHolder = accountHolder;
            account.balance = balance;
            found = true;
            break;
        }
    }

    if (!found) {
        accounts.push_back({accountNumber, accountHolder, balance});
    }

    std::ofstream file(DATA_FILE, std::ios::trunc);
    if (!file) {
        std::cout << "Error: could not save account data.\n";
        return;
    }

    for (const AccountRecord& account : accounts) {
        file << account.accountNumber << '|'
             << account.accountHolder << '|'
             << std::fixed << std::setprecision(2)
             << account.balance << '\n';
    }
}

void BankAccount::displayAllAccounts() {
    const std::vector<AccountRecord> accounts = loadAccounts();

    if (accounts.empty()) {
        std::cout << "\nNo accounts found.\n";
        return;
    }

    std::cout << "\n---------------- ALL BANK ACCOUNTS ----------------\n";
    std::cout << std::left << std::setw(18) << "Account Number"
              << std::setw(25) << "Account Holder"
              << "Balance (Rs.)\n";
    std::cout << "---------------------------------------------------\n";

    for (const AccountRecord& account : accounts) {
        std::cout << std::left << std::setw(18) << account.accountNumber
                  << std::setw(25) << account.accountHolder
                  << std::fixed << std::setprecision(2)
                  << account.balance << '\n';
    }
}

void BankAccount::searchAccount(int accNo) {
    const std::vector<AccountRecord> accounts = loadAccounts();

    for (const AccountRecord& account : accounts) {
        if (account.accountNumber == accNo) {
            BankAccount foundAccount;
            foundAccount.setAccount(
                account.accountNumber,
                account.accountHolder,
                account.balance
            );
            foundAccount.displayAccount();
            return;
        }
    }

    std::cout << "Account not found.\n";
}
