#ifndef ITEM_H
#define ITEM_H

#include <iostream>
#include <string>
using namespace std;


//Item Base Class
class Item{
protected:
    int id;
    string name;
    double price;
public:
    Item(int id, string name, double price);//Constructor
    virtual ~Item() = default;//Virtual Destructor

    //Return the item ID
    int getId() const { 
        return id;
    }

    //Return the items name
    string getName() const{
        return name;
    }

    //Virtual function for calculating the final price of item
    virtual double getFinalPrice() const = 0;
    //Virtual Function for printing the items details
    virtual void print(ostream& out) const = 0;
    //Virtual function for formatting the Items data as a comma-seperated line
    virtual string toCSV() const = 0;

    //Overloads == to check if 2 items have the same ID
    bool operator == (const Item& other) const{
        return id == other.id;
    }

    //Overloads << to print an Item using cout << item
    friend ostream& operator<<(ostream& out, const Item& item);
 };

//Derived Class 1: Food Inheritance
//Food Inherits all variables and functions from Item
class Food: public Item{
private:
    bool spicy;//Stores true if food item is spicy

public:
    //Constructor to set up new food item
    Food(int id, string name, double price, bool spicy);
    //Overrides getFinalPrice() for Food
    double getFinalPrice() const override;
    //Overrides print for food
    void print(ostream& out) const override;
    //Overrides toCSV() for Food
    string toCSV() const override;
};

//Derived Class 2: Drink Inheritance
//Drink Inherits all variables and functions from Item   
class Drink : public Item{
private:
    bool isLarge; //Stores True if the customer orders a large drink

public:
//Constructor to set up a new drink item
    Drink(int id, string name, double price, bool isLarge);
     //Overrides getFinalPrice() for Drink
    double getFinalPrice() const override;
    //Overrides print for Drink
    void print(ostream& out) const override;
    //Overrides toCSV() for Drink
    string toCSV() const override;
};
 #endif