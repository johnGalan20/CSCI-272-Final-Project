#ifndef ORDER_H
#define ORDER_H

#include <iostream>
#include <vector>
#include "Item.h"
using namespace std;

class Order {
public: 
    void addItem(Item* item); // adds an item to the order
    bool removeItem(int id); // removes an item from the order by using ID
    double getTotal() const; // calculates the total price of the order
    void showOrder() const; // shows the order details

private:
    vector<Item*> items; // stores the items in the order
};

#endif // ORDER_H

