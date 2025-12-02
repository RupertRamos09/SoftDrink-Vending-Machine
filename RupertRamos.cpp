#include <iostream>
#include <iomanip>
#include <vector>
#include <limits>
using namespace std;


void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

double balance = 100.00;

struct Item {
    string name;
    double price;
    int stock;
};

void showMenu(const vector<Item>& items) {
    cout << "\n===== SOFTDRINK MENU =====\n";
    for (size_t i = 0; i < items.size(); ++i) {
        cout << (i+1) << ". "
             << left << setw(12) << items[i].name
             << " - ₱" << fixed << setprecision(0) << items[i].price
             << "    Stock: " << items[i].stock << '\n';
    }
    cout << items.size() + 1 << ". Back to Main Menu\n";
}

int readInt() {
    int x;
    while (!(cin >> x)) {
        cout << "Bruh Numbers Only ಠ_ಠ: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return x;
}

double readDouble() {
    double x;
    while (!(cin >> x)) {
        cout << "Bruh Numbers Only ಠ_ಠ: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return x;
}

void buySoftdrink(vector<Item>& items) {
    while (true) {
        clearScreen();
        showMenu(items);
        cout << "Choose an option: ";
        int choice = readInt();

        if (choice == (int)items.size() + 1) {
            return;
        }

        if (choice < 1 || choice > (int)items.size()) {
            cout << "Invalid choice!\n";
            continue;
        }

        Item &selected = items[choice - 1];
        double price = selected.price;

        if (selected.stock <= 0) {
            cout << "Sorry, " << selected.name << " is out of stock!\n";
            continue;
        }

        if (balance >= price) {
            balance -= price;
            selected.stock -= 1;
            cout << "✔ You bought " << selected.name << " for ₱"
                 << fixed << setprecision(0) << price << "!\n";
        } else {
            cout << "❌ Not enough money! Price is ₱" << fixed << setprecision(0) << price
                 << " but your balance is ₱" << fixed << setprecision(2) << balance << ".\n";
        }

        cout << "\nPress Enter to continue...";
        cin.ignore();
        cin.get();
    }
}

void viewBalance() {
    cout << "\n===== CURRENT BALANCE =====\n";
    cout << "Money: ₱" << fixed << setprecision(2) << balance << "\n\n";
}

void addMoney() {
    cout << "Enter amount to add: ₱";
    double amount = readDouble();
    if (amount <= 0) {
        cout << "Please enter a positive amount.\n";
        return;
    }
    balance += amount;
    cout << "✔ Money added! New balance: ₱" << fixed << setprecision(2) << balance << "\n\n";
}

void restock(vector<Item>& items) {
    cout << "\n===== RESTOCK MENU (ADMIN) =====\n";
    for (size_t i = 0; i < items.size(); ++i) {
        cout << (i+1) << ". " << items[i].name << " (current: " << items[i].stock << ")\n";
    }
    cout << items.size() + 1 << ". Back\n";
    cout << "Choose item to restock: ";
    int c = readInt();
    if (c < 1 || c > (int)items.size()) return;
    cout << "Enter number of items to add: ";
    int add = readInt();
    if (add > 0) {
        items[c-1].stock += add;
        cout << "✔ Restocked " << items[c-1].name << ". New stock: " << items[c-1].stock << '\n';
    } else {
        cout << "Invalid amount.\n";
    }
}

int main() {
    vector<Item> items = {
        {"Coke",     20, 10},
        {"Sprite",   20, 10},
        {"7 Up",     20, 10},
        {"Root Beer",20, 10},
        {"Royal",    20, 10}
    };

    int option;

    while (true) {
        clearScreen();
        cout << "===== SOFTDRINK VENDING MACHINE =====\n";
        cout << "1. Buy Softdrink\n";
        cout << "2. View Balance\n";
        cout << "3. Add Money\n";
        cout << "4. Restock (Admin)\n";
        cout << "5. Exit\n";
        cout << "Choose an option: ";
        option = readInt();

        clearScreen();

        switch (option) {
            case 1: buySoftdrink(items); break;
            case 2: viewBalance(); break;
            case 3: addMoney(); break;
            case 4: restock(items); break;
            case 5:
                cout << "Thank you for your Time!\n";
                return 0;
            default:
                cout << "Invalid option!\n";
        }

        cout << "\nPress Enter to return to menu...";
        cin.ignore();
        cin.get();
    }
}
