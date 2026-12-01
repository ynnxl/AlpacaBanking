//This is a client side program used for accessing public accounts.

#include "Accounts.h"
#include "Database.h"
#include <iostream>
#include <limits>
#include <unistd.h>

using namespace std;

int main() {

    Database database("Account_Database.csv");

    if (!database.initialize())
    {
        cout << "Database cannot be initialized." << endl;
        return 1;
    }

    string username;
    string password;

    cout << "\n===================================================" << endl;
    cout << "Welcome to Alpaca Banking!" << endl;
    sleep(1);
    cout << "Please enter your username and password.\n" << endl;

    cout << "Username: " << endl;
    cin >> username;

    cout << "Password: " << endl;
    cin >> password;

    Accounts customer;

    if (!database.findAccount(username, customer))
    {
        cout << "\nUsername and password do not match. Please try again." << endl;
        return 0;
    }
    if (!customer.authenticateUser(username, password))
    {
        cout << "\nUsername and password do not match. Please try again" << endl;
        return 0;
    }

    cout << "=====================================================" << endl;
    cout << "Welcome, " << customer.getFirstName() << "!\n"<< endl;

    int choice;

    do{
        cout << "What would you like to do today?\n" << endl; 
        cout << "1. View Account Balance." << endl;
        cout << "2. Make a deposit." << endl;
        cout << "3. Make a withdrawl." << endl;            
        cout << "4. Exit\n" << endl;
        cout << ">";
        cin >> choice;

        if (cin.fail()){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Something went wrong. Try again." << endl;
            continue;
        }

        switch (choice){
            case 1:{ //
                customer.display();
                break;
            }
            case 2:{ //Display
                int accountChoice;
                double amount;

                cout << "==========" << endl;
                cout << "1. Chequing" << endl;
                cout << "2. Savings" << endl;

                cout << "\n>";
                cin >> accountChoice;

                cout << "Deposit amount: $";
                cin >> amount;

                if (cin.fail()){
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    cout << "Amount invalid." << endl;
                    break;
                }

                AccountType type;

                if (accountChoice == 1){
                    type = AccountType::Chequing;
                } else if (accountChoice == 2){
                    type = AccountType::Savings;
                } else {
                    cout << "Invalid account selection." << endl;
                    break;
                }

                if (customer.deposit(type, amount)){
                    if (database.updateAccount(customer)){
                        cout << "Deposit successful!" << endl;
                        cout << "Balance: $" << customer.getBalance(type) << "\n" << endl;
                    } else {
                        cout << "\nUnable to save changes." << endl;
                    }
                } else {
                    cout << "\nAmount invalid." << endl;
                }
                break;
            }

            case 3:{ //Withdrawl
                int accountChoice;
                double amount;

                cout << "==========" << endl;
                cout << "1. Chequing" << endl;
                cout << "2. Savings" << endl;

                cout << "\n>";
                cin >> accountChoice;

                cout << "Withdrawl amount: $";
                cin >> amount;

                if (cin.fail()){
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    cout << "Amount invalid." << endl;
                    break;
                }

                AccountType type;

                if (accountChoice == 1){
                    type = AccountType::Chequing;
                } else if (accountChoice == 2){
                    type = AccountType::Savings;
                } else {
                    cout << "Invalid account selection." << endl;
                    break;
                }

                if (customer.withdraw(type, amount)){
                    if (database.updateAccount(customer)){
                        cout << "Withdrawl successful!" << endl;
                        cout << "Balance: $" << customer.getBalance(type) << "\n" << endl;
                    } else {
                        cout << "\nUnable to save changes." << endl;
                    }
                } else {
                    cout << "\nAmount invalid." << endl;
                }
                break;
                }
                case 4:
                    cout << "\nExiting...";
                    break;
                default:
                    cout << "\nSelection invalid." << endl;
            }
        } while (choice != 4);

    return 0;
}