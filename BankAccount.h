#ifndef BANKACCOUNT_H
#define BANKACCOUNT_H

#include <string>

class BankAccount {
private:
    int accountNumber;
    std::string accountHolder;
    double balance;

public:
    BankAccount();

    void createAccount();
    void displayAccount() const;
    void deposit(double amount);
    void withdraw(double amount);
    void checkBalance() const;

    int getAccountNumber() const;
    std::string getAccountHolder() const;
    double getBalance() const;

    void setAccount(int accNo, const std::string& name, double amount);

    void saveToFile() const;
    static void displayAllAccounts();
    static void searchAccount(int accNo);
};

#endif // BANKACCOUNT_H
