// This is an Administrator program with a purpose for writing user credential data to the database file.

#include "Accounts.h"
#include "Database.h"
#include <iostream>
#include <limits>
#include <unistd.h>

using namespace std;

int main(){

    Database database("Account_Database.csv");

    if (!database.initialize())
    {
        cout << "Database cannot be initialized." << endl;
        return 1;
    }

    int choice;

    do{
        cout << "\n================================================================" << endl;
        cout << "Welcome to the administrative dashboard."<< endl;
        sleep(3);
        cout << "1. Register a customer" << endl;
        cout << "2. Exit" << endl;

        cout << "\nWhat would you like to do: ";
        cin >> choice;

        if (cin.fail()){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Something went wrong. Please enter a number." << endl;
            continue;
        }

        switch (choice){
            case 1:{
                string firstName;
                string lastName;
                string username;
                string password;

                double chequing;
                double savings;

                bool bonus = false;

                cout << "\nPlease enter the customer information" << endl;
                
                cout << "First Name: ";
                cin >> firstName;

                cout << "Last Name: ";
                cin >> lastName;

                cout << "Username: ";
                cin >> username;

                cout << "Password: ";
                cin >> password;

                cout << "Initial Chequing Balance: $";
                cin >> chequing;

                cout << "Initial Savings Balance: $";
                cin >> savings;

                if (cin.fail() || chequing < 0 || savings < 0){
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    cout << "\n The account information entered is not valid." << endl;
                    break;
                }

                Accounts customer;

                customer.createAccount(
                    firstName,
                    lastName,
                    username,
                    password,
                    chequing,
                    savings
                );

                if (database.addAccount(customer)){
                    cout << "Customer account has been successfully created.\n" << endl;
                } else {
                    cout << "\nUnable to create customer account." << endl;
                }
                break;
            }
            case 2:
                cout << "\nExiting..." << endl;
                sleep(2);
                break;

            default:
                cout << "\nSelection invalid." << endl;
        }

        cout << "\n=============================================================" << endl;

    } while (choice != 2);

    return 0;

}