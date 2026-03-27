#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

class BankAccount {
private:
    // Encapsulation: private members
    long accountNumber;
    string accountHolderName;
    double balance;

public:
    BankAccount(long accNum, string name, double initialBalance) {
        accountNumber = accNum;
        accountHolderName = name;
        balance = initialBalance;
    }

    virtual ~BankAccount() {}

    // Accessors (Getters)
    double getBalance() const { return balance; }
    long getAccountNumber() const { return accountNumber; }
    string getName() const { return accountHolderName; }

    // Mutator for balance (used by derived classes)
    void updateBalance(double amount) { balance += amount; }

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Successfully deposited $" << amount << endl;
        } else {
            cout << "Invalid deposit amount." << endl;
        }
    }

    virtual void withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            cout << "Successfully withdrew $" << amount << endl;
        } else {
            cout << "Insufficient balance or invalid amount." << endl;
        }
    }

    virtual void displayAccountInfo() {
        cout << "\n--- Account Details ---" << endl;
        cout << "Acc Holder : " << accountHolderName << endl;
        cout << "Acc Number : " << accountNumber << endl;
        cout << "Balance    : $" << fixed << setprecision(2) << balance << endl;
    }

    // Pure virtual function for Polymorphism demonstration
    virtual void calculateInterest() {
        // Default implementation: no interest for generic accounts
    }
};

class SavingsAccount : public BankAccount {
private:
    double interestRate;

public:
    SavingsAccount(long accNum, string name, double bal, double rate) 
        : BankAccount(accNum, name, bal), interestRate(rate) {}

    void calculateInterest() override {
        double interest = getBalance() * (interestRate / 100);
        updateBalance(interest);
        cout << "Interest of $" << interest << " applied at " << interestRate << "%." << endl;
    }

    void displayAccountInfo() override {
        BankAccount::displayAccountInfo();
        cout << "Account Type: Savings (Rate: " << interestRate << "%)" << endl;
    }
};


class CheckingAccount : public BankAccount {
private:
    double overdraftLimit;

public:
    CheckingAccount(long accNum, string name, double bal, double limit) 
        : BankAccount(accNum, name, bal), overdraftLimit(limit) {}

    void withdraw(double amount) override {
        if (amount > 0 && amount <= (getBalance() + overdraftLimit)) {
            updateBalance(-amount);
            cout << "Withdrawal successful (Overdraft used if balance exceeded)." << endl;
        } else {
            cout << "Transaction declined. Exceeds overdraft limit of $" << overdraftLimit << endl;
        }
    }

    void displayAccountInfo() override {
        BankAccount::displayAccountInfo();
        cout << "Account Type: Checking (Overdraft Limit: $" << overdraftLimit << ")" << endl;
    }
};

class FixedDepositAccount : public BankAccount {
private:
    int term; // months

public:
    FixedDepositAccount(long accNum, string name, double bal, int t) 
        : BankAccount(accNum, name, bal), term(t) {}

    void calculateInterest() override {
        // Higher interest for longer terms
        double rate = (term >= 12) ? 7.0 : 5.0; 
        double interest = getBalance() * (rate / 100);
        updateBalance(interest);
        cout << "Fixed Deposit interest of $" << interest << " applied for " << term << " month term." << endl;
    }

    void displayAccountInfo() override {
        BankAccount::displayAccountInfo();
        cout << "Account Type: Fixed Deposit (Term: " << term << " months)" << endl;
    }
};


int main() {
    vector<BankAccount*> accounts; // Array of base class pointers for Polymorphism
    int choice;

    do {
        cout << "\n=== BANKING SYSTEM MENU ===" << endl;
        cout << "1. Create Savings Account" << endl;
        cout << "2. Create Checking Account" << endl;
        cout << "3. Create Fixed Deposit" << endl;
        cout << "4. Deposit Funds" << endl;
        cout << "5. Withdraw Funds" << endl;
        cout << "6. Apply Interest (Polymorphism)" << endl;
        cout << "7. Display All Accounts" << endl;
        cout << "8. Exit" << endl;
        cout << "Enter Choice: ";
        cin >> choice;

        if (choice >= 1 && choice <= 3) {
            long acc; string name; double bal;
            cout << "Enter Acc Number: "; cin >> acc;
            cout << "Enter Name: "; cin.ignore(); getline(cin, name);
            cout << "Enter Initial Balance: "; cin >> bal;

            if (choice == 1) {
                double rate; cout << "Enter Interest Rate (%): "; cin >> rate;
                accounts.push_back(new SavingsAccount(acc, name, bal, rate));
            } else if (choice == 2) {
                double limit; cout << "Enter Overdraft Limit: "; cin >> limit;
                accounts.push_back(new CheckingAccount(acc, name, bal, limit));
            } else {
                int term; cout << "Enter Term (months): "; cin >> term;
                accounts.push_back(new FixedDepositAccount(acc, name, bal, term));
            }
        } 
        else if (choice == 4 || choice == 5) {
            long acc; double amt;
            cout << "Enter Account Number: "; cin >> acc;
            for (auto a : accounts) {
                if (a->getAccountNumber() == acc) {
                    cout << "Enter Amount: "; cin >> amt;
                    if (choice == 4) a->deposit(amt);
                    else a->withdraw(amt);
                }
            }
        }
        else if (choice == 6) {
            cout << "\nProcessing Interest for all applicable accounts..." << endl;
            for (auto a : accounts) {
                // Demonstrating Polymorphism: same call, different behavior
                a->calculateInterest(); 
            }
        }
        else if (choice == 7) {
            for (auto a : accounts) a->displayAccountInfo();
        }

    } while (choice != 8);

    // Cleanup
    for (auto a : accounts) delete a;
    
    return 0;
}