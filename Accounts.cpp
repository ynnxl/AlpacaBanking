#include "Accounts.h"

Accounts::Accounts(){
    firstName_ = "";
    lastName_ = "";
    username_ = "";
    password_ = "";

    chequingBalance_ = 0.0;
    savingsBalance_ = 0.0;
}

void Accounts::createAccount(const string& first, const string& last, const string& username, const string& password, double chequing, double savings){
    firstName_ = first;
    lastName_ = last;
    username_ = username;
    password_ = password;

    chequingBalance_ = chequing;
    savingsBalance_ = savings;
}

string Accounts::getusername() const{
    return username_;
}

string Accounts::getFirstName() const{
    return firstName_;
}

string Accounts::getLastName() const{
    return lastName_;
}

bool Accounts::authenticateUser(const string& username, const string& password) const{
    if (username == username_ && password == password_){
        return true;
    }

    return false;
}

double Accounts::getBalance(AccountType type) const {
    if (type == AccountType::Chequing){
        return chequingBalance_;
    }else{
        return savingsBalance_;
    }
}

bool Accounts::deposit(AccountType type, double amount){
    if (amount <= 0){
        return false;
    } if (type == AccountType::Chequing){
        chequingBalance_ += amount;
    } else {
        savingsBalance_ += amount;
    }
    return true;
}

bool Accounts::withdraw(AccountType type, double amount){
    if (amount <= 0){
        return false;
    } if (type == AccountType::Chequing){
        if (amount > chequingBalance_){
            return false;
        }
        chequingBalance_ -= amount;
    } else {
        if (amount > savingsBalance_){
            return false;
        }
        savingsBalance_ -= amount;
    } 

    return true;

}

void Accounts::display() const{
    cout << "Chequing: $" << chequingBalance_ << endl;
    cout << "Savings: $" << savingsBalance_ << endl;
}