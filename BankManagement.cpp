#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>

using namespace std;

// Account Class - OOP
class Account {
private:
    int accountNumber;
    string customerName;
    string password;  // Simple password for security
    double balance;

public:
    // Constructor
    Account(int accNum = 0, string name = "", string pass = "", double bal = 0.0) 
        : accountNumber(accNum), customerName(name), password(pass), balance(bal) {}

    // Getters
    int getAccountNumber() const { return accountNumber; }
    string getCustomerName() const { return customerName; }
    double getBalance() const { return balance; }

    // Deposit
    bool deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            return true;
        }
        return false;
    }

    // Withdraw
    bool withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            return true;
        }
        return false;
    }

    // Verify password
    bool verifyPassword(const string& pass) const {
        return password == pass;
    }

    // Display account info
    void display() const {
        cout << "\n=== Account Details ===\n";
        cout << "Account Number: " << accountNumber << endl;
        cout << "Customer Name : " << customerName << endl;
        cout << "Balance       : $" << fixed << setprecision(2) << balance << endl;
        cout << "=======================\n";
    }

    // File serialization
    void saveToFile(ofstream& out) const {
        out << accountNumber << "|" 
            << customerName << "|" 
            << password << "|" 
            << balance << endl;
    }

    static Account loadFromFile(const string& line) {
        size_t pos1 = line.find('|');
        size_t pos2 = line.find('|', pos1 + 1);
        size_t pos3 = line.find('|', pos2 + 1);

        int accNum = stoi(line.substr(0, pos1));
        string name = line.substr(pos1 + 1, pos2 - pos1 - 1);
        string pass = line.substr(pos2 + 1, pos3 - pos2 - 1);
        double bal = stod(line.substr(pos3 + 1));

        return Account(accNum, name, pass, bal);
    }
};

// Bank Management System
class Bank {
private:
    vector<Account> accounts;
    string filename = "bank_data.txt";
    int nextAccountNumber = 1001;

    void loadData() {
        ifstream in(filename);
        if (!in) return;

        string line;
        while (getline(in, line)) {
            if (!line.empty()) {
                accounts.push_back(Account::loadFromFile(line));
                nextAccountNumber = max(nextAccountNumber, accounts.back().getAccountNumber() + 1);
            }
        }
    }

    void saveData() {
        ofstream out(filename);
        for (const auto& acc : accounts) {
            acc.saveToFile(out);
        }
    }

public:
    Bank() {
        loadData();
    }

    \~Bank() {
        saveData();
    }

    // Create new account
    void createAccount() {
        string name, password;
        double initialDeposit;

        cout << "\n=== Create New Account ===\n";
        cout << "Enter Customer Name: ";
        getline(cin, name);
        if (name.empty()) {
            cout << "Invalid name!\n";
            return;
        }

        cout << "Set Password: ";
        getline(cin, password);
        if (password.empty()) {
            cout << "Password cannot be empty!\n";
            return;
        }

        cout << "Initial Deposit ($): ";
        cin >> initialDeposit;
        cin.ignore();

        if (initialDeposit < 0) {
            cout << "Initial deposit cannot be negative!\n";
            return;
        }

        Account newAcc(nextAccountNumber++, name, password, initialDeposit);
        accounts.push_back(newAcc);

        cout << "\nAccount created successfully!\n";
        cout << "Your Account Number: " << newAcc.getAccountNumber() << endl;
        saveData();
    }

    // Login to account
    Account* login() {
        int accNum;
        string pass;

        cout << "\n=== Account Login ===\n";
        cout << "Enter Account Number: ";
        cin >> accNum;
        cin.ignore();

        cout << "Enter Password: ";
        getline(cin, pass);

        for (auto& acc : accounts) {
            if (acc.getAccountNumber() == accNum && acc.verifyPassword(pass)) {
                cout << "Login successful!\n";
                return &acc;
            }
        }

        cout << "Invalid account number or password!\n";
        return nullptr;
    }

    // Deposit
    void deposit(Account* acc) {
        if (!acc) return;
        double amount;
        cout << "Enter deposit amount: $";
        cin >> amount;
        cin.ignore();

        if (acc->deposit(amount)) {
            cout << "Deposit successful!\n";
            saveData();
        } else {
            cout << "Invalid amount!\n";
        }
    }

    // Withdraw
    void withdraw(Account* acc) {
        if (!acc) return;
        double amount;
        cout << "Enter withdrawal amount: $";
        cin >> amount;
        cin.ignore();

        if (acc->withdraw(amount)) {
            cout << "Withdrawal successful!\n";
            saveData();
        } else {
            cout << "Insufficient balance or invalid amount!\n";
        }
    }

    // Check balance
    void checkBalance(Account* acc) {
        if (acc) {
            acc->display();
        }
    }

    // Show all accounts (for admin/demo)
    void showAllAccounts() {
        cout << "\n=== All Accounts ===\n";
        if (accounts.empty()) {
            cout << "No accounts found.\n";
            return;
        }
        for (const auto& acc : accounts) {
            cout << "Acc #" << acc.getAccountNumber() 
                 << " | " << acc.getCustomerName() 
                 << " | Balance: $" << fixed << setprecision(2) << acc.getBalance() << endl;
        }
    }
};

// Main Menu
int main() {
    Bank bank;
    int choice;
    Account* currentAccount = nullptr;

    cout << "=====================================\n";
    cout << "   C++ BANK MANAGEMENT APPLICATION\n";
    cout << "=====================================\n";

    while (true) {
        cout << "\n--- Main Menu ---\n";
        cout << "1. Create New Account\n";
        cout << "2. Login to Account\n";
        cout << "3. Show All Accounts (Demo)\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                bank.createAccount();
                break;
            case 2:
                currentAccount = bank.login();
                if (currentAccount) {
                    int op;
                    while (true) {
                        cout << "\n--- Account Menu ---\n";
                        cout << "1. Deposit\n";
                        cout << "2. Withdraw\n";
                        cout << "3. Check Balance\n";
                        cout << "4. Logout\n";
                        cout << "Enter option: ";
                        cin >> op;
                        cin.ignore();

                        if (op == 1) bank.deposit(currentAccount);
                        else if (op == 2) bank.withdraw(currentAccount);
                        else if (op == 3) bank.checkBalance(currentAccount);
                        else if (op == 4) break;
                        else cout << "Invalid option!\n";
                    }
                }
                break;
            case 3:
                bank.showAllAccounts();
                break;
            case 4:
                cout << "Thank you for using the Bank Management System!\n";
                return 0;
            default:
                cout << "Invalid choice! Please try again.\n";
        }
    }

    return 0;
}
