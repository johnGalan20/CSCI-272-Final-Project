#ifndef SYSTEM_H
#define SYSTEM_H

#include <iostream>
#include <vector>
#include "Item.h"
#include "Order.h"

using namespace std;

class System {
private:
    vector<Item*> menuItems;
    Order currentOrder;

public:
    System();
    ~System();

    void run();
    void displayMenu();
    void loadItems();
    void saveItems();
    void addItemToOrder();
    void removeItemFromOrder();
    void viewOrder();
    void checkout();
    bool saveOrderHistory();
};

#endif

