#include "Item.h"
using namespace std;
//Base Class Item Implementation
//Sets Id, name and price when an item is created
Item::Item(int id, string name, double price) : id(id), name(name), price(price) {}

//Defines how cout << item will work
ostream& operator<<(ostream& out, const Item& item){
    //Calls the correct print function(Food Or Drink) automatically
    item.print(out);
    //Returns the output stream so more << can be chained together
    return out;
}

//Derived Class 1: Food Implementation
//Food Constructor
Food::Food(int id, string name, double price, bool spicy)
//Sends Id, name and price to Item and Saves Spicy
: Item(id, name, price), spicy(spicy){}

//Calculates and returns the price for Food
double Food::getFinalPrice() const{
    return price;
}

//Formats How Food will look on screen
void Food::print(ostream& out) const{
    //Prints Id, Name, Price and Spicy(If True)
    out << id << ". " << name << (spicy ? " (Spicy)" : "") << " - $" << getFinalPrice();
}

//Converts Food data into a single line for file saving
string Food::toCSV() const{
    //Joins all Food Values with commas
    return "FOOD," + to_string(id) + "," + name + "," + to_string(price) + "," + (spicy ? "1" : "0");
}

//Derived Class 2: Drink Implementation
//Drink Constructor
Drink::Drink(int id, string name, double price, bool isLarge)
//Sends Id, name and price to Item and Saves isLarge
: Item(id, name, price), isLarge(isLarge){}

//Calculates and returns the price for Drink
double Drink::getFinalPrice() const{
    return isLarge ? price + 1.00 : price;
}

//Formats How Drink will look on screen
void Drink::print(ostream& out) const{
    //Prints Id, Name, Price and isLarge(If True)
    out << id << ". " << name << (isLarge ? " (isLarge)" : " (Regular)") << " - $" << getFinalPrice();
}

//Converts Drink data into a single line for file saving
string Drink::toCSV() const{
    //Joins all Drink Values with commas
    return "DRINK," + to_string(id) + "," + name + "," + to_string(price) + "," +(isLarge ? "1" : "0");
}
