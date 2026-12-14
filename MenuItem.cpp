#include "MenuItem.h"

using namespace std;

//Constructors
MenuItem::MenuItem() {
    menuItem = "";
    menuPrice = 0;
}

MenuItem::MenuItem(string name, double price) {
    menuPrice = 0;
    setName(name);
    setPrice(price);
}


//Setters Getters
void MenuItem::setName(string name) {
    menuItem = name;
}

string MenuItem::getName() const {
    return menuItem;
}

void MenuItem::setPrice(double price) {
    if (price > 0) {
        menuPrice = price;
    }
}

double MenuItem::getPrice() const {
    return menuPrice;
}
