#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <limits>

using namespace std;

class BankAccount {
private:
    long long accountNumber;  // Changed from int to long long
    string name;
    double balance;

public:
    // Constructors
    BankAccount() : accountNumber(0), name(""), balance(0.0) {}
    BankAccount(long long accNo, const string& accName, double initialBalance) 
        : accountNumber(accNo), name(accName), balance(initialBalance) {}

    // Input validation
    bool isValidAmount(double amount) const {
        return amount > 0;
    }

    bool isValidAccountNumber(long long accNo) const {
        return accNo > 0;
    }

    // Account operations
    void createAccount() {
        while (true) {
            cout << "Enter Account Number: ";
            if (cin >> accountNumber) {
                if (isValidAccountNumber(accountNumber)) break;
                cout << "Invalid account number! Please enter a positive number.\n";
            } else {
                cout << "Invalid input! Please enter a valid account number.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
        
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);
        
        while (true) {
            cout << "Enter Initial Balance: $";
            if (cin >> balance) {
                if (balance >= 0) break;
                cout << "Invalid amount! Balance cannot be negative.\n";
            } else {
                cout << "Invalid input! Please enter a valid amount.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
        
        cout << "\nAccount Created Successfully!\n";
    }

    void displayAccount() const {
        cout << "\n=== Account Details ===";
        cout << "\nAccount No: " << accountNumber;
        cout << "\nName: " << name;
        cout << fixed << setprecision(2) << "\nBalance: $" << balance << endl;
    }

    void modifyAccount() {
        cout << "Modify Name: ";
        cin.ignore();
        getline(cin, name);
        
        while (true) {
            cout << "Modify Balance: $";
            if (cin >> balance) {
                if (balance >= 0) break;
                cout << "Invalid amount! Balance cannot be negative.\n";
            } else {
                cout << "Invalid input! Please enter a valid amount.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
    }

    bool deposit(double amount) {
        if (isValidAmount(amount)) {
            balance += amount;
            return true;
        }
        return false;
    }

    bool withdraw(double amount) {
        if (isValidAmount(amount) && amount <= balance) {
            balance -= amount;
            return true;
        }
        return false;
    }

    // Getters
    long long getAccountNumber() const { return accountNumber; }
    double getBalance() const { return balance; }
    string getName() const { return name; }
};

class BankManager {
private:
    vector<BankAccount> accounts;

    // Helper function to find account by number
    int findAccountIndex(long long accountNumber) const {
        for (size_t i = 0; i < accounts.size(); ++i) {
            if (accounts[i].getAccountNumber() == accountNumber) {
                return i;
            }
        }
        return -1;
    }

    void clearInputBuffer() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    long long getAccountNumberInput() {
        long long accNo;
        while (true) {
            cout << "Enter Account Number: ";
            if (cin >> accNo) {
                if (accNo > 0) break;
                cout << "Invalid account number! Please enter a positive number.\n";
            } else {
                cout << "Invalid input! Please enter a valid account number.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
        return accNo;
    }

public:
    void createAccount() {
        BankAccount newAccount;
        newAccount.createAccount();
        
        // Check if account number already exists
        if (findAccountIndex(newAccount.getAccountNumber()) != -1) {
            cout << "Error: Account number already exists!\n";
            return;
        }
        
        accounts.push_back(newAccount);
        cout << "Account added to system successfully!\n";
    }

    void displayAllAccounts() const {
        if (accounts.empty()) {
            cout << "\nNo accounts found!\n";
            return;
        }

        cout << "\n=== ALL ACCOUNTS ===";
        double totalBalance = 0;
        for (const auto& account : accounts) {
            account.displayAccount();
            totalBalance += account.getBalance();
            cout << "------------------------\n";
        }
        cout << fixed << setprecision(2) << "Total Bank Balance: $" << totalBalance << endl;
    }

    void displayAccount() {
        long long accountNumber = getAccountNumberInput();
        int index = findAccountIndex(accountNumber);
        if (index != -1) {
            accounts[index].displayAccount();
        } else {
            cout << "Error: Account not found!\n";
        }
    }

    void deposit() {
        long long accountNumber = getAccountNumberInput();
        int index = findAccountIndex(accountNumber);
        if (index == -1) {
            cout << "Error: Account not found!\n";
            return;
        }

        double amount;
        while (true) {
            cout << "Enter deposit amount: $";
            if (cin >> amount) {
                if (amount > 0) break;
                cout << "Invalid amount! Please enter a positive number.\n";
            } else {
                cout << "Invalid input! Please enter a valid amount.\n";
                clearInputBuffer();
            }
        }

        if (accounts[index].deposit(amount)) {
            cout << fixed << setprecision(2) << "Successfully deposited $" << amount << endl;
            cout << "New balance: $" << accounts[index].getBalance() << endl;
        } else {
            cout << "Deposit failed!\n";
        }
    }

    void withdraw() {
        long long accountNumber = getAccountNumberInput();
        int index = findAccountIndex(accountNumber);
        if (index == -1) {
            cout << "Error: Account not found!\n";
            return;
        }

        double amount;
        while (true) {
            cout << "Enter withdrawal amount: $";
            if (cin >> amount) {
                if (amount > 0) break;
                cout << "Invalid amount! Please enter a positive number.\n";
            } else {
                cout << "Invalid input! Please enter a valid amount.\n";
                clearInputBuffer();
            }
        }

        if (accounts[index].withdraw(amount)) {
            cout << fixed << setprecision(2) << "Successfully withdrew $" << amount << endl;
            cout << "New balance: $" << accounts[index].getBalance() << endl;
        } else {
            cout << "Withdrawal failed! Insufficient balance or invalid amount.\n";
        }
    }

    void modifyAccount() {
        long long accountNumber = getAccountNumberInput();
        int index = findAccountIndex(accountNumber);
        if (index == -1) {
            cout << "Error: Account not found!\n";
            return;
        }

        cout << "Current account details:\n";
        accounts[index].displayAccount();
        cout << "\nEnter new details:\n";
        accounts[index].modifyAccount();
        cout << "Account modified successfully!\n";
    }

    void deleteAccount() {
        long long accountNumber = getAccountNumberInput();
        int index = findAccountIndex(accountNumber);
        if (index == -1) {
            cout << "Error: Account not found!\n";
            return;
        }

        cout << "Account holder: " << accounts[index].getName() << endl;
        cout << "Are you sure you want to delete this account? (y/n): ";
        char confirm;
        cin >> confirm;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        if (confirm == 'y' || confirm == 'Y') {
            accounts.erase(accounts.begin() + index);
            cout << "Account deleted successfully!\n";
        } else {
            cout << "Deletion cancelled.\n";
        }
    }

    size_t getAccountCount() const {
        return accounts.size();
    }
};

void displayMenu() {
    cout << "\n==== BANK MANAGEMENT SYSTEM ====\n";
    cout << "1. Create New Account\n";
    cout << "2. Deposit Amount\n";
    cout << "3. Withdraw Amount\n";
    cout << "4. Balance Inquiry\n";
    cout << "5. Display All Accounts\n";
    cout << "6. Modify Account\n";
    cout << "7. Delete Account\n";
    cout << "8. Exit\n";
    cout << "Enter your choice (1-8): ";
}

int main() {
    BankManager bankManager;
    int choice;
    
    cout << "=== WELCOME TO BANK MANAGEMENT SYSTEM ===\n";

    do {
        displayMenu();
        if (!(cin >> choice)) {
            cout << "Invalid input! Please enter a number between 1-8.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                bankManager.createAccount();
                break;
                
            case 2:
                bankManager.deposit();
                break;
                
            case 3:
                bankManager.withdraw();
                break;
                
            case 4:
                bankManager.displayAccount();
                break;
                
            case 5:
                bankManager.displayAllAccounts();
                break;
                
            case 6:
                bankManager.modifyAccount();
                break;
                
            case 7:
                bankManager.deleteAccount();
                break;
                
            case 8:
                cout << "\nThank you for using Bank Management System!\n";
                cout << "Total accounts processed: " << bankManager.getAccountCount() << endl;
                cout << "Goodbye!\n";
                break;
                
            default:
                cout << "Invalid choice! Please enter a number between 1-8.\n";
                break;
        }
        
    } while (choice != 8);

    return 0;
}