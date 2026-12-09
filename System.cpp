#include "System.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <limits>
#include <stdexcept>

using namespace std;

System::System() {
    loadItems();
}

System::~System() {
    for (Item* item : menuItems) {
        delete item;
    }
}

void System::displayMenu() {
    cout << "\n===== RESTAURANT MENU =====\n";

    for (Item* item : menuItems) {
        cout << *item << endl;
    }
}

void System::loadItems() {
    ifstream file("menu.csv");
    string line;

    while (getline(file, line)) {
        try {
            stringstream ss(line);
            string type, idText, name, priceText, extra;

            getline(ss, type, ',');
            getline(ss, idText, ',');
            getline(ss, name, ',');
            getline(ss, priceText, ',');
            getline(ss, extra, ',');

            int id = stoi(idText);
            double price = stod(priceText);
            bool option = (extra == "1");

            if (type == "FOOD") {
                menuItems.push_back(new Food(id, name, price, option));
            }
            else if (type == "DRINK") {
                menuItems.push_back(new Drink(id, name, price, option));
            }
        }
        catch (const exception&) {
            cout << "Invalid menu record.\n";
        }
    }

    file.close();
}

void System::saveItems() {
    ofstream file("menu.csv");
    if (!file) {
        cerr << "Cannot open menu.csv for writing.\n";
        return;
    }

    for (const Item* item : menuItems) {
        file << item->toCSV() << '\n';
    }

    file.close();
    if (!file) {
        cerr << "Failed to write menu.csv.\n";
    }
}

void System::addItemToOrder() {
    displayMenu();

    int id;
    cout << "Enter item ID: ";

    if (!(cin >> id)) {
        cout << "Invalid input.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    for (Item* item : menuItems) {
        if (item->getId() == id) {
            currentOrder.addItem(item);
            cout << "Item added.\n";
            return;
        }
    }

    cout << "Item not found.\n";
}

void System::removeItemFromOrder() {
    int id;
    cout << "Enter item ID to remove: ";

    if (!(cin >> id)) {
        cout << "Invalid input.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    if (currentOrder.removeItem(id)) {
        cout << "Item removed.\n";
    }
    else {
        cout << "Item not found.\n";
    }
}

void System::viewOrder() {
    currentOrder.showOrder();
}

bool System::saveOrderHistory() {
        ofstream file("order_history.csv", ios::app);
        if (!file) {
            cerr << "Cannot open order history file.\n";
            return false;
        }

        file << fixed << setprecision(2) << currentOrder.getTotal() << endl;
        file.close();

        if(!file){
            cerr << "Failed to write Order History.\n";
            return false;
        }

        return true;
    }
    
void System::checkout() {
    if (currentOrder.getTotal() <= 0) {
        cout << "Your order is empty.\n";
        return;
    }

    currentOrder.showOrder();
    if (!saveOrderHistory()) {
    cout << "Checkout was not completed; your order is still in the order.\n";
    return;
}

currentOrder = Order();
cout << "Thank you for ordering!\n";
}

void System::run() {
    int choice = 0;

    do {
        cout << "\n===== RESTAURANT ORDERING SYSTEM =====\n";
        cout << "1. View Menu\n";
        cout << "2. Add Item\n";
        cout << "3. Remove Item\n";
        cout << "4. View Order\n";
        cout << "5. Checkout\n";
        cout << "6. Save Menu\n";
        cout << "7. Exit\n";
        cout << "Choice: ";

        if (!(cin >> choice)) {
            if(cin.eof()){
                cout << "\nInput Closed. Exiting.\n";
                return;
            }

            cout << "Invalid Input.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        try {
            switch (choice) {
                case 1: displayMenu(); break;
                case 2: addItemToOrder(); break;
                case 3: removeItemFromOrder(); break;
                case 4: viewOrder(); break;
                case 5: checkout(); break;
                case 6: saveItems(); break;
                case 7: saveItems(); break;
                default: throw out_of_range("Invalid choice.");
            }
        }
        catch (const exception& e) {
            cout << e.what() << endl;
        }

    } while (choice != 7);
}

