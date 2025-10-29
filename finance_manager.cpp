#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <fstream>
#include <ctime>

using namespace std;

struct Transaction {
    string type;       // "Income" or "Expense"
    string category;
    double amount;
    string date;
};

class FinanceManager {
private:
    vector<Transaction> transactions;
    double savingsGoal;
    double savings;
    const string dataFile = "finance_data.txt";

public:
    FinanceManager() : savingsGoal(0), savings(0) {
        loadData();
    }

    string getCurrentDate() {
        time_t now = time(0);
        tm *ltm = localtime(&now);
        char buffer[11];
        sprintf(buffer, "%04d-%02d-%02d", 1900 + ltm->tm_year, 1 + ltm->tm_mon, ltm->tm_mday);
        return string(buffer);
    }

    void addTransaction(const string& type) {
        Transaction t;
        t.type = type;
        cout << "Enter category: ";
        cin >> t.category;
        cout << "Enter amount: ";
        cin >> t.amount;
        t.date = getCurrentDate();
        transactions.push_back(t);
        savings += (type == "Income") ? t.amount : -t.amount;
        cout << type << " added successfully.\n";
        saveData();
    }

    void viewSummary() {
        double totalIncome = 0, totalExpense = 0;
        for (const auto& t : transactions) {
            if (t.type == "Income") totalIncome += t.amount;
            else totalExpense += t.amount;
        }
        cout << fixed << setprecision(2);
        cout << "\n--- Financial Summary ---\n";
        cout << "Total Income: ₹" << totalIncome << endl;
        cout << "Total Expense: ₹" << totalExpense << endl;
        cout << "Current Savings: ₹" << savings << endl;
        if (savingsGoal > 0) {
            cout << "Savings Goal: ₹" << savingsGoal << endl;
            cout << "Progress: " << (savings / savingsGoal) * 100 << "%\n";
        }
        cout << "-------------------------\n";
    }

    void setSavingsGoal() {
        cout << "Enter your savings goal amount: ₹";
        cin >> savingsGoal;
        cout << "Savings goal set successfully.\n";
        saveData();
    }

    void listTransactions() {
        cout << "\n--- Transaction History ---\n";
        cout << left << setw(10) << "Type" << setw(15) << "Category" << setw(10) << "Amount" << setw(12) << "Date\n";
        for (const auto& t : transactions) {
            cout << left << setw(10) << t.type << setw(15) << t.category << "₹" << setw(10) << fixed << setprecision(2) << t.amount << setw(12) << t.date << endl;
        }
        cout << "----------------------------\n";
    }

    void monthlyReport() {
        string month;
        cout << "Enter month (YYYY-MM): ";
        cin >> month;
        double income = 0, expense = 0;
        for (const auto& t : transactions) {
            if (t.date.substr(0, 7) == month) {
                if (t.type == "Income") income += t.amount;
                else expense += t.amount;
            }
        }
        cout << fixed << setprecision(2);
        cout << "\n--- Monthly Report for " << month << " ---\n";
        cout << "Income: ₹" << income << "\nExpense: ₹" << expense << "\nNet Savings: ₹" << income - expense << endl;
        cout << "----------------------------------------\n";
    }

    void clearData() {
        transactions.clear();
        savings = 0;
        savingsGoal = 0;
        ofstream file(dataFile, ios::trunc);
        file.close();
        cout << "All data cleared.\n";
    }

    void saveData() {
        ofstream file(dataFile);
        file << savings << " " << savingsGoal << endl;
        for (const auto& t : transactions) {
            file << t.type << " " << t.category << " " << t.amount << " " << t.date << endl;
        }
        file.close();
    }

    void loadData() {
        ifstream file(dataFile);
        if (!file) return;
        file >> savings >> savingsGoal;
        Transaction t;
        while (file >> t.type >> t.category >> t.amount >> t.date) {
            transactions.push_back(t);
        }
        file.close();
    }
};

bool authenticate() {
    string password;
    cout << "Enter password to access Finance Manager: ";
    cin >> password;
    return password == "admin123"; // You can change this password
}

int main() {
    if (!authenticate()) {
        cout << "Access denied.\n";
        return 1;
    }

    FinanceManager manager;
    int choice;

    do {
        cout << "\n=== Personal Finance Manager ===\n";
        cout << "1. Add Income\n";
        cout << "2. Add Expense\n";
        cout << "3. View Summary\n";
        cout << "4. Set Savings Goal\n";
        cout << "5. View Transactions\n";
        cout << "6. Monthly Report\n";
        cout << "7. Clear All Data\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: manager.addTransaction("Income"); break;
            case 2: manager.addTransaction("Expense"); break;
            case 3: manager.viewSummary(); break;
            case 4: manager.setSavingsGoal(); break;
            case 5: manager.listTransactions(); break;
            case 6: manager.monthlyReport(); break;
            case 7: manager.clearData(); break;
            case 0: cout << "Exiting... Goodbye!\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
