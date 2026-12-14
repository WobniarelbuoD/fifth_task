#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include "MenuItem.h"
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;


//Prototype Functions
int getNumber();
int getPositiveNumber();
int getNumberInRange(int min, int max);
int countRows(ifstream &file);
bool getData(MenuItem* &menuList, int &menuSize);
bool checkRow(string line, MenuItem &item);


//Main
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    MenuItem* menuList = nullptr;
    int menuSize = 0;

    if (!getData(menuList, menuSize)) {
        return 0;
    }

    cout << "Patiekalu skaicius: " << menuSize << endl;

    for (int i = 0; i < menuSize; i++) {
        cout << menuList[i].getName() << " - " << menuList[i].getPrice() << " EUR" << endl;
    }

    delete[] menuList;

    return 0;
}


//Functions
int getNumber() {
    string line;
    int number;

    while (true) {
        getline(cin, line);
        stringstream data(line);

        if (data >> number) {
            data >> ws;

            if (data.eof()) {
                return number;
            }
        }
        cout << "Iveskite sveikaji skaiciu: ";
    }
}

int getPositiveNumber() {
    int number = getNumber();

    while (number <= 0) {
        cout << "Iveskite skaiciu didesni uz 0: ";
        number = getNumber();
    }

    return number;
}

int getNumberInRange(int min, int max) {
    int number = getNumber();

    while (number < min || number > max) {
        cout << "Iveskite skaiciu nuo " << min << " iki " << max << ": ";
        number = getNumber();
    }

    return number;
}

int countRows(ifstream &file) {
    string line;
    int count = 0;

    while (getline(file, line)) {
        count++;
    }

    return count;
}

bool getData(MenuItem* &menuList, int &menuSize) {
    ifstream file("meniu.txt");

    if (!file.is_open()) {
        cout << "Nepavyko atidaryti meniu failo." << endl;
        return false;
    }

    string line;
    getline(file, line);

    menuSize = countRows(file);

    if (menuSize == 0) {
        cout << "Meniu nera patiekalu." << endl;
        return false;
    }

    file.clear();
    file.seekg(0);
    getline(file, line);

    menuList = new MenuItem[menuSize];

    for (int i = 0; i < menuSize; i++) {
        if (!getline(file, line) || !checkRow(line, menuList[i])) {
            cout << "Neteisingas failo formatas eiluteje: " << i + 2 << endl;

            delete[] menuList;
            menuList = nullptr;
            menuSize = 0;

            return false;
        }
    }

    file.close();

    return true;
}

bool checkRow(string line, MenuItem &item) {
    stringstream data(line);
    string name;
    string priceText;
    double price;

    if (!getline(data, name, ',') || !getline(data, priceText)) {
        return false;
    }

    if (name.empty()) {
        return false;
    }

    stringstream priceStream(priceText);

    if (!(priceStream >> price) || price <= 0) {
        return false;
    }

    priceStream >> ws;

    if (!priceStream.eof()) {
        return false;
    }

    item.setName(name);
    item.setPrice(price);

    return true;
}