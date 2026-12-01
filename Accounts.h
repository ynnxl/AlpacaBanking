#ifndef ACCOUNTS_H
#define ACCOUNTS_H

#include <iostream>
#include <fstream> //File Stream

using namespace std;

enum class AccountType{
    Chequing,
    Savings
};

class Accounts{
    public:
        Accounts();
        void createAccount(const string& first, const string& last, const string& username, const string& password, double chequing, double savings);
        string getusername() const;
        string getFirstName() const;
        string getLastName() const;
        double getBalance(AccountType type) const;
        bool deposit(AccountType type, double amount); //Deposit Funds
        bool withdraw(AccountType type, double amount); //Withdraw Funds
        void display() const;
        bool saveAccountInformation();
        bool authenticateUser(const string& username, const string& password) const;
        friend class Database;

    private: 
        string firstName_;
        string lastName_;
        string username_;
        string password_;
        double chequingBalance_;
        double savingsBalance_;
};

#endif