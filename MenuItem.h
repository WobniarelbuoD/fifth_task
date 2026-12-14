#ifndef MENUITEM_H
#define MENUITEM_H


#include <string>

class MenuItem {
private:
    std::string menuItem;
    double menuPrice;

public:
    MenuItem();
    MenuItem(std::string name, double price);
    std::string getName() const;
    double getPrice() const;
    void setName(std::string name);
    void setPrice(double price);
};


#endif
