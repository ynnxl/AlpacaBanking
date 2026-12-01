#include "Database.h"
#include <fstream>
#include <iomanip>
#include <sstream>
#include <vector>
#include <cstdio>

Database::Database(const string& filename){
    filename_ = filename;
}
bool Database::initialize(){
    ifstream checkFile(filename_);

    if (checkFile.good()){
        checkFile.close();
        return true;
    }
    checkFile.close();

    ofstream newFile(filename_);

    if (!newFile.is_open()){
        return false;
    }
    newFile << "firstName,lastName,username,password,chequingBalance,savingsBalance" << endl;
    newFile.close();

    return true;
}

bool Database::addAccount(const Accounts& account){
    
    Accounts existingAccount;

    if (findAccount(account.username_, existingAccount)){
        cout << "Error! That username already exists." << endl;
        return false;
    }
    
    ofstream file(filename_, ios::app);

    if (!file.is_open()){
        return false;
    }

    file << account.firstName_ << ","
         << account.lastName_ << ","
         << account.username_ << ","
         << account.password_ << ","
         << fixed << setprecision(2)
         << account.chequingBalance_ << ","
         << account.savingsBalance_ << endl;
    
    file.close();

    return true;
}

bool Database::findAccount(const string& username, Accounts& account){
    ifstream file(filename_);

    if(!file.is_open()){
        return false;
    }

    string line;
    getline(file, line);

    while (getline(file, line)){
        stringstream ss(line);

        string firstName;
        string lastName;
        string storedUsername;
        string password;
        string chequing;
        string savings;

        getline(ss, firstName, ',');
        getline(ss, lastName, ',');
        getline(ss, storedUsername, ',');
        getline(ss, password, ',');
        getline(ss, chequing, ',');
        getline(ss, savings, ',');

        if (storedUsername == username){
            account.createAccount(firstName,lastName,storedUsername,password,stod(chequing),stod(savings));

            file.close();
            return true;
        }
    }

    file.close();
    return false;
}

bool Database::updateAccount(const Accounts& account){
    ifstream file(filename_);

    if(!file.is_open()){
        return false;
    }

    vector<string> records;
    string line;
    bool accountFound = false;

    if (!getline(file, line)){
        file.close();
        return false;
    }

    records.push_back(line);

    while (getline(file, line)){
        stringstream ss(line);

        string firstName;
        string lastName;
        string username;
        string password;
        string chequing;
        string savings;

        getline(ss, firstName, ',');
        getline(ss, lastName, ',');
        getline(ss, username, ',');
        getline(ss, password, ',');
        getline(ss, chequing, ',');
        getline(ss, savings, ',');

        if (username == account.username_){
            ostringstream updatedRecord;

            updatedRecord << account.firstName_ << ","
                          << account.lastName_ << ","
                          << account.username_ << ","
                          << account.password_ << ","
                          << fixed << setprecision(2)
                          << account.chequingBalance_ << ","
                          << account.savingsBalance_;

            records.push_back(updatedRecord.str());
            accountFound = true;
        } else {
            records.push_back(line);
        }
    }

    file.close();

    if (!accountFound){
        return false;
    }

    string tempFilename = filename_ + ".tmp";
    ofstream tempFile(tempFilename);

    if (!tempFile.is_open()){
        return false;
    }
    for (const string& record : records){
        tempFile << record << endl;
    }

    tempFile.close();

    if(!tempFile){
        return false;
    }
    if (remove(filename_.c_str()) != 0){
        remove(tempFilename.c_str());
        return false;
    }
    if (rename(tempFilename.c_str(), filename_.c_str()) != 0){
        return false;
    }
    return true;
}