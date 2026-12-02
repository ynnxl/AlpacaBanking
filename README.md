### Alpaca Banking System

Alpaca Banking is a command-line focused banking application developed in C+. It consists of two main applications; An `Administration application` and a `Client Application`. The application stores created and modified banking information within a CSV database.

The application uses a combination of basic C++ concepts some of which include: File handling, Vectors, Loops and Constructors.

<img width="213" height="130" alt="Screenshot 2026-11-30 at 11 53 27 PM" src="https://github.com/user-attachments/assets/f6907fc4-10fe-4947-b197-360aec8df1b3" />

---
### Admin Application
This administration application is designed to allow users to:
* Create new customer accounts
* Register customers name
* Set an initial balance

Compile the administration
```Bash
g++ Accounts.cpp Database.cpp Banking_Admin.cpp -o banking_admin
```
Run the administration application
```Bash
./banking_admin
```
---
### Client Application
This client application is designed to allow users to:
* Login and manage their account
* Make deposits to chequing or savings accounts
* Make withdrawals from chequing or savings accounts 
* Check account balance

Compile the client application
```Bash
g++ Accounts.cpp Database.cpp Banking_Client.cpp -o banking_client
```
Run the client application
```Bash
./banking_client
```
