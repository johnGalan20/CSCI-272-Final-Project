#include "Order.h"
#include "Utils.h"

#include <iomanip>
#include <iostream>

using namespace std;

void Order::addItem(Item* item) {
    if (item != nullptr) {
        items.push_back(item); // if item is not null, add it to the order
    }
}

bool Order::removeItem (int id) {
    int index = findIndex (items, id);

    if (index == -1) {
        return false; // if the item isn't found, returm false
    }

    items.erase(items.begin() + index); // remove the item from the order
    return true; // return true if the item was removed
}

double Order::getTotal() const {
    double total = 0.0;

    for (const Item* item : items) {
        total += item->getFinalPrice(); // add the final price of each item to the total
    }

    return total; // return the total price of the order
}

void Order::showOrder() const {
    if (items.empty()) {
        cout << "order is empty!" << endl;
        return;
    }

    for (const Item* item : items) {
        item->print(cout); // print the details of each item in the order
        cout << endl;
    }

    cout << fixed << setprecision(2) << "total: $" << getTotal() << endl; // print the total price of the order
}