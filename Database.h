#ifndef DATABASE_H
#define DATABASE_H

#include <string>
#include "Accounts.h"

using namespace std;

class Database{
    public:
        Database(const string& filename);
        bool initialize();
        bool addAccount(const Accounts& account);
        bool findAccount(const string& username, Accounts& account);
        bool updateAccount(const Accounts& account);

    private: 
        string filename_;
};

#endif