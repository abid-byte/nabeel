#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Transaction {
    string type;
    double amount;
    string description;
};

void addTransaction() {
    ofstream file("finance_data.txt", ios::app);
    Transaction t;

    cout << "\nEnter transaction type (income/expense): ";
    cin >> t.type;
    cout << "Enter amount: ";
    cin >> t.amount;
    cin.ignore();
    cout << "Enter description: ";
    getline(cin, t.description);

    file << t.type << " " << t.amount << " " << t.description << endl;
    file.close();
    cout << "\nTransaction added successfully!\n";
}

void viewTransactions() {
    ifstream file("finance_data.txt");
    Transaction t;

    cout << "\n----- All Transactions -----\n";
    while (file >> t.type >> t.amount) {
        getline(file, t.description);
        cout << t.type << " - ₹" << t.amount << " | " << t.description << endl;
    }
    file.close();
}

void showBalance() {
    ifstream file("finance_data.txt");
    Transaction t;
    double income = 0, expense = 0;

    while (file >> t.type >> t.amount) {
        getline(file, t.description);
        if (t.type == "income")
            income += t.amount;
        else if (t.type == "expense")
            expense += t.amount;
    }

    cout << "\nTotal Income: ₹" << income;
    cout << "\nTotal Expense: ₹" << expense;
    cout << "\nNet Balance: ₹" << (income - expense) << endl;
    file.close();
}

int main() {
    int choice;
    do {
        cout << "\n==== Personal Finance Manager ====\n";
        cout << "1. Add Transaction\n";
        cout << "2. View All Transactions\n";
        cout << "3. Show Balance\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addTransaction(); break;
            case 2: viewTransactions(); break;
            case 3: showBalance(); break;
            case 4: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 4);

    return 0;
}